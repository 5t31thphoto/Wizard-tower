#pragma once
// Wizard's Keep - shared basics. Everything under src/game is plain C++ (no Arduino), so the
// same code runs on the Core2 and in the PC harness (tools/host).
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../gen/assets.h"

#define SCR_W 320
#define SCR_H 240
#define TILE 16

static inline int clampi(int v, int a, int b) { return v < a ? a : (v > b ? b : v); }
static inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
static inline float sqr(float v) { return v * v; }
static inline float dist2(float ax, float ay, float bx, float by) { return sqr(ax - bx) + sqr(ay - by); }
static inline uint16_t rgb565(int r, int g, int b) { return (uint16_t)(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)); }

struct Rng {
  uint32_t s = 12345;
  uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  int range(int a, int b) { return a + (int)(next() % (uint32_t)(b - a + 1)); }   // inclusive
  float f01() { return (next() & 0xFFFFFF) / 16777216.0f; }
  bool chance(float p) { return f01() < p; }
};

// what the platform gives the game
namespace plat {
uint32_t ms();
void sound(int id);                         // SndId below
bool saveBlob(const void *data, size_t len);
bool loadBlob(void *data, size_t len);
void *bigAlloc(size_t len);                 // big buffers (PSRAM on the device)
void bigFree(void *p);
long readFile(const char *path, void *buf, size_t max);
void present();                             // push the frame to the screen now (used during boot)   // SD card; -1 if missing (only needed with WK_SPRITES_ON_SD)
}
// unpacks the sprite pixels; nullptr when all is well, otherwise a message for the screen
const char *assetsInit();

enum SndId { SND_STEP = 0, SND_TAP, SND_PICK, SND_COIN, SND_BREW, SND_DOOR, SND_BELL, SND_ZAP, SND_BOOM, SND_HIT,
             SND_HURT, SND_LEVEL, SND_NIGHT, SND_DAWN, SND_FAIL, SND_PLANT, SND_CHOP, SND_SPELL, SND_COUNT };

struct Input {
  bool down = false;        // finger on the screen
  bool tap = false;         // a tap happened this frame (press + release without much movement)
  int x = 0, y = 0;         // where
  bool btnA = false, btnB = false, btnC = false;   // the touch buttons under the screen (pressed this frame)
};
