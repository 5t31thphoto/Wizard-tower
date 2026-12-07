#include "game.h"

Game game;

// ------------------------------------------------------------------ walking
bool Walker::go(const Map &m, float tx, float ty, const Obj *nextTo) {
  Path p;
  int sx = (int)x / TILE, sy = (int)y / TILE;
  if (!m.free(sx, sy) && nearestFree(m, sx, sy)) { x = sx * TILE + TILE / 2; y = sy * TILE + TILE / 2; }
  int gx = clampi((int)tx / TILE, 0, m.w - 1), gy = clampi((int)ty / TILE, 0, m.h - 1);
  if (!findPath(m, x, y, gx, gy, p, nextTo)) return false;
  path = p;
  // the last step goes to the exact spot when it's free and reachable in a line
  // (added as one more step after the tile centre, so that last leg is checked too)
  if (!nextTo && path.n > 0 && path.n < 256 && m.free(gx, gy) && lineFree(m, path.x[path.n - 1], path.y[path.n - 1], tx, ty)) {
    path.x[path.n] = (int16_t)tx; path.y[path.n] = (int16_t)ty; path.n++;
  }
  if (path.n == 0) { moving = false; return true; }
  moving = true;
  return true;
}

void Walker::step(float dt) {
  if (!moving) return;
  float left = speed * dt;
  while (left > 0 && path.i < path.n) {
    float tx = path.x[path.i], ty = path.y[path.i];
    float dx = tx - x, dy = ty - y, d = sqrtf(dx * dx + dy * dy);
    if (fabsf(dx) > 0.5f) flip = dx < 0;
    if (d <= left) { x = tx; y = ty; left -= d; path.i++; }
    else { x += dx / d * left; y += dy / d * left; left = 0; }
  }
  walkT += dt;
  if (path.i >= path.n) moving = false;
}

// ------------------------------------------------------------------ setup
void Game::boot(uint16_t *frame) {
  gfx.init(frame);
#ifdef WK_SPRITES_ON_SD
  showSplash("Reading the SD card...");
#else
  showSplash(nullptr);
#endif
  bootError = assetsInit();
  if (bootError) { showSplash(bootError); return; }
  gfx.setLight(1, 1, 1, 1, 1);
  rng.s = plat::ms() * 2654435761u + 1;
  hasSave = loadGame();
  if (!hasSave) newGame();
  panel = P_TITLE;
}

void Game::newGame() {
  memset(&s, 0, sizeof(s));
  s.magic = SAVE_MAGIC;
  s.version = 5;
  s.day = 1;
  s.minute = 7 * 60;
  s.level = 1;
  s.gold = 25;
  s.nPlots = 3;
  s.nShelves = 3;
  for (int i = 0; i < MAX_PLOTS; i++) s.plots[i].crop = 255;
  for (int i = 0; i < 6; i++) s.shelves[i].item = 0;
  // what the wizard starts with
  s.inv[IT_TWIGS] = 4; s.inv[IT_LOG] = 2; s.inv[IT_SAGE] = 3; s.inv[IT_REDBERRY] = 2; s.inv[IT_APPLE] = 2;
  s.inv[IT_SEED_SAGE] = 3; s.inv[IT_SEED_PUMPKIN] = 1; s.inv[IT_SNARE] = 2; s.inv[IT_BARRICADE] = 1;
  s.shelves[0].item = IT_HEAL; s.shelves[0].count = 2;
  s.shelves[1].item = IT_LANTERN; s.shelves[1].count = 1;
  // known recipes: healing, smudge lanterns, snares, barricades
  for (int r = 0; r < RECIPE_COUNT; r++) {
    uint8_t o = RECIPES[r].out;
    if (o == IT_HEAL || o == IT_SNARE || o == IT_BARRICADE || o == IT_LANTERN) s.recipesKnown |= 1u << r;
  }
  s.plots[0].crop = 0; s.plots[0].days = 1; s.plots[0].watered = 0;   // sage, already sprouting
  s.tutorial = 1;
  for (int i = 1; i < IT_COUNT; i++) if (s.inv[i]) learn(i);
  learn(IT_HEAL); learn(IT_LANTERN);
  rebuildMaps();
  cur = MAP_SHOP;
  wiz = Walker();
  wiz.x = SHOP_SERVE.x; wiz.y = SHOP_SERVE.y;
  wiz.speed = 70;
  startDay(true);
  s.minute = 7 * 60;
}

