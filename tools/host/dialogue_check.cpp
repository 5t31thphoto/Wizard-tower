#include <string.h>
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
    for (int pass = 0; pass < 3 * 4; pass++) {
      // pass % 3: the offer, the return visit, the offer again after it lapsed (0.7); pass / 3: how far along
      // the giver's chain of quests (0.7: Wyvil has three)
      int link = pass / 3, q = VISITORS[v].quest;
      for (int k = 0; k < link && q; k++) { game.s.quests[q].state = 2; q = QUESTS[q].next; }
      if (link && !q) continue;
      if (pass % 3 == 2 && !(VISITORS[v].kind == VK_QUEST && QUESTS[q].retry)) continue;
      Visitor &vv = game.vis[0]; vv = Visitor(); vv.active = true; vv.def = (uint8_t)v; vv.map = MAP_SHOP; vv.state = VS_WAIT;
      if (VISITORS[v].kind == VK_BUYER) { vv.carry = IT_HEAL; vv.shelf = 0; }
      game.s.quests[q].state = pass % 3 == 2 ? 3 : pass % 3;   // offer, then the return visit, then a retry
      game.openDialog(0);
      int lines = gfx.wrap(74, 400, 236, game.dlg.text, 0, 11, 99);
      size_t len = strlen(game.dlg.text);
      if (lines > 5 || len >= sizeof(game.dlg.text) - 1) { printf("%-22s pass %d: %d lines, %zu chars: %s\n", VISITORS[v].name, pass, lines, len, game.dlg.text); bad++; }
      // the closing lines
      const char *ends[2] = {VISITORS[v].thanks, VISITORS[v].sorry};
      for (int k = 0; k < 2; k++) if (gfx.wrap(74, 400, 236, ends[k], 0, 11, 99) > 5) { printf("%s: long closing line\n", VISITORS[v].name); bad++; }
      for (int k = 1; k < QUEST_COUNT; k++) game.s.quests[k].state = 0;
    }
  for (int q = 1; q < QUEST_COUNT; q++) if (gfx.wrap(74, 400, 236, QUESTS[q].done, 0, 11, 99) > 5) { printf("quest %d done text too long\n", q); bad++; }
  // grimoire notes: six lines in the journal
  for (int i = 1; i < IT_COUNT; i++) {
    int lines = gfx.wrap(18, 400, 284, ITEM_NOTES[i], 0, 11, 99);
    if (lines > 6) { printf("note for %s: %d lines\n", ITEMS[i].name, lines); bad++; }
    if (!ITEM_NOTES[i][0]) { printf("no note for %s\n", ITEMS[i].name); bad++; }
    if (gfx.wrap(48, 400, 180, ITEMS[i].desc, 0, 11, 99) > 3) { printf("label too long: %s\n", ITEMS[i].name); bad++; }
  }
  // failed-brew clues (day.cpp experiment): one line, inside the screen, under 48 chars
  for (int r = 0; r < RECIPE_COUNT; r++) {
    const char *out = ITEMS[RECIPES[r].out].name;
    char b[96];
    for (int k = 0; k < 4; k++) {
      if (k < 3 && !RECIPES[r].in[k]) continue;
      if (k < 3) snprintf(b, sizeof(b), "%s goes in %s.", ITEMS[RECIPES[r].in[k]].name, out);
      else snprintf(b, sizeof(b), "Partly right for %s.", out);
      if (strlen(b) > 47 || gfx.textW(b) + 24 > SCR_W - 8) { printf("clue too long: %s\n", b); bad++; }
    }
    snprintf(b, sizeof(b), "Too much in the pot for %s.", out);
    if (strlen(b) > 47 || gfx.textW(b) + 24 > SCR_W - 8) { printf("clue too long: %s\n", b); bad++; }
  }
  // bookcase: the description wraps in two lines beside the Study button (ui.cpp panelResearch)
  for (int r = 0; r < RS_COUNT; r++)
    if (gfx.wrap(12, 400, 308 - 96, RESEARCH[r].desc, 0, 11, 99) > 2) { printf("research desc too long: %s\n", RESEARCH[r].desc); bad++; }
  // the hermit and the ferryman (0.6): greetings, news, errands, shouts, over many days and levels
  game.s.away.init = 1;
  for (int lv = 4; lv <= 30; lv += 2)
    for (int day = 1; day <= 40; day++) {
      game.s.level = (uint8_t)lv; game.s.day = (uint16_t)day; game.s.nights = (uint16_t)(day + lv);
      game.s.away.fenOpen = lv >= 14; game.s.away.realmOpen = lv >= 24; game.s.away.jobState = 0; game.s.away.jobDay8 = 0;
      const char *what[] = {"greeting", "news", "work", "ferry"};
      for (int k = 0; k < 4; k++) {
        game.rumourDay = 0xFFFF;
        if (k == 3) { game.s.minute = 600 + day * 7; game.s.away.ferryDay8 = 0; game.talkFerryman(); }
        else { game.talkHermit(); if (k == 1) game.dialogAction(DA_RUMOUR); if (k == 2) game.dialogAction(DA_WORK); }
        int lines = gfx.wrap(74, 400, 236, game.dlg.text, 0, 11, 99);
        int limit = game.dlg.showItem ? 4 : 5;   // an item line takes the last row
        if (lines > limit) { printf("%s too long (lv %d day %d, %d lines): %s\n", what[k], lv, day, lines, game.dlg.text); bad++; }
      }
    }
  game.panel = P_NONE;
  printf("%d dialogue problems\n", bad);
  return 0;
}
