// Can every request actually be met? For each renown level this works out what the player can
// get hold of (forest finds in the zones they can open, garden crops, spawn logs, the market, the
// night's creatures, and anything they can brew from those), then checks every visitor's request,
// every quest and every bookcase study against the level where it first comes up.
//
// g++ -std=gnu++11 -DWK_HOST -o reach_check tools/host/reach_check.cpp src/game/*.cpp src/gen/*.cpp -lm
// ./reach_check          (exit code 1 if anything can't be had)
#include <string.h>
#include <string>
#include <stdlib.h>
#include <stdio.h>
#include "../../src/game/game.h"
static uint16_t fb[SCR_W * SCR_H];
namespace plat {
void *bigAlloc(size_t n) { return malloc(n); }
void bigFree(void *p) { free(p); }
void present() {}
long readFile(const char *path, void *buf, size_t max) {
  std::string p = std::string("sd") + path;
  FILE *f = fopen(p.c_str(), "rb"); if (!f) return -1;
  long n = (long)fread(buf, 1, max, f); fclose(f); return n;
}
uint32_t ms() { return 0; } void sound(int) {} bool saveBlob(const void *, size_t) { return true; } bool loadBlob(void *, size_t) { return false; }
}

static bool have[MAX_LEVEL + 2][IT_COUNT];      // [level][item]: obtainable at this level
static bool bossOnly[IT_COUNT];                  // only ever from a boss
static int firstLevel(int it) { for (int L = 1; L <= MAX_LEVEL; L++) if (have[L][it]) return L; return 99; }

// the zones/research a player can have by level L (studies whose costs they can pay)
static bool studied(int r, int L, bool *got) {
  const ResearchDef &d = RESEARCH[r];
  if (d.minLevel > L || !got[d.item]) return false;
  return d.needs == 255 || studied(d.needs, L, got);
}