bool Game::loadGame() {
  Save t;
  if (!plat::loadBlob(&t, sizeof(t))) return false;
  if (t.magic != SAVE_MAGIC || t.version != 5) return false;
  s = t;
  rebuildMaps();
  cur = MAP_SHOP;
  wiz = Walker();
  wiz.x = SHOP_SERVE.x; wiz.y = SHOP_SERVE.y;
  wiz.speed = 70;
  night = false;
  for (auto &v : vis) v.active = false;
  visitorTimer = 8;
  if (s.minute >= NIGHT_START) s.minute = NIGHT_START - 30;
  return true;
}

void Game::saveGame() { plat::saveBlob(&s, sizeof(s)); }

void Game::rebuildMaps() {
  int plots = s.nPlots;
  buildGrounds(maps[MAP_GROUNDS], plots);
  buildShop(maps[MAP_SHOP], s.nShelves);
  int zones = (s.research[RS_DEEPWOOD] ? 1 : 0) | (s.research[RS_HOLLOW] ? 2 : 0);
  buildForest(maps[MAP_FOREST], zones);
  // night lanterns around the keep once bought
  if (s.research[RS_LANTERNS]) {
    Map &g = maps[MAP_GROUNDS];
    g.add(SPR_W_LAMP_POST_B, 248, 232, OK_DECOR, 0, 0, 0, 0);
    g.add(SPR_W_LAMP_POST_B, 392, 232, OK_DECOR, 0, 0, 0, 0);
    g.add(SPR_W_POST_LAMP, 210, 300, OK_DECOR, 0, 0, 0, 0);
    g.add(SPR_W_POST_LAMP, 430, 300, OK_DECOR, 0, 0, 0, 0);
    g.rebuildSolid();
  }
}

int Game::nodeKind(int slot, int zone) const {
  int list[24], n = 0;
  for (int i = 0; i < NODE_COUNT; i++) if (NODES[i].zone == zone) list[n++] = i;
  if (!n) return 0;
  uint32_t h = (uint32_t)slot * 2654435761u + 977;
  h ^= h >> 13;
  return list[h % n];
}

// ------------------------------------------------------------------ days
void Game::startDay(bool first) {
  night = false;
  s.minute = DAY_START;
  if (!first) {
    s.day++;
    s.weather = rng.chance(0.2f) ? 1 : 0;
  }
  raining = s.weather == 1;
  growGarden();
  questCheckDue();
  for (auto &v : vis) v.active = false;
  visitorTimer = first ? 6 : 10;
  for (auto &e : en) e.alive = false;
  for (auto &p : pr) p.alive = false;
  for (auto &p : pk) p.alive = false;
  gfx.setLight(1, 1, 1, 1, 1);
  if (!first) {
    say(raining ? "A rainy morning" : "Good morning");
    plat::sound(SND_DAWN);
  }
  saveGame();
}

void Game::enterMap(uint8_t map, float x, float y) {
  if (map != cur) plat::sound(SND_DOOR);
  cur = map;
  wiz.x = x; wiz.y = y; wiz.moving = false;
  pendingObj = -1; pendingVisitor = -1;
  fadeT = 0.35f;
  Map &m = maps[cur];
  camX = clampf(wiz.x - SCR_W / 2, 0, (float)m.w * TILE - SCR_W);
  camY = clampf(wiz.y - SCR_H / 2, -16, (float)m.h * TILE - SCR_H + 24);
}

void Game::advanceClock(float minutes) {
  if (night) return;
  s.minute += minutes;
  if (s.minute >= NIGHT_START) { s.minute = NIGHT_START; startNight(); }
}

void Game::toast(const char *t, uint16_t icon) {
  if (nToasts == 4) { for (int i = 0; i < 3; i++) toasts[i] = toasts[i + 1]; nToasts = 3; }
  Toast &o = toasts[nToasts++];
  strncpy(o.txt, t, sizeof(o.txt) - 1); o.txt[sizeof(o.txt) - 1] = 0;
  o.icon = icon; o.t = 3.2f;
}

void Game::say(const char *big) {
  strncpy(bigMsg, big, sizeof(bigMsg) - 1); bigMsg[sizeof(bigMsg) - 1] = 0;
  bigMsgT = 2.2f;
}

void Game::addItem(int item, int n, bool quiet) {
  if (item <= 0 || item >= IT_COUNT || n <= 0) return;
  learn(item);
  s.inv[item] = (uint16_t)clampi(s.inv[item] + n, 0, 999);
  if (!quiet) {
    char b[48]; snprintf(b, sizeof(b), "+%d %s", n, ITEMS[item].name);
    toast(b, ITEMS[item].sprite);
  }
}

bool Game::takeItem(int item, int n) {
  if (item <= 0 || item >= IT_COUNT || s.inv[item] < n) return false;
  s.inv[item] -= n;
  return true;
}

