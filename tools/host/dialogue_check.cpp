#include <string>
#include <stdlib.h>
#include <stdio.h>
// Checks every visitor conversation and quest text fits the dialogue box (5 lines).
// g++ -std=gnu++11 -o dialogue_check tools/host/dialogue_check.cpp src/game/*.cpp src/gen/*.cpp -lm
#include <stdio.h>
#include "../../src/game/game.h"
static uint16_t fb[SCR_W * SCR_H];
namespace plat {
void *bigAlloc(size_t n) { return malloc(n); }
void bigFree(void *p) { free(p); }
void present() {}
long readFile(const char *path, void *buf, size_t max) {
  std::string p = std::string("sd") + path;   // the repo's sd/ folder stands in for the card
  FILE *f = fopen(p.c_str(), "rb"); if (!f) return -1;
  long n = (long)fread(buf, 1, max, f); fclose(f); return n;
}
 uint32_t ms() { return 0; } void sound(int) {} bool saveBlob(const void *, size_t) { return true; } bool loadBlob(void *, size_t) { return false; } }
int main() {
  game.boot(fb); game.newGame();
  int bad = 0;
  for (int v = 0; v < VISITOR_COUNT; v++)
    for (int pass = 0; pass < 2; pass++) {
      Visitor &vv = game.vis[0]; vv = Visitor(); vv.active = true; vv.def = (uint8_t)v; vv.map = MAP_SHOP; vv.state = VS_WAIT;
      if (VISITORS[v].kind == VK_BUYER) { vv.carry = IT_HEAL; vv.shelf = 0; }
      game.s.quests[VISITORS[v].quest].state = pass;   // offer, then the return visit
      game.openDialog(0);
      int lines = gfx.wrap(74, 400, 236, game.dlg.text, 0, 11, 99);
      size_t len = strlen(game.dlg.text);
      if (lines > 5 || len >= sizeof(game.dlg.text) - 1) { printf("%-22s pass %d: %d lines, %zu chars: %s\n", VISITORS[v].name, pass, lines, len, game.dlg.text); bad++; }
      // the closing lines
      const char *ends[2] = {VISITORS[v].thanks, VISITORS[v].sorry};
      for (int k = 0; k < 2; k++) if (gfx.wrap(74, 400, 236, ends[k], 0, 11, 99) > 5) { printf("%s: long closing line\n", VISITORS[v].name); bad++; }
    }
  for (int q = 1; q < QUEST_COUNT; q++) if (gfx.wrap(74, 400, 236, QUESTS[q].done, 0, 11, 99) > 5) { printf("quest %d done text too long\n", q); bad++; }
  // grimoire notes: six lines in the journal
  for (int i = 1; i < IT_COUNT; i++) {
    int lines = gfx.wrap(18, 400, 284, ITEM_NOTES[i], 0, 11, 99);
    if (lines > 6) { printf("note for %s: %d lines\n", ITEMS[i].name, lines); bad++; }
    if (!ITEM_NOTES[i][0]) { printf("no note for %s\n", ITEMS[i].name); bad++; }
    if (gfx.wrap(48, 400, 180, ITEMS[i].desc, 0, 11, 99) > 3) { printf("label too long: %s\n", ITEMS[i].name); bad++; }
  }
  printf("%d dialogue problems\n", bad);
  return 0;
}
