#include <string>
#include <stdlib.h>
#include <stdio.h>
// Soak test for Wizard's Keep. Runs the real game code with no screen and checks, every frame,
// the things that must never happen:
//   - the wizard standing inside anything solid, or off the map
//   - a visitor wedged somewhere for minutes
//   - a creature alive for minutes (stuck on something)
//   - a night that never ends, a day clock that runs backwards
//   - positions that are not numbers
// Three parts:
//   1. tap every tile of every map and walk there (the play fields are safe to click)
//   2. walk to and use every interactive object on every map
//   3. a bot plays many days and nights (sensible play plus random taps and buttons)
// usage: soak [days] [seed]       exit code 0 = clean, 1 = something broke (printed)
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../../src/game/game.h"

static uint16_t fb[SCR_W * SCR_H];
static uint32_t simMs = 0;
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
bool saveBlob(const void *, size_t) { return true; }
bool loadBlob(void *, size_t) { return false; }
}

static Rng brng;
static int failures = 0;
static void fail(const char *what) {
  if (failures < 40) printf("FAIL day %d min %.0f night %d map %d wiz %.0f,%.0f: %s\n", game.s.day, game.s.minute, game.night, game.cur, game.wiz.x, game.wiz.y, what);
  failures++;
}

static float visAge[6], enAge[64];
static float nightClock = 0;

static void check(float dt) {
  Map &m = game.maps[game.cur];
  if (!(game.wiz.x == game.wiz.x) || !(game.wiz.y == game.wiz.y)) fail("wizard position is NaN");
  int tx = (int)game.wiz.x / TILE, ty = (int)game.wiz.y / TILE;
  if (!m.inside(tx, ty)) fail("wizard off the map");
  else if (!m.free(tx, ty)) {
    char b[160]; int k = snprintf(b, sizeof(b), "wizard inside something solid (tile %d,%d moving %d):", tx, ty, game.wiz.moving);
    for (int i = 0; i < m.nObj && k < 150; i++) {
      Obj &o = m.objs[i]; if (o.fx0 > o.fx1) continue;
      int ox = o.x / TILE, oy = (o.y - 1) / TILE;
      if (tx >= ox + o.fx0 && tx <= ox + o.fx1 && ty >= oy + o.fy0 && ty <= oy + o.fy1) k += snprintf(b + k, sizeof(b) - k, " %s", o.sprite == NO_SPRITE ? "-" : spriteName(o.sprite));
    }
    fail(b);
    static int shown = 0;
    if (shown++ < 2) {
      printf("   path (%d/%d):", game.wiz.path.i, game.wiz.path.n);
      for (int i = 0; i < game.wiz.path.n && i < 12; i++) printf(" %d,%d", game.wiz.path.x[i], game.wiz.path.y[i]);
      printf("\n");
    }
  }
  for (int i = 0; i < 6; i++) {
    Visitor &v = game.vis[i];
    if (!v.active) { visAge[i] = 0; continue; }
    if (game.panel == P_NONE) visAge[i] += dt;   // the day waits while a panel is open
    if (visAge[i] > 420) { char b[120]; snprintf(b, sizeof(b), "visitor %s around 7 minutes: state %d map %d at %.0f,%.0f moving %d", VISITORS[v.def].name, v.state, v.map, v.w.x, v.w.y, v.w.moving); fail(b); visAge[i] = -1e9f; }
    Map &vm = game.maps[v.map];
    int vx = (int)v.w.x / TILE, vy = (int)v.w.y / TILE;
    if (vm.inside(vx, vy) && !vm.free(vx, vy) && v.state != VS_OUT) fail("a visitor is inside something solid");
  }
  for (int i = 0; i < 64; i++) {
    Enemy &e = game.en[i];
    if (!e.alive) { enAge[i] = 0; continue; }
    enAge[i] += dt;
    if (!(e.x == e.x)) fail("creature position is NaN");
    if (e.x < -40 || e.y < -40 || e.x > m.w * TILE + 40 || e.y > m.h * TILE + 40) { if (game.wild) fail("a creature wandered off the map"); }
    if (game.wild && ENEMIES[e.def].ability != EA_FLY && ENEMIES[e.def].ability != EA_GHOST) {
      int ex = (int)e.x / TILE, ey = (int)(e.y - 2) / TILE;
      if (m.inside(ex, ey) && (m.ground[ey * m.w + ex] == G_WATER || m.ground[ey * m.w + ex] == G_VOID)) fail("a walking creature is standing on water or the void");
    }
    if (!game.night) { enAge[i] = 0; continue; }   // by day (the fen, the mid-realm) they live all day at home
    if (enAge[i] > 150) { char b[96]; snprintf(b, sizeof(b), "%s alive 150 s at %.0f,%.0f (stuck?)", ENEMIES[e.def].name, e.x, e.y); fail(b); enAge[i] = -1e9f; }
  }
  if (game.night) {
    nightClock += dt;
    if (nightClock > 1500) { fail("a night has lasted 25 minutes"); nightClock = -1e9f; }
  } else nightClock = 0;
}

