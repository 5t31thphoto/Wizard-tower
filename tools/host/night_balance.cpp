// Night balance: plays one night at each stage of the game with a scripted keep (towers beside
// the route nearest the door, traps on it, levels and research to match) and reports whether the
// keep held. Use it after changing creature health, wave sizes or defence numbers.
//
// g++ -std=gnu++11 -O2 -DWK_HOST -o night_balance tools/host/night_balance.cpp src/game/*.cpp src/gen/*.cpp -lm
// ./night_balance          a middling player
// ./night_balance heavy    a player who built and upgraded everything
#include <string.h>
#include <string>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "../../src/game/game.h"
static uint16_t fb[SCR_W * SCR_H];
namespace plat { void *bigAlloc(size_t n) { return malloc(n); } void bigFree(void *p) { free(p); } void present() {}
long readFile(const char *path, void *buf, size_t max) { std::string p = std::string("sd") + path; FILE *f = fopen(p.c_str(), "rb"); if (!f) return -1; long n = (long)fread(buf, 1, max, f); fclose(f); return n; }
uint32_t ms() { return 0; } void sound(int) {} bool saveBlob(const void *, size_t) { return true; } bool loadBlob(void *, size_t) { return false; } }
// a sensible player's keep at level L after n nights: a defence for most levels, upgraded, the bookcase studied.
// heavy = a player who has built and upgraded everything they could; otherwise a middling one.
static bool heavy = false;
static void night(int L, int n, int seed) {
  game.newGame(); game.panel = P_NONE; game.skipWorldDraw = true; game.rng.s = seed;
  game.s.level = L; game.s.nights = n;
  for (int r = 0; r < RS_COUNT; r++) if (!researchRepeats(r) && RESEARCH[r].minLevel <= L) game.s.research[r] = 1;
  if (L >= 12) { game.s.research[RS_R_WAND] = (L - 11); game.s.research[RS_R_WALLS] = (L - 11); }
  game.s.spells = 0xF;
  game.s.minute = NIGHT_START - 0.1f;
  Input none; game.frame(0.05f, none); game.frame(0.05f, none);
  // place: towers beside the route nearest the door, traps on it
  int want = heavy ? clampi(4 + L * 3 / 2, 4, MAX_DEFS) : clampi(4 + L, 4, MAX_DEFS);
  int lvl = heavy ? (L >= 14 ? 4 : L >= 10 ? 3 : L >= 6 ? 2 : 1) : (L >= 18 ? 4 : L >= 12 ? 3 : L >= 6 ? 2 : 1);
  int types[DF_COUNT], nt = 0;
  static const int PREF[] = {DF_WARD, DF_SENTINEL, DF_FROST, DF_WARD, DF_LYCH, DF_SPOREMINE, DF_SNARE, DF_FIRERUNE, DF_WARD, DF_SENTINEL};
  for (int t : PREF) if (DEFENCES[t].minLevel <= L) types[nt++] = t;
  Map &m = game.maps[MAP_GROUNDS];
  int placed = 0;
  for (int k = 0; placed < want && k < 400; k++) {
    int type = types[k % nt];
    // nearest valid tile to the door
    int best = -1; float bd = 1e9;
    for (int ty = 0; ty < m.h; ty++) for (int tx = 0; tx < m.w; tx++) {
      if (!game.canPlace(type, tx, ty)) continue;
      float d = hypotf(tx * 16 - KEEP_DOOR.x, ty * 16 - KEEP_DOOR.y) + (game.rng.f01() * 60);
      if (d < bd) { bd = d; best = ty * m.w + tx; }
    }
    if (best < 0) continue;
    DefState &d = game.s.defs[game.s.nDefs++];
    d.type = (uint8_t)type; d.tx = (uint8_t)(best % m.w); d.ty = (uint8_t)(best / m.w); d.level = (uint8_t)std::min(lvl, game.defMaxLevel()); d.hp = DEFENCES[type].hp;
    game.rebuildFlow(); placed++;
  }
  game.startWave();
  int frames = 0;
  while (game.panel != P_SUMMARY && frames < 30 * 1500) { game.frame(1.0f / 30, none); frames++; if (game.panel == P_TOWER) game.panel = P_NONE; }
  printf("L%-2d night %-2d: %d defences lv%d  %-8s keep %4.0f/%-4.0f  kills %d  (%d s)\n", L, n + 1, placed, lvl,
         game.breached ? "BREACHED" : "held", game.keepHp, game.keepMax, game.nightKills, frames / 30);
}
int main(int argc, char **argv) {
  game.boot(fb);
  heavy = argc > 1 && !strcmp(argv[1], "heavy");
  // (level, nights held): nights 5, 10, 15... are boss nights (the night after n = 4, 9, 14...)
  int pairs[][2] = {{4, 6}, {6, 10}, {8, 14}, {10, 19}, {12, 23}, {14, 29}, {16, 33}, {18, 39}, {22, 49}, {26, 58}};
  for (auto &p : pairs) for (int s = 1; s <= 2; s++) night(p[0], p[1], s * 77);
}