void Game::addGold(int g) {
  if (g >= 0) { s.gold += g; s.earned += g; }
  else s.gold = (uint32_t)((int)s.gold + g < 0 ? 0 : (int)s.gold + g);
}

void Game::addRenown(int r) {
  s.renown += r;
  while (s.level < 20 && s.renown >= (uint32_t)renownForLevel(s.level + 1)) {
    s.level++;
    char b[48]; snprintf(b, sizeof(b), "Renown level %d!", s.level);
    say(b);
    plat::sound(SND_LEVEL);
    // a recipe idea arrives with each level
    for (int r2 = 0; r2 < RECIPE_COUNT; r2++)
      if (!knowsRecipe(r2) && RECIPES[r2].minLevel <= s.level) {
        s.recipesKnown |= 1u << r2;
        char t[48]; snprintf(t, sizeof(t), "New recipe: %s", ITEMS[RECIPES[r2].out].name);
        toast(t, ITEMS[RECIPES[r2].out].sprite);
        break;
      }
    if (s.level % 2 == 0 && s.level / 2 <= 5) toast("Word of you travels. Stranger folk will call.");
  }
}

bool Game::inGrimoire(int it) const {
  if (knows(it)) return true;
  for (int r = 0; r < RECIPE_COUNT; r++) {
    if (!knowsRecipe(r)) continue;
    if (RECIPES[r].out == it) return true;
    for (int k = 0; k < 3; k++) if (RECIPES[r].in[k] == it) return true;
  }
  return false;
}

int Game::visitorTier() const { return clampi(s.level / 2, 0, 5); }
int Game::enemyTier() const { return clampi((s.level - 1) / 2 + (s.nights >= 6 ? 1 : 0), 0, 4); }

// ------------------------------------------------------------------ the frame
void Game::frame(float dt, const Input &input) {
  if (bootError) return;   // the splash stays up with the message on it
  in = input;
  tapUsed = false;
  if (dt > 0.1f) dt = 0.1f;
  tsec += dt;
  bool paused = panel != P_NONE;
  if (!paused) update(dt);
  else if (panel == P_DIALOG || panel == P_SUMMARY) { /* the world holds still while you talk */ }
  for (int i = 0; i < nToasts; i++) toasts[i].t -= dt;
  while (nToasts && toasts[0].t <= 0) { for (int i = 0; i + 1 < nToasts; i++) toasts[i] = toasts[i + 1]; nToasts--; }
  if (bigMsgT > 0) bigMsgT -= dt;
  if (fadeT > 0) fadeT -= dt;
  if (markerT > 0) markerT -= dt;
  draw();
  drawUi();
  // a tap nothing in the interface took goes to the world
  if (in.tap && !tapUsed && panel == P_NONE) {
    float wx = in.x + camX, wy = in.y + camY;
    worldTap(wx, wy);
  }
}

void Game::update(float dt) {
  if (night) { for (int k = 0; k < nightSpeed; k++) updateNight(dt); return; }
  // the day clock: half a second per minute (the clock waits while you're busy in menus)
  s.minute += dt * 2.0f;
  if (s.minute >= NIGHT_START) { s.minute = NIGHT_START; startNight(); return; }
  if (s.minute >= NIGHT_START - 60 && s.minute - dt * 2.0f < NIGHT_START - 60) {
    toast("The sun is going. Ward the door before dark.");
    plat::sound(SND_BELL);
  }
  updateWizard(dt);
  updateVisitors(dt);
  // brews finish
  static bool readyTold = false;
  if (s.brewItem && brewReady()) {
    if (!readyTold) { toast("The cauldron has done its work.", ITEMS[s.brewItem].sprite); plat::sound(SND_BREW); readyTold = true; }
  } else readyTold = false;
  // effects
  for (auto &f : fx) if (f.alive) { f.t += dt; if (f.t >= f.life) f.alive = false; }
  static float saveT = 0;
  saveT += dt;
  if (saveT > 45) { saveT = 0; saveGame(); }
}