static void frame(Input in, float dt = 0.033f) {
  simMs += 33;
  game.frame(dt, in);
  check(dt * (game.night ? game.nightSpeed : 1));
}
static void idle(float secs) { for (int i = 0; i < (int)(secs * 30); i++) frame(Input()); }
static void tap(int x, int y) { Input in; in.tap = true; in.x = x; in.y = y; frame(in); frame(Input()); }
static void button(char c) { Input in; if (c == 'A') in.btnA = true; if (c == 'B') in.btnB = true; if (c == 'C') in.btnC = true; frame(in); }
static void closeAll() { for (int k = 0; k < 4 && game.panel != P_NONE && game.panel != P_SUMMARY && game.panel != P_DIALOG; k++) button('C'); }

// walk somewhere and wait until the wizard stops (or give up)
static bool walkSettle(float maxSecs) {
  for (int i = 0; i < (int)(maxSecs * 30); i++) {
    frame(Input());
    if (!game.wiz.moving && game.actT <= 0 && game.pendingObj < 0) return true;
  }
  return false;
}

// ---------------------------------------------------------------- 1. every tile
// every zone of the forest open, the spawn logs built: so the tests reach everything there is
static void openEverything() {
  game.s.research[RS_DEEPWOOD] = game.s.research[RS_HOLLOW] = game.s.research[RS_BARROW] = 1;
  game.s.research[RS_LOGS] = game.s.research[RS_CELLAR] = 1;
  game.rebuildMaps();
}

static void tapEveryTile() {
  for (int map = 0; map < MAP_COUNT; map++) {
    game.newGame(); game.panel = P_NONE; openEverything();
    game.s.minute = 8 * 60;
    Map &m = game.maps[map];
    int tested = 0, stuck = 0;
    for (int ty = 0; ty < m.h; ty++)
      for (int tx = 0; tx < m.w; tx++) {
        game.cur = (uint8_t)map;
        game.night = false; game.s.minute = 8 * 60;     // keep it daytime for this test
        // start somewhere sensible
        Spot st = map == MAP_SHOP ? SHOP_SERVE : (map == MAP_FOREST ? Spot{(int16_t)(FOREST_ENTRY.x - 24), FOREST_ENTRY.y} : Spot{KEEP_DOOR.x, (int16_t)(KEEP_DOOR.y + 24)});
        game.wiz.x = st.x; game.wiz.y = st.y; game.wiz.moving = false; game.pendingObj = -1; game.pendingVisitor = -1; game.actT = 0;
        game.panel = P_NONE;
        game.worldTap(tx * TILE + 8, ty * TILE + 8);
        if (!walkSettle(40)) { stuck++; char b[64]; snprintf(b, sizeof(b), "walk to tile %d,%d on map %d never finished", tx, ty, map); fail(b); }
        // whatever opened (a panel, a dialogue, another map), put it back
        if (game.panel == P_DIALOG) { game.panel = P_NONE; }
        closeAll();
        if (game.cur != map) { game.cur = (uint8_t)map; tested++; continue; }   // walked off to another place: fine
        int wx = (int)game.wiz.x / TILE, wy = (int)game.wiz.y / TILE;
        if (!game.maps[game.cur].free(wx, wy)) { char b[80]; snprintf(b, sizeof(b), "after tapping tile %d,%d the wizard is in something solid", tx, ty); fail(b); }
        tested++;
      }
    printf("tap every tile: map %d, %d tiles, %d did not finish\n", map, tested, stuck);
  }
}

