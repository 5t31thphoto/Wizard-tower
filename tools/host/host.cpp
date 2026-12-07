// PC harness: runs the real game code with a scripted finger and writes screenshots (PPM).
// usage: wkhost script.txt outdir [savefile]
// script lines:  wait <seconds> | tap <x> <y> | btn A|B|C | shot <name> | cheat <what> <n> | fresh
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "../../src/game/game.h"

static uint16_t fb[SCR_W * SCR_H];
static uint32_t simMs = 0;
static std::string savePath = "wk_save.bin";

namespace plat {
uint32_t ms() { return simMs; }
void sound(int) {}
bool saveBlob(const void *d, size_t n) { FILE *f = fopen(savePath.c_str(), "wb"); if (!f) return false; fwrite(d, 1, n, f); fclose(f); return true; }
bool loadBlob(void *d, size_t n) { FILE *f = fopen(savePath.c_str(), "rb"); if (!f) return false; size_t r = fread(d, 1, n, f); fclose(f); return r == n; }
}

static void shot(const std::string &path) {
  FILE *f = fopen(path.c_str(), "wb");
  fprintf(f, "P6\n%d %d\n255\n", SCR_W, SCR_H);
  for (int i = 0; i < SCR_W * SCR_H; i++) {
    uint16_t c = fb[i];
    unsigned char p[3] = {(unsigned char)(((c >> 11) & 31) * 255 / 31), (unsigned char)(((c >> 5) & 63) * 255 / 63), (unsigned char)((c & 31) * 255 / 31)};
    fwrite(p, 1, 3, f);
  }
  fclose(f);
}

static void step(Input in) { simMs += 33; game.frame(0.033f, in); }

int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: wkhost script outdir [save]\n"); return 1; }
  if (argc > 3) savePath = argv[3];
  FILE *sf = fopen(argv[1], "r");
  if (!sf) { perror("script"); return 1; }
  std::string out = argv[2];
  game.boot(fb);
  char line[256];
  while (fgets(line, sizeof(line), sf)) {
    char cmd[32] = {0}, a[64] = {0}, b[64] = {0};
    int n = sscanf(line, "%31s %63s %63s", cmd, a, b);
    if (n <= 0 || cmd[0] == '#') continue;
    Input in;
    if (!strcmp(cmd, "wait")) { int frames = (int)(atof(a) * 30); for (int i = 0; i < frames; i++) step(Input()); }
    else if (!strcmp(cmd, "tap")) { in.tap = true; in.x = atoi(a); in.y = atoi(b); step(in); step(Input()); }
    else if (!strcmp(cmd, "btn")) { if (a[0] == 'A') in.btnA = true; if (a[0] == 'B') in.btnB = true; if (a[0] == 'C') in.btnC = true; step(in); }
    else if (!strcmp(cmd, "tapobj")) {
      // tap the n-th object of a kind on the current map (where it is on screen)
      Map &m = game.maps[game.cur]; int kind = atoi(a), want = atoi(b), k = 0, found = -1;
      for (int i = 0; i < m.nObj; i++) if (m.objs[i].kind == kind && !m.objs[i].hidden) { if (k == want) { found = i; break; } k++; }
      if (found < 0) { fprintf(stderr, "no obj %d #%d\n", kind, want); continue; }
      Obj &o = m.objs[found];
      int h = o.sprite == NO_SPRITE ? o.hitH / 2 : SPRITES[o.sprite].h / 2;
      if (o.kind == OK_NODE) h = 6;
      // the same as a finger on it, in map coordinates
      game.worldTap(o.x, o.y - h); step(Input());
    }
    else if (!strcmp(cmd, "shot")) { step(Input()); shot(out + "/" + a + ".ppm"); }
    else if (!strcmp(cmd, "fresh")) { game.newGame(); game.panel = P_NONE; }
    else if (!strcmp(cmd, "cheat")) {
      std::string w = a; int v = atoi(b);
      if (w == "gold") game.s.gold += v;
      else if (w == "level") { game.s.level = v; game.s.renown = renownForLevel(v); }
      else if (w == "minute") game.s.minute = v;
      else if (w == "night") { game.s.minute = NIGHT_START - 0.1f; }
      else if (w == "nights") game.s.nights = v;
      else if (w == "spells") game.s.spells = v;
      else if (w == "all") { for (int i = 1; i < IT_COUNT; i++) game.s.inv[i] += v; }
      else if (w == "map") { game.enterMap(v, v == MAP_SHOP ? SHOP_SERVE.x : (v == MAP_FOREST ? FOREST_ENTRY.x - 40 : KEEP_DOOR.x), v == MAP_SHOP ? SHOP_SERVE.y : (v == MAP_FOREST ? FOREST_ENTRY.y : KEEP_DOOR.y + 30)); }
      else if (w == "visitor") { game.visitorTimer = 0; }
      else if (w == "research") { game.s.research[v] = 1; game.rebuildMaps(); }
      else if (w == "wizat") { game.wiz.x = v; game.wiz.y = atoi(b + strlen(b) + 1); }
      else fprintf(stderr, "unknown cheat %s\n", a);
    }
    else if (!strcmp(cmd, "dbg")) {
      int ne = 0, np = 0; for (auto &e : game.en) if (e.alive) { ne++; if (ne < 4) printf("  en %s %.0f,%.0f hp %.0f\n", ENEMIES[e.def].name, e.x, e.y, e.hp); }
      for (auto &p : game.pr) if (p.alive) np++;
      printf("dbg enemies %d shots %d wizhp %.0f down %.1f bolt %.2f wiz %.0f,%.0f spawnLeft %d keep %.0f\n", ne, np, game.wizHp, game.downT, game.boltT, game.wiz.x, game.wiz.y, game.spawnLeft, game.keepHp);
    }
    else if (!strcmp(cmd, "status")) {
      printf("day %d min %.0f gold %u lv %d renown %u map %d wiz %.0f,%.0f panel %d night %d phase %d wave %d/%d keep %.0f served %d kills %d\n",
             game.s.day, game.s.minute, game.s.gold, game.s.level, game.s.renown, game.cur, game.wiz.x, game.wiz.y, game.panel, game.night,
             game.nightPhase, game.wave, game.waves, game.keepHp, game.s.served, game.s.kills);
    }
  }
  return 0;
}
