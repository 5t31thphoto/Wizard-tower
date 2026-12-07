#include <string>
#include <stdlib.h>
#include <stdio.h>
// Random-finger soak test: thousands of taps and button presses across days and nights.
#include <stdio.h>
#include <stdlib.h>
#include "../../src/game/game.h"
static uint16_t fb[SCR_W * SCR_H];
static uint32_t t = 0;
namespace plat {
void *bigAlloc(size_t n) { return malloc(n); }
void bigFree(void *p) { free(p); }
void present() {}
long readFile(const char *path, void *buf, size_t max) {
  std::string p = std::string("sd") + path;   // the repo's sd/ folder stands in for the card
  FILE *f = fopen(p.c_str(), "rb"); if (!f) return -1;
  long n = (long)fread(buf, 1, max, f); fclose(f); return n;
}
 uint32_t ms() { return t; } void sound(int) {} bool saveBlob(const void *, size_t) { return true; } bool loadBlob(void *, size_t) { return false; } }
int main(int argc, char **argv) {
  srand(argc > 1 ? atoi(argv[1]) : 1);
  game.boot(fb);
  if (argc > 3) { game.newGame(); game.s.level = 9; game.s.renown = renownForLevel(9); game.s.nights = 4; game.s.spells = 15; for (int k = 0; k < RS_COUNT; k++) game.s.research[k] = 1; game.rebuildMaps(); }
  int frames = argc > 2 ? atoi(argv[2]) : 200000;
  for (int i = 0; i < frames; i++) {
    Input in;
    int r = rand() % 100;
    if (r < 6) { in.tap = true; in.x = rand() % 320; in.y = rand() % 240; }
    else if (r == 6) in.btnA = true; else if (r == 7) in.btnB = true; else if (r == 8) in.btnC = true;
    if (i % 3000 == 0) { game.s.gold += 50; for (int k = 1; k < IT_COUNT; k++) game.s.inv[k] += 1; }
    t += 33;
    game.frame(0.033f, in);
    if (i % 20000 == 0) printf("f%d day %d night %d min %.0f lv %d gold %u kills %d served %d nights %d panel %d\n", i, game.s.day, game.night, game.s.minute, game.s.level, game.s.gold, game.s.kills, game.s.served, game.s.nights, game.panel);
  }
  return 0;
}