int main() {
  game.boot(fb); game.newGame();
  int bad = 0;
  for (int L = 1; L <= MAX_LEVEL; L++) {
    bool *got = have[L];
    // carry over: anything had at a lower level is still had
    if (L > 1) memcpy(got, have[L - 1], sizeof(have[L]));
    for (int i = 1; i < IT_COUNT; i++) if (game.s.inv[i]) got[i] = true;   // the starting bag
    game.s.level = (uint8_t)L; game.s.nights = 99;
    int eT = game.enemyTier();
    for (int pass = 0; pass < 8; pass++) {
      // forest (quests 5 also opens the deep wood: it's given at tier 2)
      // the river opens at level 4; the fen once the hermit has his two lych lanterns (offered from 12)
      bool fen = L >= 12 && got[IT_LYCH];
      bool zone[6] = {true, studied(RS_DEEPWOOD, L, got) || game.visitorTier() >= 2,
                      studied(RS_HOLLOW, L, got), studied(RS_BARROW, L, got), L >= 4, fen};
      for (int n = 0; n < NODE_COUNT; n++)
        if (zone[NODES[n].zone]) {
          got[NODES[n].item] = true;
          if (NODES[n].extra) got[NODES[n].extra] = true;
          if (NODES[n].extra2) got[NODES[n].extra2] = true;
        }
      // the fen's creatures (by day) leave wisp-light and bell bronze besides their own drops
      if (fen) { got[IT_WISPLIGHT] = got[IT_BELLBRONZE] = true; }
      // the mid-realm: level 20, a black mirror and the Opening Night (the six bosses are assumed beaten by then)
      if (L >= 20 && got[IT_MIRROR]) {
        got[IT_NIGHTGLASS] = got[IT_NIGHTHEART] = true;
        for (int e = 0; e < ENEMY_COUNT; e++) if (!ENEMIES[e].boss && ENEMIES[e].drop) got[ENEMIES[e].drop] = true;
        // the caches (day.cpp OK_CACHE): the realm's own stuff, and other people's lost things
        static const uint8_t CACHE[] = {IT_STARCAP, IT_EMERALD, IT_CARBUNCLE, IT_GOLDENBOUGH, IT_CORNDOLLY, IT_HOURSBOOK, IT_BRASSKEY,
                                        IT_OLDMAP, IT_ASTROLABE, IT_SPYGLASS, IT_HAZELROD, IT_COLOURS, IT_ARMILLARY};
        for (uint8_t it : CACHE) got[it] = true;
      }
      // garden
      for (int c = 0; c < CROP_COUNT; c++) if (got[CROPS[c].seed]) got[CROPS[c].yield] = true;
      // market
      for (int k = 0; k < MARKET_COUNT; k++) if (MARKET[k].level <= L) got[MARKET[k].item] = true;
      // the night (ordinary creatures of the tiers that come at this level)
      for (int e = 0; e < ENEMY_COUNT; e++) if (!ENEMIES[e].boss && ENEMIES[e].tier <= eT && ENEMIES[e].drop) got[ENEMIES[e].drop] = true;
      // the cauldron: a recipe can be worked out one level early by experiment
      for (int r = 0; r < RECIPE_COUNT; r++) {
        const Recipe &rc = RECIPES[r];
        if (rc.minLevel > L + 1) continue;
        // 0.7.1: the still and the athanor have to be uncovered by study first
        if (rc.station == ST_STILL && !studied(RS_CAULDRON, L, got)) continue;
        if (rc.station == ST_ATHANOR && !studied(RS_FURNACE, L, got)) continue;
        bool ok = true;
        for (int k = 0; k < 3; k++) if (rc.in[k] && !got[rc.in[k]]) ok = false;
        if (ok) got[rc.out] = true;
      }
    }
  }
  // bosses: count separately, the checks below don't lean on them
  for (int e = 0; e < ENEMY_COUNT; e++) if (ENEMIES[e].boss && firstLevel(ENEMIES[e].drop) == 99) bossOnly[ENEMIES[e].drop] = true;

  printf("When each thing can first be had (renown level):\n");
  for (int i = 1; i < IT_COUNT; i++) {
    int f = firstLevel(i);
    if (ITEMS[i].cat == CAT_KEEP || i == IT_SLUDGE) continue;
    printf("  %-22s %s\n", ITEMS[i].name, f == 99 ? (bossOnly[i] ? "bosses only" : "NEVER") : std::to_string(f).c_str());
    if (f == 99 && !bossOnly[i]) bad++;
  }
  // the level a visitor tier first walks in
  auto tierLevel = [](int t) { for (int L = 1; L <= MAX_LEVEL; L++) { game.s.level = (uint8_t)L; if (game.visitorTier() >= t) return L; } return 99; };
  printf("\nRequests (asked at level -> can be had at level):\n");
  for (int v = 0; v < VISITOR_COUNT; v++) {
    const VisitorDef &d = VISITORS[v];
    if (d.kind != VK_REQUEST) continue;
    int asked = tierLevel(d.tier), f = firstLevel(d.want);
    const char *verdict = f <= asked ? "ok" : (f <= asked + 2 ? "soon after" : (f == 99 ? "NEVER" : "LATE"));
    if (f > asked + 2) bad++;
    printf("  %-22s t%d wants %-20s asked Lv%-2d had Lv%-2d %s\n", d.name, d.tier, ITEMS[d.want].name, asked, f, verdict);
  }
  printf("\nQuests:\n");
  for (int v = 0; v < VISITOR_COUNT; v++) {
    const VisitorDef &d = VISITORS[v];
    if (d.kind != VK_QUEST) continue;
    for (int qi = d.quest, k = 0; qi && k < 8; qi = QUESTS[qi].next, k++) {   // 0.7: a giver's chain
      const QuestDef &q = QUESTS[qi];
      if (!q.item) continue;
      int asked = tierLevel(d.tier), f = firstLevel(q.item);
      if (q.minLevel > asked) asked = q.minLevel;
      const char *verdict = f <= asked ? "ok" : (f <= asked + 2 ? "soon after" : (f == 99 ? "NEVER" : "LATE"));
      if (f > asked + 2) bad++;
      printf("  %-24s %-20s asked Lv%-2d had Lv%-2d %s\n", q.title, ITEMS[q.item].name, asked, f, verdict);
    }
  }
  printf("\nBookcase:\n");
  for (int r = 0; r < RS_COUNT; r++) {
    int f = firstLevel(RESEARCH[r].item);
    const char *verdict = f <= RESEARCH[r].minLevel ? "ok" : (f == 99 ? "NEVER" : "LATE");
    if (f > RESEARCH[r].minLevel) bad++;
    printf("  %-22s Lv%-2d needs %-18s had Lv%-2d %s\n", RESEARCH[r].name, RESEARCH[r].minLevel, ITEMS[RESEARCH[r].item].name, f, verdict);
  }
  printf("\n%d problems\n", bad);
  return bad ? 1 : 0;
}