// ---------------------------------------------------------------- 2. every object
// the places down the roads and through the portal: every tile, every object, and a fight
static void awayPlaces() {
  struct Case { uint8_t kind; int depth; int level; } cases[] = {
      {AW_RIVER, 1, 6}, {AW_FEN, 1, 12}, {AW_FEN, 1, 18}, {AW_REALM, 1, 20}, {AW_REALM, 5, 20}, {AW_REALM, 8, 22},
      {AW_REALM, 13, 24}, {AW_REALM, 20, 26}, {AW_REALM, 27, 28}, {AW_REALM, 41, 30}};
  for (auto &c : cases) {
    game.newGame(); game.panel = P_NONE; openEverything();
    game.s.level = (uint8_t)c.level; game.s.spells = 0xF; game.s.gold = 2000; game.s.minute = 8 * 60;
    game.s.away.fenOpen = 1; game.s.away.realmOpen = 1;
    for (int i = 1; i < IT_COUNT; i++) game.s.inv[i] += 3;
    game.enterAway(c.kind, c.depth);
    Map &m = game.maps[MAP_AWAY];
    Spot entry = {(int16_t)game.wiz.x, (int16_t)game.wiz.y};
    // nothing you can use, and nothing that stands, may be out on the water or the void
    for (int o = 0; o < m.nObj; o++) {
      const Obj &ob = m.objs[o];
      int tx = ob.x / TILE, ty = (ob.y - 1) / TILE;
      if (!m.inside(tx, ty) || ob.kind == OK_EXIT) continue;
      uint8_t g = m.ground[ty * m.w + tx];
      bool wet = g == G_WATER || g == G_VOID;
      bool allowed = ob.kind == OK_DECOR && (ob.sprite == SPR_W_WALL_LONG || ob.sprite == SPR_W_WALL_BIT);   // the drowned church stands in its mere
      if (wet && !allowed) { char b[96]; snprintf(b, sizeof(b), "away %d: object kind %d stands on water/void at %d,%d", c.kind, ob.kind, tx, ty); fail(b); }
    }
    for (auto &e : game.en) if (e.alive && ENEMIES[e.def].ability != EA_FLY && ENEMIES[e.def].ability != EA_GHOST && !m.free((int)e.x / TILE, (int)(e.y - 2) / TILE))
      fail("a creature starts on unwalkable ground");
    // every tile, with the creatures out of the way
    for (auto &e : game.en) e.alive = false;
    int tested = 0, stuck = 0;
    for (int ty = 0; ty < m.h; ty++)
      for (int tx = 0; tx < m.w; tx++) {
        if (game.cur != MAP_AWAY) game.enterAway(c.kind, c.depth), entry = {(int16_t)game.wiz.x, (int16_t)game.wiz.y};
        for (auto &e : game.en) e.alive = false;
        game.s.minute = 8 * 60;
        game.wiz.x = entry.x; game.wiz.y = entry.y; game.wiz.moving = false; game.pendingObj = -1; game.actT = 0; game.panel = P_NONE;
        game.worldTap(tx * TILE + 8, ty * TILE + 8);
        if (!walkSettle(40)) { stuck++; char b[64]; snprintf(b, sizeof(b), "away %d: walk to %d,%d never finished", c.kind, tx, ty); fail(b); }
        if (game.panel == P_DIALOG) game.panel = P_NONE;
        if (game.panel == P_SUMMARY) game.panel = P_NONE;
        closeAll();
        tested++;
      }
    // every object (not the way down: that builds a new map)
    if (game.cur != MAP_AWAY) game.enterAway(c.kind, c.depth);
    int used = 0;
    for (int o = 0; o < game.maps[MAP_AWAY].nObj; o++) {
      if (game.cur != MAP_AWAY) break;
      Obj &ob = game.maps[MAP_AWAY].objs[o];
      if (ob.kind == OK_DECOR || ob.kind == OK_RIFT || ob.kind == OK_EXIT || ob.hidden) continue;
      for (auto &e : game.en) e.alive = false;
      game.wiz.x = entry.x; game.wiz.y = entry.y; game.wiz.moving = false; game.panel = P_NONE; game.actT = 0;
      int h = ob.sprite == NO_SPRITE ? ob.hitH / 2 : (ob.kind == OK_NODE ? 6 : SPRITES[ob.sprite].h / 2);
      game.worldTap(ob.x, ob.y - h);
      walkSettle(40); idle(1.5f);
      if (game.panel == P_DIALOG) { for (int k = 0; k < game.dlg.nOpt; k++) if (game.dlg.optOk[k] && game.panel == P_DIALOG) game.dialogAction(game.dlg.act[k]); }
      if (game.panel == P_BARTER) tap(278, 94);
      if (game.panel == P_DIALOG) game.panel = P_NONE;
      closeAll();
      if (game.panel != P_NONE && game.panel != P_SUMMARY) { char b[64]; snprintf(b, sizeof(b), "away panel %d would not close", game.panel); fail(b); game.panel = P_NONE; }
      used++;
    }
    // a fight: back in fresh, then walk at the creatures and cast now and then
    game.panel = P_NONE;
    if (game.cur == MAP_AWAY) game.leaveAway(false);
    game.panel = P_NONE; game.s.away.realmDay = 0;
    game.enterAway(c.kind, c.depth);
    int kills0 = game.s.kills, falls = 0;
    for (int k = 0; k < 90 * 30 && game.cur == MAP_AWAY; k++) {
      if (k % 45 == 0) {
        int t = game.nearestEnemy(game.wiz.x, game.wiz.y, 4000);
        if (t >= 0) game.worldTap(fmaxf(40, game.en[t].x - 30), game.en[t].y);
      }
      if (k % 200 == 0 && game.mana > 40) game.castSpell(brng.range(0, 3), game.wiz.x + 20, game.wiz.y);
      if (game.panel == P_SUMMARY) { falls++; break; }
      frame(Input());
    }
    printf("away %d depth %d (lv %d): %d tiles (%d stuck), %d objects, fight: %d beaten%s\n", c.kind, c.depth, c.level, tested, stuck, used,
           game.s.kills - kills0, game.panel == P_SUMMARY ? (game.summaryKind == 2 ? ", fell" : ", out") : "");
    game.panel = P_NONE;
    if (game.cur == MAP_AWAY) game.leaveAway(false);
    game.panel = P_NONE;
  }
}

