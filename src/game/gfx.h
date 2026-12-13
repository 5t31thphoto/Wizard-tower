#pragma once
// Drawing into the 320x240 RGB565 frame. Sprites are palette-indexed; they are coloured through
// a look-up table, which is how the whole world is re-lit for dawn, dusk and night at no cost.
#include "core.h"

uint16_t blend565(uint16_t a, uint16_t b, int t256);   // t = 0 -> a, 256 -> b

namespace ui {
// the interface's own colours
const uint16_t INK = 0x10A2, PANEL = 0x2124, PANEL2 = 0x3186, EDGE = 0xC48A, EDGE_D = 0x7A85, TEXT = 0xF7BB,
               DIM = 0xAD55, GOLD = 0xFEA0, GOOD = 0x6FCB, BAD = 0xF9A6, MANA = 0x4D9F, PLUM = 0x780F, SEL = 0x5A6B;
}

class Gfx {
 public:
  uint16_t *fb = nullptr;
  uint16_t lutWorld[256], lutUi[256];
  uint16_t lutBack[256];   // the same light, dimmer and greyer: for things that are only scenery (0.7.1)
  int cx0 = 0, cy0 = 0, cx1 = SCR_W, cy1 = SCR_H;   // clip

  void init(uint16_t *frame);
  void setLight(float r, float g, float b, float bright, float sat);   // world tint
  void clip(int x0, int y0, int x1, int y1) { cx0 = clampi(x0, 0, SCR_W); cy0 = clampi(y0, 0, SCR_H); cx1 = clampi(x1, 0, SCR_W); cy1 = clampi(y1, 0, SCR_H); }
  void noClip() { cx0 = 0; cy0 = 0; cx1 = SCR_W; cy1 = SCR_H; }

  void clear(uint16_t c);
  void fill(int x, int y, int w, int h, uint16_t c);
  void fillA(int x, int y, int w, int h, uint16_t c, int a256);   // translucent
  void rect(int x, int y, int w, int h, uint16_t c);
  void hline(int x, int y, int w, uint16_t c) { fill(x, y, w, 1, c); }
  void vline(int x, int y, int h, uint16_t c) { fill(x, y, 1, h, c); }
  void line(int x0, int y0, int x1, int y1, uint16_t c);
  void circle(int cx, int cy, int r, uint16_t c, int a256 = 256);
  void ring(int cx, int cy, int r, uint16_t c);

  // sprites: palette index 0 is clear. flash > 0 blends toward white (hit flash), tint toward a colour
  void spr(int id, int x, int y, bool flip = false, const uint16_t *lut = nullptr, int flash = 0);
  void sprFeet(int id, int cx, int by, bool flip = false, const uint16_t *lut = nullptr, int flash = 0) {
    spr(id, cx - SPRITES[id].w / 2, by - SPRITES[id].h, flip, lut, flash);
  }
  void sprBox(int id, int x, int y, int w, int h, const uint16_t *lut = nullptr);   // fitted, centred (icons, portraits)
  void sprSilhouette(int id, int x, int y, bool flip, uint16_t c, int a256);
  void tile(int id, int x, int y, const uint16_t *lut);   // 16x16 fast path

  void shadow(int cx, int cy, int rx, int ry, int a256);    // soft dark ellipse on the ground
  void glow(int cx, int cy, int r, int cr, int cg, int cb, int inten);   // additive light
  void darken(int x, int y, int w, int h, int a256);

  // text: the PIL bitmap font, 11 px tall
  int text(int x, int y, const char *s, uint16_t c, int scale = 1);
  int textShadow(int x, int y, const char *s, uint16_t c, int scale = 1) { text(x + 1, y + 1, s, ui::INK, scale); return text(x, y, s, c, scale); }
  int textW(const char *s, int scale = 1);
  int textCenter(int cx, int y, const char *s, uint16_t c, int scale = 1) { return textShadow(cx - textW(s, scale) / 2, y, s, c, scale); }
  int wrap(int x, int y, int w, const char *s, uint16_t c, int lineH = 11, int maxLines = 99);   // returns lines used

  // interface pieces
  void panel(int x, int y, int w, int h);
  void button(int x, int y, int w, int h, const char *label, bool enabled = true, bool lit = false);
  void bar(int x, int y, int w, int h, float f, uint16_t c);
};

extern Gfx gfx;
