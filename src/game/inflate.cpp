// A small raw-DEFLATE decoder (RFC 1951), in the style of Joergen Ibsen's tinf. The sprite pixels
// ship deflated (about 36% smaller than raw) and are unpacked once at boot into PSRAM.
#include "inflate.h"
#include <string.h>

namespace {
struct Tree { uint16_t counts[16]; uint16_t symbols[288]; };
struct In {
  const uint8_t *src, *end;
  uint32_t tag; int bits;
  uint8_t *dst, *start, *stop;
  bool bad;
};

int getbit(In &d) {
  if (!d.bits--) {
    d.tag = d.src < d.end ? *d.src++ : (d.bad = true, 0);
    d.bits = 7;
  }
  int b = d.tag & 1;
  d.tag >>= 1;
  return b;
}
unsigned getbits(In &d, int n, unsigned base) {
  unsigned v = 0;
  for (int i = 0; i < n; i++) v |= (unsigned)getbit(d) << i;
  return v + base;
}
void build(Tree &t, const uint8_t *lens, int n) {
  uint16_t offs[16];
  memset(t.counts, 0, sizeof(t.counts));
  for (int i = 0; i < n; i++) t.counts[lens[i]]++;
  t.counts[0] = 0;
  for (int i = 0, o = 0; i < 16; i++) { offs[i] = (uint16_t)o; o += t.counts[i]; }
  for (int i = 0; i < n; i++) if (lens[i]) t.symbols[offs[lens[i]]++] = (uint16_t)i;
}
int decode(In &d, const Tree &t) {
  int base = 0, off = 0;
  for (int len = 1; len < 16; len++) {
    off = 2 * off + getbit(d);
    if (off < t.counts[len]) return t.symbols[base + off];
    base += t.counts[len];
    off -= t.counts[len];
  }
  d.bad = true;
  return 0;
}

const uint16_t LBASE[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
const uint8_t LBITS[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
const uint16_t DBASE[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073,
                            4097, 6145, 8193, 12289, 16385, 24577};
const uint8_t DBITS[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

bool block(In &d, const Tree &lt, const Tree &dt) {
  for (;;) {
    int sym = decode(d, lt);
    if (d.bad) return false;
    if (sym < 256) {
      if (d.dst >= d.stop) return false;
      *d.dst++ = (uint8_t)sym;
    } else if (sym == 256) {
      return true;
    } else {
      sym -= 257;
      if (sym >= 29) return false;
      unsigned len = getbits(d, LBITS[sym], LBASE[sym]);
      int ds = decode(d, dt);
      if (ds >= 30) return false;
      unsigned dist = getbits(d, DBITS[ds], DBASE[ds]);
      if (dist > (unsigned)(d.dst - d.start) || len > (unsigned)(d.stop - d.dst)) return false;
      for (unsigned i = 0; i < len; i++, d.dst++) *d.dst = d.dst[-(int)dist];
    }
  }
}

Tree g_lt, g_dt;   // static: the trees are 600 bytes each, too big to want on a small stack
}  // namespace

size_t inflateRaw(const uint8_t *src, size_t srcLen, uint8_t *dst, size_t dstLen) {
  In d;
  d.src = src; d.end = src + srcLen; d.tag = 0; d.bits = 0;
  d.dst = d.start = dst; d.stop = dst + dstLen; d.bad = false;
  int last;
  do {
    last = getbit(d);
    int type = getbits(d, 2, 0);
    if (type == 0) {
      // stored: skip to the byte boundary, then LEN and ~LEN
      d.bits = 0;
      if (d.end - d.src < 4) return 0;
      unsigned len = d.src[0] | (d.src[1] << 8), nlen = d.src[2] | (d.src[3] << 8);
      if (len != (~nlen & 0xFFFF)) return 0;
      d.src += 4;
      if ((size_t)(d.end - d.src) < len || (size_t)(d.stop - d.dst) < len) return 0;
      memcpy(d.dst, d.src, len); d.dst += len; d.src += len;
    } else if (type == 1) {
      uint8_t lens[288 + 32];
      for (int i = 0; i < 144; i++) lens[i] = 8;
      for (int i = 144; i < 256; i++) lens[i] = 9;
      for (int i = 256; i < 280; i++) lens[i] = 7;
      for (int i = 280; i < 288; i++) lens[i] = 8;
      build(g_lt, lens, 288);
      for (int i = 0; i < 30; i++) lens[i] = 5;
      build(g_dt, lens, 30);
      if (!block(d, g_lt, g_dt)) return 0;
    } else if (type == 2) {
      static const uint8_t ORDER[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
      unsigned hlit = getbits(d, 5, 257), hdist = getbits(d, 5, 1), hclen = getbits(d, 4, 4);
      if (hlit > 286 || hdist > 30) return 0;
      uint8_t lens[288 + 32];
      memset(lens, 0, 19);
      for (unsigned i = 0; i < hclen; i++) lens[ORDER[i]] = (uint8_t)getbits(d, 3, 0);
      Tree ct;
      build(ct, lens, 19);
      for (unsigned n = 0; n < hlit + hdist;) {
        int sym = decode(d, ct);
        if (d.bad) return 0;
        unsigned rep = 1; uint8_t val = 0;
        if (sym < 16) val = (uint8_t)sym;
        else if (sym == 16) { if (!n) return 0; val = lens[n - 1]; rep = getbits(d, 2, 3); }
        else if (sym == 17) rep = getbits(d, 3, 3);
        else rep = getbits(d, 7, 11);
        if (n + rep > hlit + hdist) return 0;
        while (rep--) lens[n++] = val;
      }
      build(g_lt, lens, (int)hlit);
      build(g_dt, lens + hlit, (int)hdist);
      if (!block(d, g_lt, g_dt)) return 0;
    } else return 0;
    if (d.bad) return 0;
  } while (!last);
  return (size_t)(d.dst - d.start);
}
