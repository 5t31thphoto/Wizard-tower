// The drawing loops run for every pixel of every frame: build them for speed even though the
// rest of the firmware is built for size.
#pragma GCC optimize("O2")
#include "gfx.h"

Gfx gfx;

uint16_t blend565(uint16_t a, uint16_t b, int t) {
  if (t <= 0) return a;
  if (t >= 256) return b;
  int ar = a >> 11, ag = (a >> 5) & 63, ab = a & 31;
  int br = b >> 11, bg = (b >> 5) & 63, bb = b & 31;
  return (uint16_t)(((ar + ((br - ar) * t >> 8)) << 11) | ((ag + ((bg - ag) * t >> 8)) << 5) | (ab + ((bb - ab) * t >> 8)));
}

void Gfx::init(uint16_t *frame) {
  fb = frame;
  for (int i = 0; i < 256; i++) lutUi[i] = rgb565(PALETTE_RGB[i * 3], PALETTE_RGB[i * 3 + 1], PALETTE_RGB[i * 3 + 2]);
  setLight(1, 1, 1, 1, 1);
}

void Gfx::setLight(float tr, float tg, float tb, float bright, float sat) {
  for (int i = 0; i < 256; i++) {
    float r = PALETTE_RGB[i * 3], g = PALETTE_RGB[i * 3 + 1], b = PALETTE_RGB[i * 3 + 2];
    float l = 0.3f * r + 0.59f * g + 0.11f * b;
    r = l + (r - l) * sat; g = l + (g - l) * sat; b = l + (b - l) * sat;
    lutWorld[i] = rgb565(clampi((int)(r * tr * bright), 0, 255), clampi((int)(g * tg * bright), 0, 255), clampi((int)(b * tb * bright), 0, 255));
    // scenery: pulled toward its own grey and down a touch, so what you can use stands out from what you can't
    float k = 0.84f, d = 0.58f;
    float br = l + (r - l) * d, bg = l + (g - l) * d, bb = l + (b - l) * d;
    lutBack[i] = rgb565(clampi((int)(br * tr * bright * k), 0, 255), clampi((int)(bg * tg * bright * k), 0, 255), clampi((int)(bb * tb * bright * k), 0, 255));
  }
}

void Gfx::clear(uint16_t c) { for (int i = 0; i < SCR_W * SCR_H; i++) fb[i] = c; }

void Gfx::fill(int x, int y, int w, int h, uint16_t c) {
  int x0 = x < cx0 ? cx0 : x, y0 = y < cy0 ? cy0 : y, x1 = x + w > cx1 ? cx1 : x + w, y1 = y + h > cy1 ? cy1 : y + h;
  for (int yy = y0; yy < y1; yy++) {
    uint16_t *p = fb + yy * SCR_W;
    for (int xx = x0; xx < x1; xx++) p[xx] = c;
  }
}

void Gfx::fillA(int x, int y, int w, int h, uint16_t c, int a) {
  int x0 = x < cx0 ? cx0 : x, y0 = y < cy0 ? cy0 : y, x1 = x + w > cx1 ? cx1 : x + w, y1 = y + h > cy1 ? cy1 : y + h;
  for (int yy = y0; yy < y1; yy++) {
    uint16_t *p = fb + yy * SCR_W;
    for (int xx = x0; xx < x1; xx++) p[xx] = blend565(p[xx], c, a);
  }
}

void Gfx::rect(int x, int y, int w, int h, uint16_t c) {
  fill(x, y, w, 1, c); fill(x, y + h - 1, w, 1, c); fill(x, y, 1, h, c); fill(x + w - 1, y, 1, h, c);
}

