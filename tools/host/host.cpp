// PC harness: runs the real game code with a scripted finger and writes screenshots (PPM).
// usage: wkhost script.txt outdir [savefile]
// script lines:  wait <seconds> | tap <x> <y> | btn A|B|C | shot <name> | cheat <what> <n> | fresh
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include "../../src/game/game.h"

static uint16_t fb[SCR_W * SCR_H];
static uint32_t simMs = 0;
static std::string savePath = "wk_save.bin";

namespace plat {
void *bigAlloc(size_t n) { return malloc(n); }
void bigFree(void *p) { free(p); }
void present() {}
long readFile(const char *path, void *buf, size_t max) {
  std::string p = std::string("sd") + path;   // the repo's sd/ folder stands in for the card
  FILE *f = fopen(p.c_str(), "rb"); if (!f) return -1;
  long n = (long)fread(buf, 1, max, f); fclose(f); return n;
}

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

// the whole map as one picture (no interface), plus a list of what's on it
static void mapShot(int map, const std::string &base) {
  uint8_t keep = game.cur; float cx0 = game.camX, cy0 = game.camY;
  game.cur = (uint8_t)map;
  Map &m = game.maps[map];
  int W = m.w * TILE, H = m.h * TILE;
  std::vector<uint16_t> big(W * H);
  game.setLighting();
  for (int y = 0; y < H; y += SCR_H)
    for (int x = 0; x < W; x += SCR_W) {
      game.camX = (float)std::min(x, W - SCR_W); game.camY = (float)std::min(y, H - SCR_H);
      game.drawWorld();
      for (int yy = 0; yy < SCR_H; yy++)
        for (int xx = 0; xx < SCR_W; xx++) {
          int X = (int)game.camX + xx, Y = (int)game.camY + yy;
          if (X < W && Y < H) big[Y * W + X] = fb[yy * SCR_W + xx];
        }
    }
  FILE *f = fopen((base + ".ppm").c_str(), "wb");
  fprintf(f, "P6\n%d %d\n255\n", W, H);
  for (int i = 0; i < W * H; i++) {
    uint16_t c = big[i];
    unsigned char p[3] = {(unsigned char)(((c >> 11) & 31) * 255 / 31), (unsigned char)(((c >> 5) & 63) * 255 / 63), (unsigned char)((c & 31) * 255 / 31)};
    fwrite(p, 1, 3, f);
  }
  fclose(f);
  f = fopen((base + ".txt").c_str(), "w");
  for (int i = 0; i < m.nObj; i++) {
    Obj &o = m.objs[i];
    fprintf(f, "%d %d %d %d %s %d %d\n", o.kind, o.x, o.y, o.sprite == NO_SPRITE ? 0 : SPRITES[o.sprite].h, o.sprite == NO_SPRITE ? "-" : spriteName(o.sprite), o.a, o.b);
  }
  for (int i = 0; i < game.s.nDefs; i++) fprintf(f, "def %d %d %d %d\n", game.s.defs[i].type, game.s.defs[i].tx, game.s.defs[i].ty, game.s.defs[i].level);
  fclose(f);
  game.cur = keep; game.camX = cx0; game.camY = cy0;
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
    char cmd[32] = {0}, a[64] = {0}, b[64] = {0}, c3[32] = {0}, c4[32] = {0};
    int n = sscanf(line, "%31s %63s %63s %31s %31s", cmd, a, b, c3, c4);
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
    else if (!strcmp(cmd, "mapshot")) { mapShot(atoi(a), out + "/" + b); }
    else if (!strcmp(cmd, "rawtitle")) {
      // the title scene with no buttons: the source of the boot splash (tools/assets/build_splash.py)
      game.panel = P_TITLE; game.draw(); game.titleArt(); shot(out + "/" + a + ".ppm");
    }
    else if (!strcmp(cmd, "wtap")) { game.worldTap(atof(a), atof(b)); step(Input()); }   // a tap at a map position
    else if (!strcmp(cmd, "build")) { game.placing = (uint8_t)(atoi(a) + 1); }               // choose a defence to place
    else if (!strcmp(cmd, "shot")) {
      step(Input()); shot(out + "/" + a + ".ppm");
      // what is where on that screen (for annotating)
      FILE *f = fopen((out + "/" + a + ".txt").c_str(), "w");
      Map &m = game.maps[game.cur];
      fprintf(f, "cam %d %d\nmap %d\npanel %d\nwiz %d %d\n", (int)game.camX, (int)game.camY, game.cur, game.panel, (int)game.wiz.x, (int)game.wiz.y);
      for (int i = 0; i < m.nObj; i++) { Obj &o = m.objs[i]; fprintf(f, "obj %d %s %d %d %d %d\n", o.kind, o.sprite == NO_SPRITE ? "-" : spriteName(o.sprite), o.x, o.y, o.sprite == NO_SPRITE ? o.hitH : SPRITES[o.sprite].h, o.a); }
      for (int i = 0; i < 6; i++) if (game.vis[i].active && game.vis[i].map == game.cur) fprintf(f, "vis %d %d %d %d\n", game.vis[i].def, game.vis[i].state, (int)game.vis[i].w.x, (int)game.vis[i].w.y);
      if (game.cur == MAP_GROUNDS) {
        for (int i = 0; i < 64; i++) if (game.en[i].alive) fprintf(f, "en %d %d %d %d\n", game.en[i].def, (int)game.en[i].x, (int)game.en[i].y, ENEMIES[game.en[i].def].boss);
        for (int i = 0; i < game.s.nDefs; i++) fprintf(f, "def %d %d %d %d\n", game.s.defs[i].type, game.s.defs[i].tx, game.s.defs[i].ty, game.s.defs[i].level);
        for (int i = 0; i < 40; i++) if (game.pk[i].alive) fprintf(f, "pick %d %d\n", (int)game.pk[i].x, (int)game.pk[i].y);
      }
      fclose(f);
    }
    else if (!strcmp(cmd, "fresh")) { game.newGame(); game.panel = P_NONE; }
    else if (!strcmp(cmd, "cheat")) {
      std::string w = a; int v = atoi(b);
      if (w == "gold") game.s.gold += v;
      else if (w == "level") { game.s.level = v; game.s.renown = renownForLevel(v); }
      else if (w == "minute") game.s.minute = v;
      else if (w == "night") { game.s.minute = NIGHT_START - 0.1f; }
      else if (w == "nights") game.s.nights = v;
      else if (w == "spells") game.s.spells = v;
      else if (w == "essence") game.essence = v;
      else if (w == "keephp") game.keepHp = v;
      else if (w == "wizhp") { game.wizHp = v; if (v <= 0) { game.downT = 6; } }
      else if (w == "boss") { game.spawnEnemy(v, KEEP_DOOR.x - 120, KEEP_DOOR.y + 40); }
      else if (w == "enemy") { game.spawnEnemy(v, KEEP_DOOR.x - 60 - (rand() % 80), KEEP_DOOR.y + 40 + (rand() % 60)); }
      else if (w == "panel") { game.panel = (uint8_t)v; game.scroll = 0; game.sel = -1; }
      else if (w == "tab") { game.tab = v; }
      else if (w == "sel") { game.sel = v; }
      else if (w == "quest") { game.s.quests[v].state = 1; game.s.quests[v].due = game.s.day + 3; }
      else if (w == "met") { for (int i = 0; i < v && i < VISITOR_COUNT; i++) game.s.met[i >> 3] |= 1 << (i & 7); }
      else if (w == "seen") { for (int i = 0; i < v && i < ENEMY_COUNT; i++) game.s.seen[i >> 3] |= 1 << (i & 7); }
      else if (w == "recipes") { if (v) for (int r = 0; r < RECIPE_COUNT; r++) game.learnRecipe(r); }
      else if (w == "talk") {
        // put visitor v at the counter, waiting, and open the conversation
        Visitor &vv = game.vis[0]; vv = Visitor(); vv.active = true; vv.def = (uint8_t)v; vv.map = MAP_SHOP; vv.state = VS_WAIT;
        vv.w.x = SHOP_CUSTOMER.x; vv.w.y = SHOP_CUSTOMER.y; vv.patience = 80; vv.timer = 60;
        if (VISITORS[v].kind == VK_BUYER) { vv.carry = IT_HEAL; vv.shelf = 0; }
        game.s.met[v >> 3] |= 1 << (v & 7);
      }
      else if (w == "open") { game.openDialog(0); }
      else if (w == "act") { game.dialogAction(game.dlg.act[v]); }   // act <option index>: as if that button were tapped
      else if (w == "use") { game.useItem(v); }
      else if (w == "give") { game.s.inv[v] += atoi(c3) ? atoi(c3) : 1; }
      else if (w == "adddef") {
        // adddef <type> <tx> <ty> [level]
        DefState &d = game.s.defs[game.s.nDefs++];
        d.type = (uint8_t)v; d.tx = (uint8_t)atoi(c3); d.ty = (uint8_t)atoi(c4); d.level = 1; d.hp = DEFENCES[v].hp;
        if (game.night) game.rebuildFlow();
      }
      else if (w == "deflevel") { if (game.s.nDefs) game.s.defs[game.s.nDefs - 1].level = (uint8_t)v; }
      else if (w == "served") { game.s.served = (uint16_t)v; }
      else if (w == "spire") { game.s.research[RS_SPIRE] = (uint8_t)v; }
      else if (w == "merge") { game.mergeDefence(v); }
      else if (w == "seldef") { game.selDef = v; game.panel = P_TOWER; }
      else if (w == "phase") { game.nightPhase = v; }
      else if (w == "startwave") { game.startWave(); }
      else if (w == "summary") { game.panel = P_SUMMARY; }
      else if (w == "breach") { game.breached = true; }
      else if (w == "all") { for (int i = 1; i < IT_COUNT; i++) game.s.inv[i] += v; }
      else if (w == "map") { game.enterMap(v, v == MAP_SHOP ? SHOP_SERVE.x : (v == MAP_FOREST ? FOREST_ENTRY.x - 40 : KEEP_DOOR.x), v == MAP_SHOP ? SHOP_SERVE.y : (v == MAP_FOREST ? FOREST_ENTRY.y : KEEP_DOOR.y + 30)); }
      else if (w == "visitor") { game.visitorTimer = 0; }
      else if (w == "research") { game.s.research[v] = 1; game.rebuildMaps(); }
      else if (w == "away") { game.s.away.fenOpen = 1; game.s.away.realmOpen = 1; game.s.away.realmDay = 0; game.enterAway((uint8_t)v, c3[0] ? atoi(c3) : 1); }   // away <1 river|2 fen|3 realm> [depth]
      else if (w == "hermit") { game.talkHermit(); if (v) game.dialogAction(v); }        // hermit [action]
      else if (w == "ferry") { game.ferryPhase = 2; game.ferryX = 180; game.ferryY = 240; game.ferryFolk[0] = 2; game.ferryFolk[1] = 5; }
      else if (w == "glimmer") { game.s.away.glimDepth = (uint8_t)v; game.s.away.glimItem[0] = IT_NIGHTGLASS; game.s.away.glimN[0] = 3; game.s.away.glimGold = 120; }
      else if (w == "log") { game.s.logs[v].crop = (uint8_t)atoi(c3); game.s.logs[v].readyDay = (uint16_t)(game.s.day + atoi(c4)); }   // log <i> <crop> <days>
      else if (w == "wizat") { game.wiz.x = v; game.wiz.y = atoi(c3); }
      else fprintf(stderr, "unknown cheat %s\n", a);
    }
    else if (!strcmp(cmd, "dbg")) {
      int ne = 0, np = 0; for (auto &e : game.en) if (e.alive) { ne++; if (ne < 4) printf("  en %s %.0f,%.0f hp %.0f\n", ENEMIES[e.def].name, e.x, e.y, e.hp); }
      for (auto &p : game.pr) if (p.alive) np++;
      printf("dbg essence %d phase %d wave %d/%d enemies %d shots %d wizhp %.0f down %.1f bolt %.2f wiz %.0f,%.0f spawnLeft %d keep %.0f\n", game.essence, game.nightPhase, game.wave, game.waves, ne, np, game.wizHp, game.downT, game.boltT, game.wiz.x, game.wiz.y, game.spawnLeft, game.keepHp);
    }
    else if (!strcmp(cmd, "status")) {
      printf("day %d min %.0f gold %u lv %d renown %u map %d wiz %.0f,%.0f panel %d night %d phase %d wave %d/%d keep %.0f served %d kills %d\n",
             game.s.day, game.s.minute, game.s.gold, game.s.level, game.s.renown, game.cur, game.wiz.x, game.wiz.y, game.panel, game.night,
             game.nightPhase, game.wave, game.waves, game.keepHp, game.s.served, game.s.kills);
    }
  }
  return 0;
}
