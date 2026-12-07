// Wizard's Keep - M5Stack Core2 platform layer.
// The game (src/game) draws into a 320x240 RGB565 frame in PSRAM; this file pushes it to the
// screen in DMA strips, turns touches into taps, plays tones and keeps the save in NVS.
#include <M5Unified.h>
#include <Preferences.h>
#ifdef WK_SPRITES_ON_SD
#include <SD.h>
#include <SPI.h>
#endif
#include <esp_heap_caps.h>
#include "game/game.h"

static uint16_t *frame = nullptr;
static uint16_t *strip[2] = {nullptr, nullptr};
static const int STRIP_H = 16;
static Preferences prefs;

namespace plat {
uint32_t ms() { return millis(); }

void sound(int id) {
  static const uint16_t F[SND_COUNT] = {0, 1400, 1800, 2400, 600, 500, 1600, 2200, 160, 340, 220, 1200, 300, 900, 180, 700, 420, 1300};
  static const uint16_t D[SND_COUNT] = {0, 12, 30, 50, 120, 60, 90, 25, 160, 30, 80, 220, 400, 300, 160, 40, 50, 90};
  if (id <= 0 || id >= SND_COUNT) return;
  M5.Speaker.tone(F[id], D[id]);
  if (id == SND_COIN) M5.Speaker.tone(3200, 60, 1, false);
  if (id == SND_LEVEL) M5.Speaker.tone(1800, 200, 1, false);
}

bool saveBlob(const void *data, size_t len) {
  prefs.begin("wizkeep", false);
  size_t n = prefs.putBytes("save", data, len);
  prefs.end();
  return n == len;
}

void *bigAlloc(size_t len) {
  void *p = heap_caps_malloc(len, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  return p ? p : malloc(len);
}
void bigFree(void *p) { free(p); }

long readFile(const char *path, void *buf, size_t max) {
#ifdef WK_SPRITES_ON_SD
  static bool sdUp = false;
  if (!sdUp) sdUp = SD.begin(GPIO_NUM_4, SPI, 25000000);
  if (!sdUp) return -1;
  File f = SD.open(path, FILE_READ);
  if (!f) return -1;
  long n = (long)f.read((uint8_t *)buf, max);
  f.close();
  return n;
#else
  (void)path; (void)buf; (void)max;
  return -1;
#endif
}

void present();   // defined below

bool loadBlob(void *data, size_t len) {
  prefs.begin("wizkeep", true);
  size_t have = prefs.getBytesLength("save");
  bool ok = false;
  if (have == len) ok = prefs.getBytes("save", data, len) == len;
  prefs.end();
  return ok;
}
}  // namespace plat

static void push() {
  M5.Display.startWrite();
  for (int y = 0, k = 0; y < SCR_H; y += STRIP_H, k ^= 1) {
    M5.Display.waitDMA();
    uint16_t *dst = strip[k];
    const uint16_t *src = frame + y * SCR_W;
    for (int i = 0; i < SCR_W * STRIP_H; i++) { uint16_t c = src[i]; dst[i] = (uint16_t)((c >> 8) | (c << 8)); }
    M5.Display.pushImageDMA(0, y, SCR_W, STRIP_H, (const lgfx::swap565_t *)dst);
  }
  M5.Display.waitDMA();
  M5.Display.endWrite();
}

namespace plat {
void present() { push(); }
}

// touch: a tap is a press and release that didn't wander far
static bool wasDown = false;
static int downX = 0, downY = 0, lastX = 0, lastY = 0;
static uint32_t downAt = 0;

void setup() {
  auto cfg = M5.config();
  cfg.clear_display = true;
  M5.begin(cfg);
  M5.Display.setRotation(0);   // landscape on the Core2 with current M5GFX (was 1 with older versions)
  M5.Display.setBrightness(170);
  M5.Speaker.setVolume(90);
  frame = (uint16_t *)heap_caps_malloc(SCR_W * SCR_H * 2, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!frame) frame = (uint16_t *)malloc(SCR_W * SCR_H * 2);
  for (int k = 0; k < 2; k++) strip[k] = (uint16_t *)heap_caps_malloc(SCR_W * STRIP_H * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  game.boot(frame);
}

void loop() {
  static uint32_t last = millis();
  M5.update();
  Input in;
  auto t = M5.Touch.getDetail();
  bool down = t.isPressed() && t.y < SCR_H;
  if (down) {
    if (!wasDown) { downX = t.x; downY = t.y; downAt = millis(); }
    lastX = t.x; lastY = t.y;
  } else if (wasDown) {
    int dx = lastX - downX, dy = lastY - downY;
    if (dx * dx + dy * dy < 14 * 14 && millis() - downAt < 900) { in.tap = true; in.x = downX; in.y = downY; }
  }
  wasDown = down;
  in.down = down;
  if (down) { in.x = lastX; in.y = lastY; }
  in.btnA = M5.BtnA.wasPressed();
  in.btnB = M5.BtnB.wasPressed();
  in.btnC = M5.BtnC.wasPressed();
  uint32_t now = millis();
  float dt = (now - last) / 1000.0f;
  last = now;
  game.frame(dt, in);
  push();
  // about 30 frames a second
  uint32_t spent = millis() - now;
  if (spent < 33) delay(33 - spent);
}