void Game::updateWizard(float dt) {
  Map &m = maps[cur];
  // never inside anything: if it ever happens (a map rebuilt around him), step out
  if (!wiz.moving) {
    int tx = (int)wiz.x / TILE, ty = (int)wiz.y / TILE;
    if (!m.free(tx, ty) && nearestFree(m, tx, ty)) { wiz.x = tx * TILE + TILE / 2; wiz.y = ty * TILE + TILE / 2; }
  }
  if (actT > 0) {
    actT -= dt;
    if (actT <= 0) gatherDone();
  } else {
    bool was = wiz.moving;
    wiz.step(dt);
    if (was && !wiz.moving) {
      if (pendingObj >= 0) { int o = pendingObj; pendingObj = -1; interact(o); }
      else if (pendingVisitor >= 0) { int v = pendingVisitor; pendingVisitor = -1; talkTo(v); }
    }
  }
  // edges: walking off the map changes place
  if (cur == MAP_GROUNDS && wiz.x < 10 && wiz.y > 120 && wiz.y < 190) enterMap(MAP_FOREST, FOREST_ENTRY.x - 24, FOREST_ENTRY.y);
  else if (cur == MAP_FOREST && wiz.x > m.w * TILE - 10) enterMap(MAP_GROUNDS, GROUNDS_FROM_FOREST.x, GROUNDS_FROM_FOREST.y);
  // camera follows
  float tx = clampf(wiz.x - SCR_W / 2, 0, (float)m.w * TILE - SCR_W);
  float ty = clampf(wiz.y - SCR_H / 2 - 8, -18, (float)m.h * TILE - SCR_H + 24);
  float k = clampf(dt * 6, 0, 1);
  camX += (tx - camX) * k; camY += (ty - camY) * k;
}

void Game::worldTap(float wx, float wy) {
  Map &m = maps[cur];
  plat::sound(SND_TAP);
  int ttx = (int)floorf(wx / TILE), tty = (int)floorf(wy / TILE);
  if (night) {
    if (placing) { placeDefence(ttx, tty); return; }
    if (spellArmed >= 0) { castSpell(spellArmed, wx, wy); spellArmed = -1; return; }
    // a defence: its panel (upgrade, remove)
    int d = defAt(ttx, tty);
    if (d < 0) d = defAt(ttx, tty + 1);   // tall towers: tapping the top counts
    if (d >= 0) { selDef = d; panel = P_TOWER; return; }
    // tap a creature to focus it
    for (int i = 0; i < 64; i++) {
      if (!en[i].alive) continue;
      const SpriteDef &sd = SPRITES[ENEMIES[en[i].def].sprite];
      if (fabsf(wx - en[i].x) < sd.w / 2 + 4 && wy > en[i].y - sd.h - 4 && wy < en[i].y + 4) { targetEnemy = i; return; }
    }
    if (downT > 0) return;
    pendingObj = -1;
    if (wiz.go(m, wx, wy)) { markerT = 0.6f; markerX = wx; markerY = wy; }
    return;
  }
  if (actT > 0) return;   // busy
  if (cur == MAP_GROUNDS) {
    int d = defAt(ttx, tty);
    if (d < 0) d = defAt(ttx, tty + 1);
    if (d >= 0 && m.objAt(wx, wy, true) < 0) { selDef = d; panel = P_TOWER; return; }
  }
  // a visitor?
  for (int i = 0; i < 6; i++) {
    Visitor &v = vis[i];
    if (!v.active || v.map != cur) continue;
    const SpriteDef &sd = SPRITES[VISITORS[v.def].sprite];
    if (fabsf(wx - v.w.x) < sd.w / 2 + 3 && wy > v.w.y - sd.h - 3 && wy < v.w.y + 3) {
      if (v.state == VS_WAIT) {
        pendingVisitor = i; pendingObj = -1;
        if (cur == MAP_SHOP) wiz.go(m, SHOP_SERVE.x, SHOP_SERVE.y);
        else wiz.go(m, v.w.x, v.w.y - 4);
        if (!wiz.moving) { pendingVisitor = -1; talkTo(i); }
      } else {
        char b[48]; snprintf(b, sizeof(b), "%s, %s", VISITORS[v.def].name, VISITORS[v.def].title);
        toast(b, VISITORS[v.def].portrait);
      }
      return;
    }
  }
  int o = m.objAt(wx, wy, true);
  pendingVisitor = -1;
  if (o >= 0) {
    Obj &ob = m.objs[o];
    // the counter means: serve whoever is waiting
    if (ob.kind == OK_COUNTER) {
      pendingObj = -1;
      wiz.go(m, SHOP_SERVE.x, SHOP_SERVE.y);
      int w = -1;
      for (int i = 0; i < 6; i++) if (vis[i].active && vis[i].state == VS_WAIT) { w = i; break; }
      if (w >= 0) { pendingVisitor = w; if (!wiz.moving) { pendingVisitor = -1; talkTo(w); } }
      else toast("Nobody is waiting at the counter.");
      return;
    }
    pendingObj = o;
    bool ok = wiz.go(m, ob.x, ob.y, &ob);
    if (!ok) { pendingObj = -1; toast("Can't get there."); return; }
    if (!wiz.moving) { pendingObj = -1; interact(o); }
    markerT = 0.5f; markerX = ob.x; markerY = ob.y;
    return;
  }
  pendingObj = -1;
  if (wiz.go(m, wx, wy)) { markerT = 0.6f; markerX = wx; markerY = wy; }
}