static void useEveryObject() {
  game.newGame(); game.panel = P_NONE; openEverything();
  for (int i = 1; i < IT_COUNT; i++) game.s.inv[i] += 5;
  game.s.gold = 2000;
  int used = 0;
  for (int map = 0; map < MAP_COUNT; map++) {
    Map &m = game.maps[map];
    for (int o = 0; o < m.nObj; o++) {
      if (m.objs[o].kind == OK_DECOR || m.objs[o].hidden) continue;
      game.s.minute = 9 * 60;
      game.cur = (uint8_t)map;
      Spot st = map == MAP_SHOP ? SHOP_SERVE : (map == MAP_FOREST ? Spot{(int16_t)(FOREST_ENTRY.x - 24), FOREST_ENTRY.y} : Spot{KEEP_DOOR.x, (int16_t)(KEEP_DOOR.y + 24)});
      game.wiz.x = st.x; game.wiz.y = st.y; game.wiz.moving = false; game.panel = P_NONE; game.actT = 0;
      Obj &ob = game.maps[map].objs[o];
      int h = ob.sprite == NO_SPRITE ? ob.hitH / 2 : SPRITES[ob.sprite].h / 2;
      if (ob.kind == OK_NODE) h = 6;
      uint8_t kind = ob.kind;
      game.worldTap(ob.x, ob.y - h);
      walkSettle(40);
      idle(2.0f);
      if (game.panel == P_CONFIRM) { tap(200, 148); }      // answer "No"
      if (game.panel == P_DIALOG) game.panel = P_NONE;
      closeAll();
      if (game.panel != P_NONE && game.panel != P_SUMMARY) { char b[64]; snprintf(b, sizeof(b), "panel %d would not close after using object kind %d", game.panel, kind); fail(b); game.panel = P_NONE; }
      if (game.night) { game.night = false; game.startDay(false); game.panel = P_NONE; }
      used++;
    }
  }
  printf("used %d interactive objects\n", used);
}

