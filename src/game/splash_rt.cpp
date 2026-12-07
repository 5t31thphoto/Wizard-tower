// The boot splash. Its picture is in flash (src/gen/splash.cpp) so it can show before the
// sprites have been read from the SD card.
#include "game.h"
#include "inflate.h"
#include "../gen/splash.h"

void Game::showSplash(const char *msg) {
  uint16_t *fb = gfx.fb;
  // unpack the indices into the back half of the frame, then expand them forward into colours
  uint8_t *idx = (uint8_t *)fb + SCR_W * SCR_H;
  size_t got = inflateRaw(SPLASH_Z, SPLASH_Z_SIZE, idx, SCR_W * SCR_H);
  if (got == (size_t)(SCR_W * SCR_H)) {
    for (int i = 0; i < SCR_W * SCR_H; i++) {
      const uint8_t *p = SPLASH_PAL + idx[i] * 3;
      fb[i] = rgb565(p[0], p[1], p[2]);
    }
  } else gfx.clear(0);
  if (msg) {
    gfx.fillA(0, 196, SCR_W, 44, ui::INK, 200);
    gfx.wrap(12, 202, 296, msg, ui::TEXT, 12, 3);
  }
  plat::present();
}