void Gfx::line(int x0, int y0, int x1, int y1, uint16_t c) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1, dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
  for (int n = 0; n < 2000; n++) {
    if (x0 >= cx0 && x0 < cx1 && y0 >= cy0 && y0 < cy1) fb[y0 * SCR_W + x0] = c;
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

void Gfx::circle(int cx, int cy, int r, uint16_t c, int a) {
  for (int y = -r; y <= r; y++) {
    int yy = cy + y;
    if (yy < cy0 || yy >= cy1) continue;
    int w = (int)sqrtf((float)(r * r - y * y));
    for (int x = -w; x <= w; x++) {
      int xx = cx + x;
      if (xx < cx0 || xx >= cx1) continue;
      uint16_t &p = fb[yy * SCR_W + xx];
      p = a >= 256 ? c : blend565(p, c, a);
    }
  }
}

void Gfx::ring(int cx, int cy, int r, uint16_t c) {
  // a true circle (the game's reach is circular), midpoint style: no gaps at any size
  if (r <= 0) return;
  int x = r, y = 0, err = 1 - r;
  auto put = [&](int px, int py) { if (px >= cx0 && px < cx1 && py >= cy0 && py < cy1) fb[py * SCR_W + px] = c; };
  while (x >= y) {
    put(cx + x, cy + y); put(cx + y, cy + x); put(cx - y, cy + x); put(cx - x, cy + y);
    put(cx - x, cy - y); put(cx - y, cy - x); put(cx + y, cy - x); put(cx + x, cy - y);
    y++;
    if (err < 0) err += 2 * y + 1;
    else { x--; err += 2 * (y - x) + 1; }
  }
}

void Gfx::spr(int id, int x, int y, bool flip, const uint16_t *lut, int flash) {
  if (id < 0 || id >= SPRITE_COUNT) return;
  const SpriteDef &s = SPRITES[id];
  if (!lut) lut = lutWorld;
  const uint8_t *px = SPRITE_PX + s.off;
  int y0 = y < cy0 ? cy0 - y : 0, y1 = y + s.h > cy1 ? cy1 - y : s.h;
  int x0 = x < cx0 ? cx0 - x : 0, x1 = x + s.w > cx1 ? cx1 - x : s.w;
  for (int yy = y0; yy < y1; yy++) {
    const uint8_t *row = px + yy * s.w;
    uint16_t *d = fb + (y + yy) * SCR_W + x;
    for (int xx = x0; xx < x1; xx++) {
      uint8_t v = row[flip ? s.w - 1 - xx : xx];
      if (!v) continue;
      d[xx] = flash ? blend565(lut[v], 0xFFFF, flash) : lut[v];
    }
  }
}

void Gfx::sprBox(int id, int x, int y, int w, int h, const uint16_t *lut) {
  if (id < 0 || id >= SPRITE_COUNT) return;
  const SpriteDef &s = SPRITES[id];
  if (!lut) lut = lutUi;
  if (s.w <= w && s.h <= h) { spr(id, x + (w - s.w) / 2, y + (h - s.h) / 2, false, lut); return; }
  // shrink to fit (nearest)
  float k = fminf((float)w / s.w, (float)h / s.h);
  int dw = (int)(s.w * k), dh = (int)(s.h * k);
  int ox = x + (w - dw) / 2, oy = y + (h - dh) / 2;
  const uint8_t *px = SPRITE_PX + s.off;
  for (int yy = 0; yy < dh; yy++) {
    int sy = (int)(yy / k), Y = oy + yy;
    if (Y < cy0 || Y >= cy1) continue;
    for (int xx = 0; xx < dw; xx++) {
      int X = ox + xx;
      if (X < cx0 || X >= cx1) continue;
      uint8_t v = px[sy * s.w + (int)(xx / k)];
      if (v) fb[Y * SCR_W + X] = lut[v];
    }
  }
}

void Gfx::sprSilhouette(int id, int x, int y, bool flip, uint16_t c, int a) {
  const SpriteDef &s = SPRITES[id];
  const uint8_t *px = SPRITE_PX + s.off;
  for (int yy = 0; yy < s.h; yy++) {
    int Y = y + yy;
    if (Y < cy0 || Y >= cy1) continue;
    for (int xx = 0; xx < s.w; xx++) {
      int X = x + xx;
      if (X < cx0 || X >= cx1) continue;
      if (px[yy * s.w + (flip ? s.w - 1 - xx : xx)]) fb[Y * SCR_W + X] = blend565(fb[Y * SCR_W + X], c, a);
    }
  }
}

void Gfx::tile(int id, int x, int y, const uint16_t *lut) {
  const uint8_t *px = SPRITE_PX + SPRITES[id].off;
  if (x >= cx0 && y >= cy0 && x + 16 <= cx1 && y + 16 <= cy1) {
    for (int yy = 0; yy < 16; yy++) {
      uint16_t *d = fb + (y + yy) * SCR_W + x;
      const uint8_t *r = px + yy * 16;
      for (int xx = 0; xx < 16; xx++) d[xx] = lut[r[xx]];
    }
  } else spr(id, x, y, false, lut);
}

void Gfx::shadow(int cx, int cy, int rx, int ry, int a) {
  for (int y = -ry; y <= ry; y++) {
    int Y = cy + y;
    if (Y < cy0 || Y >= cy1) continue;
    float fy = (float)y / (ry + 0.5f);
    int w = (int)(rx * sqrtf(fmaxf(0, 1 - fy * fy)));
    for (int x = -w; x <= w; x++) {
      int X = cx + x;
      if (X < cx0 || X >= cx1) continue;
      uint16_t &p = fb[Y * SCR_W + X];
      p = blend565(p, 0x0000, a);
    }
  }
}

void Gfx::glow(int cx, int cy, int r, int cr, int cg, int cb, int inten) {
  int r2 = r * r;
  for (int y = -r; y <= r; y++) {
    int Y = cy + y;
    if (Y < cy0 || Y >= cy1) continue;
    for (int x = -r; x <= r; x++) {
      int X = cx + x;
      if (X < cx0 || X >= cx1) continue;
      int d2 = x * x + y * y;
      if (d2 >= r2) continue;
      int k = inten * (r2 - d2) / r2;   // 0..inten
      uint16_t &p = fb[Y * SCR_W + X];
      int pr = (p >> 11) << 3, pg = ((p >> 5) & 63) << 2, pb = (p & 31) << 3;
      pr += cr * k >> 8; pg += cg * k >> 8; pb += cb * k >> 8;
      p = rgb565(pr > 255 ? 255 : pr, pg > 255 ? 255 : pg, pb > 255 ? 255 : pb);
    }
  }
}

void Gfx::darken(int x, int y, int w, int h, int a) { fillA(x, y, w, h, 0x0000, a); }

int Gfx::text(int x, int y, const char *s, uint16_t c, int scale) {
  int x0 = x;
  for (; *s; s++) {
    int ch = (unsigned char)*s;
    if (ch == '\n') { x = x0; y += 11 * scale; continue; }
    if (ch < 32 || ch > 126) ch = '?';
    int g = ch - 32;
    const uint8_t *rows = FONT_ROWS + g * 11;
    for (int r = 0; r < 11; r++) {
      uint8_t bits = rows[r];
      if (!bits) continue;
      for (int b = 0; b < 8; b++) if (bits & (0x80 >> b)) {
        if (scale == 1) {
          int X = x + b, Y = y + r;
          if (X >= cx0 && X < cx1 && Y >= cy0 && Y < cy1) fb[Y * SCR_W + X] = c;
        } else fill(x + b * scale, y + r * scale, scale, scale, c);
      }
    }
    x += FONT_ADV[g] * scale;
  }
  return x - x0;
}

int Gfx::textW(const char *s, int scale) {
  int w = 0, best = 0;
  for (; *s; s++) {
    if (*s == '\n') { if (w > best) best = w; w = 0; continue; }
    int ch = (unsigned char)*s;
    if (ch < 32 || ch > 126) ch = '?';
    w += FONT_ADV[ch - 32] * scale;
  }
  return w > best ? w : best;
}

int Gfx::wrap(int x, int y, int w, const char *s, uint16_t c, int lineH, int maxLines) {
  char line[96];
  int lines = 0;
  const char *p = s;
  while (*p && lines < maxLines) {
    int n = 0, lastSpace = -1, width = 0;
    const char *q = p;
    while (*q && *q != '\n' && n < 94) {
      int ch = (unsigned char)*q;
      int adv = FONT_ADV[(ch < 32 || ch > 126 ? '?' : ch) - 32];
      if (width + adv > w) break;
      if (*q == ' ') lastSpace = n;
      line[n++] = *q++;
      width += adv;
    }
    if (*q && *q != '\n' && lastSpace > 0) { n = lastSpace; q = p + lastSpace + 1; }
    else if (*q == '\n') q++;
    line[n] = 0;
    text(x, y + lines * lineH, line, c);
    lines++;
    p = q;
  }
  return lines;
}

void Gfx::panel(int x, int y, int w, int h) {
  fillA(x + 3, y + 3, w, h, 0x0000, 110);
  fill(x, y, w, h, ui::PANEL);
  fill(x + 2, y + 2, w - 4, 2, ui::PANEL2);
  rect(x, y, w, h, ui::EDGE);
  rect(x + 1, y + 1, w - 2, h - 2, ui::EDGE_D);
}

void Gfx::button(int x, int y, int w, int h, const char *label, bool enabled, bool lit) {
  uint16_t bg = !enabled ? 0x2945 : (lit ? ui::PLUM : 0x4208);
  fill(x, y, w, h, bg);
  fill(x + 1, y + 1, w - 2, 1, blend565(bg, 0xFFFF, 60));
  rect(x, y, w, h, enabled ? ui::EDGE : 0x52AA);
  int tw = textW(label);
  text(x + (w - tw) / 2 + 1, y + (h - 9) / 2 + 1, label, ui::INK);
  text(x + (w - tw) / 2, y + (h - 9) / 2, label, enabled ? ui::TEXT : 0x8410);
}

void Gfx::bar(int x, int y, int w, int h, float f, uint16_t c) {
  fill(x, y, w, h, 0x18C3);
  fill(x, y, (int)(w * clampf(f, 0, 1)), h, c);
  rect(x - 1, y - 1, w + 2, h + 2, ui::EDGE_D);
}