// ---------------------------------------------------------------- 3. the bot
static void botDay() {
  Map &m = game.maps[game.cur];
  int r = brng.range(0, 99);
  // serve anyone waiting (that's what the counter is for)
  for (int i = 0; i < 6; i++) if (game.vis[i].active && game.vis[i].state == VS_WAIT && r < 60) {
    if (game.cur != MAP_SHOP) { game.enterMap(MAP_SHOP, SHOP_DOOR.x, SHOP_DOOR.y - 12); }
    game.worldTap(game.vis[i].w.x, game.vis[i].w.y - 10);
    walkSettle(20);
    if (game.panel == P_DIALOG) {
      // pick the first enabled answer, then goodbye
      for (int k = 0; k < game.dlg.nOpt; k++) if (game.dlg.optOk[k]) { game.dialogAction(game.dlg.act[k]); break; }
      if (game.panel == P_DIALOG && game.dlg.nOpt) game.dialogAction(game.dlg.act[0]);
      if (game.panel == P_DIALOG) game.dialogAction(DA_CLOSE);   // "Goodbye"
    }
    return;
  }
  if (r < 35) {
    // use something
    int tries = 0, o = -1;
    while (tries++ < 20) { int k = brng.range(0, m.nObj - 1); if (m.objs[k].kind != OK_DECOR) { o = k; break; } }
    if (o >= 0) {
      Obj &ob = m.objs[o];
      int h = ob.sprite == NO_SPRITE ? ob.hitH / 2 : (ob.kind == OK_NODE ? 6 : SPRITES[ob.sprite].h / 2);
      game.worldTap(ob.x, ob.y - h);
      walkSettle(25);
      idle(1.5f);
      // panels: do the obvious thing
      if (game.panel == P_BREW) tap(274, 64);                 // brew the first recipe
      if (game.panel == P_SHELF) tap(40, 110);                // stock the first thing
      if (game.panel == P_PLANT) tap(40, 76);                 // plant the first seed
      if (game.panel == P_LOG) tap(40, 98);                   // rub the first mushroom into the log
      if (game.panel == P_BARTER) tap(278, 94);               // swap the first offer
      if (game.panel == P_REALM) tap(60, 124);                // begin at depth 1
      if (game.panel == P_DIALOG && game.dlg.visitor <= -2 && game.dlg.nOpt) game.dialogAction(game.dlg.act[brng.range(0, game.dlg.nOpt - 1)]);
      if (game.panel == P_RESEARCH) tap(268, 64);             // study the first topic
      if (game.panel == P_MARKET) tap(50, 76);                // buy a seed
      if (game.panel == P_CONFIRM) tap(104, 148);             // yes (sleep)
      idle(0.3f);
      closeAll();
    }
  } else if (r < 70) {
    // wander: tap anywhere on screen
    tap(brng.range(0, 319), brng.range(20, 200));
    walkSettle(20);
  } else if (r < 78) {
    // change place
    int to = brng.range(0, 5);
    if (game.cur == MAP_AWAY) { game.leaveAway(false); if (game.panel == P_SUMMARY) game.panel = P_NONE; }
    else if (to == 3) game.roadEnd(AW_RIVER);
    else if (to == 4) game.roadEnd(AW_FEN);
    else if (to == 5 && game.s.away.realmOpen && game.s.away.realmDay != game.s.day) game.enterAway(AW_REALM, 1);
    else if (to == MAP_SHOP) game.enterMap(MAP_SHOP, SHOP_DOOR.x, SHOP_DOOR.y - 12);
    else if (to == MAP_FOREST) game.enterMap(MAP_FOREST, FOREST_ENTRY.x - 24, FOREST_ENTRY.y);
    else game.enterMap(MAP_GROUNDS, GROUNDS_FROM_SHOP.x, GROUNDS_FROM_SHOP.y);
  } else if (r < 86) {
    // poke the interface
    button("ABC"[brng.range(0, 2)]);
    for (int k = 0; k < 3; k++) tap(brng.range(0, 319), brng.range(0, 239));
    closeAll();
    if (game.panel == P_DIALOG) game.panel = P_NONE;
  } else idle(brng.range(1, 6));
}

static void botNight() {
  if (game.panel == P_SUMMARY) { idle(0.5f); tap(160, 200); return; }
  if (game.panel == P_TOWER) { if (brng.chance(0.5f)) tap(66, 213); else button('C'); return; }
  if (game.panel != P_NONE) { button('C'); return; }
  int r = brng.range(0, 99);
  if (game.nightPhase == 0) {
    if (r < 50) {
      // build something on a valid tile near the keep
      int t = brng.range(0, DF_COUNT - 1);
      game.placing = (uint8_t)(t + 1);
      for (int k = 0; k < 40; k++) {
        int tx = brng.range(8, 32), ty = brng.range(6, 24);
        if (game.canPlace(t, tx, ty)) { game.worldTap(tx * TILE + 8, ty * TILE + 8); break; }
      }
      game.placing = 0;
    } else if (r < 60) {
      // tap a placed defence and maybe upgrade it
      if (game.s.nDefs) { DefState &d = game.s.defs[brng.range(0, game.s.nDefs - 1)]; game.worldTap(d.tx * TILE + 8, d.ty * TILE + 8); }
    } else if (r < 75) tap(246, 46);       // send the wave now
    else idle(2);
  } else {
    if (r < 25) tap(brng.range(0, 319), brng.range(40, 200));          // walk / focus
    else if (r < 35) tap(brng.range(0, 3) * 42 + 20, 220);             // a spell or a potion
    else if (r < 40) tap(300, 46);                                     // speed
    else if (r < 45) button("ABC"[brng.range(0, 2)]);
    else idle(1.5f);
  }
}

// a night where nobody does anything must still end (the keep holds or is breached)
static void idleNight(int nights) {
  game.newGame(); game.panel = P_NONE;
  game.s.nights = nights; game.s.level = 1 + nights / 2;
  game.s.minute = NIGHT_START - 0.1f;
  idle(0.2f);
  int frames = 0;
  while (game.panel != P_SUMMARY && frames < 30 * 1200) { frame(Input()); frames++; }
  printf("idle night %d: %s after %d s (keep %s, %.0f/%.0f left)\n", nights + 1, game.panel == P_SUMMARY ? "ended" : "DID NOT END", frames / 30, game.breached ? "breached" : "held", game.keepHp, game.keepMax);
  if (game.panel != P_SUMMARY) fail("an idle night never ended");
}

int main(int argc, char **argv) {
  int days = argc > 1 ? atoi(argv[1]) : 12;
  brng.s = argc > 2 ? (uint32_t)atoi(argv[2]) : 7;
  setvbuf(stdout, nullptr, _IONBF, 0);
  game.boot(fb);
  game.skipWorldDraw = true;
  if (argc <= 3) { tapEveryTile(); useEveryObject(); awayPlaces(); idleNight(0); idleNight(1); idleNight(2); idleNight(4); idleNight(9); }
  game.newGame(); game.panel = P_NONE;
  // SOAK_LEVEL=n: start the bot at renown level n with the bookcase studied up to it (late game)
  if (getenv("SOAK_LEVEL")) {
    int L = atoi(getenv("SOAK_LEVEL"));
    game.s.level = (uint8_t)L; game.s.renown = (uint32_t)renownForLevel(L); game.s.nights = (uint16_t)(L * 2);
    game.s.gold = 3000;
    for (int r = 0; r < RS_COUNT; r++) if (!researchRepeats(r) && RESEARCH[r].minLevel <= L) game.s.research[r] = 1;
    game.s.spells = 0xF; game.s.nPlots = 9;
    game.s.away.init = 1; game.s.away.fenOpen = L >= 12; game.s.away.realmOpen = L >= 20; game.s.away.bossesBeaten = L >= 20 ? 0x3F : 0;
    for (int i = 0; i < MAX_LOGS; i++) game.s.logs[i].crop = 255;
    for (int r = 0; r < RECIPE_COUNT; r++) if (RECIPES[r].minLevel <= L) game.learnRecipe(r);
    for (int i = 1; i < IT_COUNT; i++) game.s.inv[i] += 4;
    game.rebuildMaps();
  }
  int lastDay = 0, nightsSeen = 0, served0 = 0;
  float lastMin = 0;
  uint32_t steps = 0;
  while (game.s.day <= days && steps < 4000000) {
    steps++;
    if (!game.night && game.s.day == lastDay && game.s.minute + 0.5f < lastMin && game.panel == P_NONE) fail("the clock went backwards");
    if (game.s.day != lastDay) {
      printf("day %2d  lv %d  gold %5u  renown %4u  served %3d  nights %d  kills %4d  defences %d  recipes %d\n",
             game.s.day, game.s.level, game.s.gold, game.s.renown, game.s.served - served0, game.s.nights, game.s.kills, game.s.nDefs,
             []{ int n = 0; for (int r = 0; r < RECIPE_COUNT; r++) n += game.knowsRecipe(r); return n; }());
      served0 = game.s.served;
      lastDay = game.s.day;
    }
    lastMin = game.s.minute;
    if (game.night) { botNight(); if (game.panel == P_SUMMARY) nightsSeen++; }
    else botDay();
    if (game.panel == P_TITLE) game.panel = P_NONE;
    if (!game.night && game.panel == P_SUMMARY && game.summaryKind) { tap(160, 200); }
  }
  printf("bot finished: day %d, %d nights, %d failures\n", game.s.day, game.s.nights, failures);
  return failures ? 1 : 0;
}
