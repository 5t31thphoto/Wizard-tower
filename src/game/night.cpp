// The night: a tower defense. The portal and the road spit out waves of creatures that follow the
// shortest way to the keep door. Between waves you build and upgrade defences with essence (and
// any charms you brewed by day); during waves the wizard fights alongside them.
#include "game.h"

static const int DOOR_TX = 20, DOOR_TY = 13;

static int lanesOpen(int nights) { return nights >= 2 ? 3 : 2; }

// ------------------------------------------------------------------ small helpers
void Game::addFx(uint8_t kind, float x, float y, uint16_t color, const char *txt, float life, float x2, float y2) {
  for (auto &f : fx) {
    if (f.alive) continue;
    f.alive = true; f.kind = kind; f.x = x; f.y = y; f.x2 = x2; f.y2 = y2; f.t = 0; f.life = life; f.color = color;
    f.txt[0] = 0;
    if (txt) { strncpy(f.txt, txt, 11); f.txt[11] = 0; }
    return;
  }
}

void Game::shoot(float x, float y, float tx, float ty, float speed, float dmg, uint8_t kind, bool hostile, int target) {
  for (auto &p : pr) {
    if (p.alive) continue;
    float dx = tx - x, dy = ty - y, d = sqrtf(dx * dx + dy * dy) + 0.01f;
    p.alive = true; p.x = x; p.y = y; p.vx = dx / d * speed; p.vy = dy / d * speed;
    p.dmg = dmg; p.life = 2.0f; p.kind = kind; p.hostile = hostile; p.target = (int16_t)target;
    return;
  }
}

int Game::nearestEnemy(float x, float y, float range, int except) const {
  int best = -1; float bd = range * range;
  for (int i = 0; i < 64; i++) {
    if (!en[i].alive || i == except) continue;
    float d = dist2(x, y, en[i].x, en[i].y - 8);
    if (d < bd) { bd = d; best = i; }
  }
  return best;
}

static float defX(const DefState &d) { return d.tx * TILE + 8.0f; }
static float defY(const DefState &d) { return d.ty * TILE + 14.0f; }
static float lvlMul(const DefState &d) { return d.level >= GREATER_LEVEL ? 6.0f : 1.0f + 0.6f * (d.level - 1); }
static float lvlRate(const DefState &d) { return d.level >= GREATER_LEVEL ? 0.45f : 1.0f - 0.15f * (d.level - 1); }

float Game::defRange(const DefState &d) const {
  const DefenceDef &dd = DEFENCES[d.type];
  if (d.level >= GREATER_LEVEL) return dd.kind == DK_TOWER ? dd.range * 1.4f + 30 : dd.range * 2.0f;
  return dd.range + (dd.kind == DK_TOWER ? 10.0f * (d.level - 1) : 0);
}

int Game::defAt(int tx, int ty) const {
  for (int i = 0; i < s.nDefs; i++) if (s.defs[i].tx == tx && s.defs[i].ty == ty) return i;
  return -1;
}

// three of a kind at full strength fuse into one greater work, in place of the one you tapped
int Game::mergePartners(int d, int out[2]) const {
  if (!s.research[RS_GREATER]) return 0;
  const DefState &me = s.defs[d];
  if (me.level != defMaxLevel()) return 0;
  int n = 0; float best[2] = {1e9f, 1e9f};
  for (int i = 0; i < s.nDefs; i++) {
    if (i == d || s.defs[i].type != me.type || s.defs[i].level != defMaxLevel()) continue;
    float dd = (float)((s.defs[i].tx - me.tx) * (s.defs[i].tx - me.tx) + (s.defs[i].ty - me.ty) * (s.defs[i].ty - me.ty));
    if (dd < best[0]) { best[1] = best[0]; out[1] = out[0]; best[0] = dd; out[0] = i; n = n < 2 ? n + 1 : 2; }
    else if (dd < best[1]) { best[1] = dd; out[1] = i; n = n < 2 ? n + 1 : 2; }
  }
  return n >= 2 ? 2 : 0;
}
void Game::mergeDefence(int d) {
  int p[2];
  if (!mergePartners(d, p)) return;
  DefState &me = s.defs[d];
  int ty = me.type, tx = me.tx, tty = me.ty;
  addFx(FX_RING, tx * TILE + 8, tty * TILE + 8, 0xFFE0, nullptr, 0.9f);
  for (int k = 0; k < 2; k++) addFx(FX_BOLT_LINE, s.defs[p[k]].tx * TILE + 8, s.defs[p[k]].ty * TILE + 4, 0xFFE0, nullptr, 0.4f, tx * TILE + 8, tty * TILE + 4);
  // take the two partners away (the higher index first, so the lower one doesn't move)
  int a = p[0] > p[1] ? p[0] : p[1], b = p[0] > p[1] ? p[1] : p[0];
  const int gone[2] = {a, b};
  for (int r : gone) { for (int i = r; i + 1 < s.nDefs; i++) { s.defs[i] = s.defs[i + 1]; defRt[i] = defRt[i + 1]; } s.nDefs--; }
  for (int i = 0; i < s.nDefs; i++) if (s.defs[i].type == ty && s.defs[i].tx == tx && s.defs[i].ty == tty) {
    s.defs[i].level = GREATER_LEVEL;
    if (DEFENCES[ty].kind == DK_BLOCK) s.defs[i].hp = (int16_t)(DEFENCES[ty].hp * 6);
    selDef = i;
  }
  char b2[64]; snprintf(b2, sizeof(b2), "Three became one: %s", GREATER_NAME[ty]);
  toast(b2);
  plat::sound(SND_LEVEL);
  rebuildFlow();
}

int Game::upgradeCost(int d) const {
  const DefState &df = s.defs[d];
  if (df.level >= defMaxLevel()) return 0;
  return (int)(DEFENCES[df.type].cost * (df.level == 1 ? 1.2f : df.level == 2 ? 2.4f : 4.0f));
}

// ------------------------------------------------------------------ the way they come
void Game::rebuildFlow() {
  Map &m = maps[MAP_GROUNDS];
  memset(barricadeCost, 0, sizeof(barricadeCost));
  for (int i = 0; i < s.nDefs; i++)
    if (s.defs[i].type == DF_BARRICADE && s.defs[i].hp > 0) barricadeCost[s.defs[i].ty * m.w + s.defs[i].tx] = 14;
  buildFlow(m, DOOR_TX, DOOR_TY, barricadeCost, flow);
  buildFlow(m, DOOR_TX, DOOR_TY, nullptr, flowGhost);
  markRoutes();
}

// every tile a creature will step on, following the flow downhill from each open gate
void Game::markRoutes() {
  Map &m = maps[MAP_GROUNDS];
  memset(routeMask, 0, sizeof(routeMask));
  static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
  for (int g = 0; g < lanesOpen(s.nights); g++) {
    int tx = clampi(NIGHT_SPAWN[g].x / TILE, 0, m.w - 1), ty = clampi(NIGHT_SPAWN[g].y / TILE, 0, m.h - 1);
    for (int step = 0; step < 200; step++) {
      int c = ty * m.w + tx;
      routeMask[c] = 1;
      if (flow[c] == 0 || flow[c] == 0xFFFF) break;
      int best = c;
      for (int q = 0; q < 4; q++) {
        int nx = tx + DX[q], ny = ty + DY[q];
        if (m.inside(nx, ny) && flow[ny * m.w + nx] < flow[best]) best = ny * m.w + nx;
      }
      if (best == c) break;
      tx = best % m.w; ty = best / m.w;
    }
  }
  // the whole width of a trail counts: creatures brush past the next tile over
  static uint8_t wide[MAX_TW * MAX_TH];
  memcpy(wide, routeMask, sizeof(wide));
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) {
      if (!routeMask[y * m.w + x]) continue;
      for (int q = 0; q < 4; q++) {
        int nx = x + DX[q], ny = y + DY[q];
        if (!m.free(nx, ny)) continue;
        uint8_t g = m.ground[ny * m.w + nx];
        if (g == G_DIRT || g == G_COBBLE || g == G_COBBLE_B) wide[ny * m.w + nx] = 1;
      }
    }
  memcpy(routeMask, wide, sizeof(wide));
  // towers must stand within 4 tiles of the route (value 2 = near the route, not on it)
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) {
      if (routeMask[y * m.w + x] != 1) continue;
      for (int dy = -4; dy <= 4; dy++)
        for (int dx = -4; dx <= 4; dx++) {
          int nx = x + dx, ny = y + dy;
          if (m.inside(nx, ny) && routeMask[ny * m.w + nx] == 0) routeMask[ny * m.w + nx] = 2;
        }
    }
}

bool Game::canPlace(int type, int tx, int ty, const char **why) const {
  const Map &m = maps[MAP_GROUNDS];
  const char *w = nullptr;
  const DefenceDef &d = DEFENCES[type];
  if (!m.inside(tx, ty)) w = "That's off the grounds.";
  else if (defAt(tx, ty) >= 0) w = "Something is already there.";
  else if (abs(tx - DOOR_TX) <= 1 && ty >= DOOR_TY - 1 && ty <= DOOR_TY) w = "Keep the door clear.";
  else if (d.kind == DK_TOWER) {
    if (!m.free(tx, ty)) w = "No room there.";
    else if (routeMask[ty * m.w + tx] == 1) w = "Towers go beside the path.";
    else if (routeMask[ty * m.w + tx] == 0) w = "Too far from the path to help.";
  } else {
    if (routeMask[ty * m.w + tx] != 1) w = "Traps and palisades go on the path.";
  }
  if (!w && s.nDefs >= MAX_DEFS) w = "No room for more defences.";
  if (why) *why = w;
  return w == nullptr;
}

void Game::placeDefence(int tx, int ty) {
  int type = placing - 1;
  if (type < 0 || type >= DF_COUNT) { placing = 0; return; }
  const DefenceDef &dd = DEFENCES[type];
  const char *why = nullptr;
  if (!canPlace(type, tx, ty, &why)) { toast(why); plat::sound(SND_FAIL); return; }
  bool free = have(dd.item) > 0;
  if (!free && essence < dd.cost) { toast("Not enough essence."); plat::sound(SND_FAIL); placing = 0; return; }
  if (free) takeItem(dd.item, 1); else essence -= dd.cost;
  DefState &d = s.defs[s.nDefs];
  d.type = (uint8_t)type; d.tx = (uint8_t)tx; d.ty = (uint8_t)ty; d.level = 1; d.hp = (int16_t)dd.hp;
  defRt[s.nDefs] = DefRt();
  s.nDefs++;
  if (type == DF_BARRICADE) rebuildFlow();
  plat::sound(SND_PLANT);
  addFx(FX_RING, tx * TILE + 8, ty * TILE + 12, ui::GOOD, nullptr, 0.4f);
  // keep placing the same kind while it can be afforded
  if (!have(dd.item) && essence < dd.cost) placing = 0;
}

bool Game::upgradeDefence(int d, bool withGold) {
  if (d < 0 || d >= s.nDefs) return false;
  DefState &df = s.defs[d];
  int c = upgradeCost(d);
  if (!c) return false;
  if (withGold) { if ((int)s.gold < c * 2) return false; addGold(-c * 2); }
  else { if (essence < c) return false; essence -= c; }
  df.level++;
  if (DEFENCES[df.type].kind == DK_BLOCK) df.hp = (int16_t)(DEFENCES[df.type].hp * df.level);
  plat::sound(SND_LEVEL);
  addFx(FX_RING, defX(df), defY(df) - 8, ui::GOLD, nullptr, 0.5f);
  return true;
}

void Game::removeDefence(int d) {
  if (d < 0 || d >= s.nDefs) return;
  DefState df = s.defs[d];
  const DefenceDef &dd = DEFENCES[df.type];
  if (night) {
    int spent = dd.cost;
    if (df.level >= 2) spent += (int)(dd.cost * 1.2f);
    if (df.level >= 3) spent += (int)(dd.cost * 2.4f);
    essence += spent / 2;
  } else addItem(dd.item, 1);
  for (int i = d; i + 1 < s.nDefs; i++) { s.defs[i] = s.defs[i + 1]; defRt[i] = defRt[i + 1]; }
  s.nDefs--;
  rebuildFlow();
  plat::sound(SND_PICK);
}

// ------------------------------------------------------------------ dusk
void Game::planWaves() {
  int n = s.nights;
  waves = clampi(3 + n / 2, 3, 7);
  int maxT = enemyTier();
  int lanes = lanesOpen(n);
  for (int w = 0; w < waves; w++) {
    WavePlan &p = plan[w];
    memset(&p, 0, sizeof(p));
    int total = clampi(5 + w * 2 + n, 5, n > 20 ? clampi(22 + (n - 20) / 2, 22, 34) : 22);   // bigger waves after night 20
    for (int k = 0; k < 2; k++) {
      int pick = -1;
      for (int tries = 0; tries < 80 && pick < 0; tries++) {
        int e = rng.range(0, ENEMY_COUNT - 1);
        const EnemyDef &d = ENEMIES[e];
        if (d.boss || d.tier > maxT || (d.tier < maxT - 2 && tries < 60)) continue;
        if (k == 1 && e == p.type[0] && tries < 70) continue;
        pick = e;
      }
      if (pick < 0) pick = 0;
      p.type[k] = (uint8_t)pick;
      p.lane[k] = (uint8_t)((w + k) % lanes);
    }
    p.n[0] = (uint8_t)(total * 3 / 5);
    p.n[1] = (uint8_t)(total - p.n[0]);
    p.boss = false;
  }
  bossPending = -1;
  if ((n + 1) % 5 == 0) {
    // the six in order, then round again (each time harder: creatures grow with the nights held)
    int nb = 0; for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) nb++;
    int b = ((n + 1) / 5 - 1) % (nb ? nb : 1), k = 0;
    for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) { if (k == b) { bossPending = i; break; } k++; }
    if (bossPending >= 0) plan[waves - 1].boss = true;
  }
}

void Game::startNight() {
  night = true;
  wild = false; awayKind = AW_NONE;
  nightPhase = 0;
  wave = 0;
  spawnLeft = 0;
  for (auto &e : en) e.alive = false;
  for (auto &p : pr) p.alive = false;
  for (auto &p : pk) p.alive = false;
  for (auto &v : vis) v.active = false;
  for (int i = 0; i < MAX_DEFS; i++) defRt[i] = DefRt();
  memset(nightLoot, 0, sizeof(nightLoot));
  nightKills = nightGold = nightStolen = 0;
  breached = false;
  keepMax = 150 + (s.research[RS_WALLS] ? 100 : 0) + (s.research[RS_CURTAIN] ? 150 : 0) + s.research[RS_R_WALLS] * 25 + s.level * 12;
  keepHp = keepMax;
  wizMax = 40 + s.level * 6 + (s.research[RS_NIGHTHEART] ? 50 : 0);
  wizHp = wizMax;
  manaMax = 50 + (s.research[RS_MANA] ? 40 : 0) + (s.research[RS_STARGLASS] ? 60 : 0) + s.level * 3 + (s.research[RS_NIGHTHEART] ? 40 : 0);
  mana = manaMax;
  essence = 30 + s.level * 6 + clampi(s.nights, 0, 10) * 4;
  for (int i = 0; i < SP_COUNT; i++) spellCd[i] = 0;
  spellArmed = -1; targetEnemy = -1; familiarT = 0; downT = 0; unseenT = 0; placing = 0; selDef = -1;
  nightSpeed = 1; barMode = 1;
  panel = P_NONE; pendingObj = -1; pendingVisitor = -1; actT = 0;
  enterMap(MAP_GROUNDS, KEEP_DOOR.x, KEEP_DOOR.y + 24);
  rebuildFlow();
  planWaves();
  buildT = 45;
  char b[48];
  if (s.away.opening) {
    // the Opening Night: seven waves, all six great creatures, no rest between
    int ow = waves > 0 ? waves : 1;
    for (int w = ow; w < 7; w++) plan[w] = plan[w % ow];
    waves = 7;
    for (int w = 0; w < waves; w++) { plan[w].n[0] = (uint8_t)(16 + w * 2); plan[w].n[1] = (uint8_t)(10 + w); plan[w].boss = w >= 1; }
    bossPending = -1;
    snprintf(b, sizeof(b), "The Opening Night");
  } else if (bossPending >= 0) snprintf(b, sizeof(b), "Night %d - something big stirs", s.nights + 1);
  else snprintf(b, sizeof(b), "Night %d falls", s.nights + 1);
  say(b);
  toast("Traps on the red path, towers beside it.");
  plat::sound(SND_NIGHT);
}

void Game::startWave() {
  if (wave >= waves) return;
  WavePlan &p = plan[wave];
  wave++;
  spawnLeft = p.n[0] + p.n[1];
  p.left[0] = p.n[0]; p.left[1] = p.n[1];
  spawnT = 0.3f;
  nightPhase = 1;
  placing = 0;
  barMode = 0;
  char b[32]; snprintf(b, sizeof(b), "Wave %d of %d", wave, waves);
  say(b);
  plat::sound(SND_BELL);
  if (s.away.opening && p.boss) {
    int k = 0; for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) { if (k == wave - 2) bossPending = i; k++; }
  }
  if (p.boss && bossPending >= 0) {
    spawnEnemy(bossPending, NIGHT_SPAWN[0].x, NIGHT_SPAWN[0].y);
    char b2[48]; snprintf(b2, sizeof(b2), "%s comes!", ENEMIES[bossPending].name);
    say(b2);
    plat::sound(SND_BOOM);
    bossPending = -1;
  }
}

int Game::spawnEnemy(int def, float x, float y, bool small) {
  for (int k = 0; k < 64; k++) {
    Enemy &e = en[k];
    if (e.alive) continue;
    e = Enemy();
    e.alive = true; e.def = (uint8_t)def; e.x = x; e.y = y; e.small = small;
    float scale = 1.0f + s.nights * 0.07f + (s.nights > 20 ? (s.nights - 20) * 0.10f : 0) + wave * 0.03f;   // steeper after night 20
    e.maxHp = e.hp = ENEMIES[def].hp * scale * (small ? 0.35f : 1.0f);
    e.abilT = 3 + rng.f01() * 3;
    s.seen[def >> 3] |= 1 << (def & 7);
    e.homeX = e.goX = x; e.homeY = e.goY = y; e.aggro = wild; e.slot = -1;   // by day they keep near home
    return k;
  }
  return -1;
}

void Game::hurtEnemy(int i, float dmg, bool trap) {
  Enemy &e = en[i];
  if (!e.alive) return;
  const EnemyDef &d = ENEMIES[e.def];
  if (d.ability == EA_ARMOR && trap) dmg *= 0.5f;
  if (trap && s.research[RS_BOGFORGE]) dmg *= 1.33f;
  e.hp -= dmg;
  e.flash = 0.12f;
  if (dmg >= 1.5f) {
    char b[8]; snprintf(b, sizeof(b), "%d", (int)(dmg + 0.5f));
    addFx(FX_TEXT, e.x + rng.range(-4, 4), e.y - SPRITES[d.sprite].h - 2, 0xFFFF, b, 0.5f);
  }
  if (e.hp > 0) return;
  e.alive = false;
  nightKills++; s.kills++;
  plat::sound(SND_HIT);
  addFx(FX_BURST, e.x, e.y - 8, d.boss ? 0xFD20 : 0xC618, nullptr, d.boss ? 1.2f : 0.45f);
  if (targetEnemy == i) targetEnemy = -1;
  if (wild) {   // by day: no essence; the fen's and the mid-realm's own loot
    if (d.ability == EA_SPLIT && !e.small) {
      for (int k = 0; k < 2; k++) { int c = spawnEnemy(e.def, e.x - 6 + k * 12, e.y, true); if (c >= 0) { en[c].aggro = true; en[c].homeX = e.homeX; en[c].homeY = e.homeY; } }
    }
    wildKill(i);
    return;
  }
  int ess = e.small ? 1 : 1 + d.tier + (d.boss ? 30 : 0);
  essence += ess;
  char eb[8]; snprintf(eb, sizeof(eb), "+%d", ess);
  addFx(FX_TEXT, e.x, e.y - 4, 0xC41F, eb, 0.8f);
  if (d.ability == EA_SPLIT && !e.small) { spawnEnemy(e.def, e.x - 6, e.y, true); spawnEnemy(e.def, e.x + 6, e.y, true); }
  // loot
  int gold = (e.small ? 0 : rng.range(1, 2 + d.tier * 2)) + (d.boss ? 60 + d.tier * 40 : 0) + e.carryGold;
  if (gold) for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x; p.y = e.y; p.gold = (int16_t)gold; p.t = 0; break; }
  float dropK = s.research[RS_OSSUARY] ? 2.0f : 1.0f;
  if (d.drop && rng.chance(fminf(1.0f, (e.small ? d.dropChance * 0.3f : d.dropChance) * dropK))) {
    for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x + 8; p.y = e.y - 2; p.item = d.drop; p.n = 1; p.t = 0; break; }
  }
  if (d.boss) {
    { int k = 0; for (int q = 0; q < ENEMY_COUNT && q != e.def; q++) if (ENEMIES[q].boss) k++; s.away.bossesBeaten |= (uint8_t)(1 << (k & 7)); }
    s.inv[d.drop] += 1; nightLoot[d.drop]++; learn(d.drop);
    char b2[48]; snprintf(b2, sizeof(b2), "%s is defeated!", d.name);
    say(b2);
    plat::sound(SND_LEVEL);
    addRenown(40 + d.tier * 20);
  } else if (!e.small) addRenown(1);
}

void Game::castSpell(int sp, float wx, float wy) {
  if (spellCd[sp] > 0 || mana < spellCost(sp)) { plat::sound(SND_FAIL); return; }
  mana -= spellCost(sp);
  spellCd[sp] = SPELLS[sp].cooldown;
  plat::sound(SND_SPELL);
  float pw = 1.0f + s.level * 0.08f;
  switch (sp) {
    case SP_FIREBALL: {
      // the ball flies to the spot and bursts there
      for (auto &p : pr) {
        if (p.alive) continue;
        float dx = wx - wiz.x, dy = wy - (wiz.y - 18), d = sqrtf(dx * dx + dy * dy) + 0.01f;
        p.alive = true; p.x = wiz.x; p.y = wiz.y - 18; p.vx = dx / d * 220; p.vy = dy / d * 220;
        p.dmg = 30 * pw; p.life = d / 220; p.kind = 2; p.hostile = false; p.target = -1;
        break;
      }
      break;
    }
    case SP_FROST:
      addFx(FX_RING, wiz.x, wiz.y - 8, 0x9F7F, nullptr, 0.6f);
      for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, wiz.x, wiz.y) < 70 * 70) {
        en[i].frozenT = 3.0f; hurtEnemy(i, 10 * pw, false);
      }
      break;
    case SP_LIGHTNING: {
      int t = nearestEnemy(wx, wy, 50);
      if (t < 0) t = nearestEnemy(wiz.x, wiz.y, 160);
      float px = wiz.x, py = wiz.y - 20;
      for (int hop = 0; hop < 5 && t >= 0; hop++) {
        Enemy &e = en[t];
        addFx(FX_BOLT_LINE, px, py, 0xBFFF, nullptr, 0.3f, e.x, e.y - 10);
        px = e.x; py = e.y - 10;
        hurtEnemy(t, 26 * pw, false);
        t = nearestEnemy(px, py, 70, t);
      }
      break;
    }
    case SP_FAMILIAR:
      familiarT = 18; famX = wiz.x + 14; famY = wiz.y; famAtk = 0;
      addFx(FX_BURST, famX, famY - 8, 0x780F, nullptr, 0.5f);
      break;
  }
}

// ------------------------------------------------------------------ the spire
// The tower's own lightning: from the roof to whatever's nearest the door, leaping on from there.
static const float SPIRE_X = 322, SPIRE_Y = 50;
void Game::updateSpire(float dt) {
  int rank = clampi(s.research[RS_SPIRE], 0, 5);
  if (!rank) return;
  const SpireRank &R = SPIRE[rank];
  spireT -= dt;
  if (spireT > 0) return;
  for (int bolt = 0; bolt < R.bolts; bolt++) {
    // the one nearest the door (the second bolt takes the next nearest)
    int t = -1; float bd = 1e18f;
    for (int i = 0; i < 64; i++) {
      if (!en[i].alive || i == spireLast) continue;
      float d = dist2(en[i].x, en[i].y, KEEP_DOOR.x, KEEP_DOOR.y);
      if (d < bd && d < 260.0f * 260.0f) { bd = d; t = i; }
    }
    if (t < 0) { spireT = 0.5f; return; }
    spireLast = t;
    float px = SPIRE_X + (bolt ? 14 : 0), py = SPIRE_Y;
    int dmg = 24 + s.level * 2;
    for (int hop = 0; hop < R.hops && t >= 0; hop++) {
      Enemy &e = en[t];
      addFx(FX_BOLT_LINE, px, py, 0xBFFF, nullptr, 0.35f, e.x, e.y - 10);
      px = e.x; py = e.y - 10;
      if (R.stun) e.frozenT = fmaxf(e.frozenT, ENEMIES[e.def].boss ? 0.4f : 1.0f);
      hurtEnemy(t, (float)dmg, false);
      t = nearestEnemy(px, py, 70, t);
    }
  }
  spireLast = -1;
  spireFlash = 0.25f;
  plat::sound(SND_SPELL);
  spireT = R.rate;
}

// ------------------------------------------------------------------ the night's frame
void Game::updateNight(float dt) {
  Map &m = maps[MAP_GROUNDS];
  if (nightPhase == 1) updateSpire(dt);
  if (spireFlash > 0) spireFlash -= dt;
  // the wizard
  if (downT > 0) {
    downT -= dt;
    if (downT <= 0) { wizHp = wizMax * 0.6f; wiz.x = KEEP_DOOR.x; wiz.y = KEEP_DOOR.y + 20; wiz.moving = false; toast("Back on your feet."); }
  } else {
    wiz.step(dt);
    int wtx = (int)wiz.x / TILE, wty = (int)wiz.y / TILE;
    if (!wiz.moving && !m.free(wtx, wty) && nearestFree(m, wtx, wty)) { wiz.x = wtx * TILE + TILE / 2; wiz.y = wty * TILE + TILE / 2; }
  }
  float tx = clampf(wiz.x - SCR_W / 2, 0, (float)m.w * TILE - SCR_W);
  float ty = clampf(wiz.y - SCR_H / 2 - 8, -18, (float)m.h * TILE - SCR_H + 24);
  float k = clampf(dt * 5, 0, 1);
  camX += (tx - camX) * k; camY += (ty - camY) * k;
  mana = clampf(mana + dt * manaRegen(), 0, manaMax);
  if (unseenT > 0) unseenT -= dt;
  if (downT <= 0 && nearestEnemy(wiz.x, wiz.y, 40) < 0) wizHp = fminf(wizMax, wizHp + dt * 3);
  for (int i = 0; i < SP_COUNT; i++) if (spellCd[i] > 0) spellCd[i] -= dt;
  for (auto &f : fx) if (f.alive) { f.t += dt; if (f.t >= f.life) f.alive = false; }

  if (nightPhase == 2) return;
  if (nightPhase == 0) {
    buildT -= dt;
    if (buildT <= 0) startWave();
    // the wizard can still pick up what's lying about between waves
  }

  // ---- spawning ----
  if (nightPhase == 1) {
    if (spawnLeft > 0) {
      spawnT -= dt;
      if (spawnT <= 0) {
        WavePlan &p = plan[wave - 1];
        int kind = (p.left[0] && (!p.left[1] || (spawnLeft & 1))) ? 0 : 1;
        p.left[kind]--;
        int lane = p.lane[kind];
        spawnEnemy(p.type[kind], NIGHT_SPAWN[lane].x + rng.range(-6, 6), NIGHT_SPAWN[lane].y + rng.range(-5, 5));
        spawnLeft--;
        spawnT = clampf(1.3f - s.nights * 0.05f, 0.55f, 1.3f) + rng.f01() * 0.4f;
      }
    } else {
      bool any = false;
      for (auto &e : en) if (e.alive) { any = true; break; }
      if (!any) {
        int bonus = 8 + wave * 2;
        essence += bonus;
        if (wave >= waves) { nightPhase = 2; endNight(); return; }
        char b[40]; snprintf(b, sizeof(b), "Wave cleared! +%d essence", bonus);
        toast(b);
        plat::sound(SND_COIN);
        nightPhase = 0; buildT = s.away.opening ? 4 : 20; barMode = 1;
      }
    }
  }

  // ---- creatures ----
  float doorX = KEEP_DOOR.x, doorY = KEEP_DOOR.y + 10;
  bool lanterns = s.research[RS_LANTERNS];
  int engagedN = 0;
  for (int i = 0; i < 64; i++) if (en[i].alive && en[i].engaged) engagedN++;
  for (int i = 0; i < 64; i++) {
    Enemy &e = en[i];
    if (!e.alive) continue;
    const EnemyDef &d = ENEMIES[e.def];
    if (e.flash > 0) e.flash -= dt;
    if (e.poisonT > 0) { e.poisonT -= dt; hurtEnemy(i, e.poisonDps * dt, true); if (!e.alive) continue; }
    if (e.frozenT > 0) { e.frozenT -= dt; continue; }
    if (d.ability == EA_REGEN) e.hp = fminf(e.maxHp, e.hp + dt * (d.boss ? 6 : 2));
    float spd = d.speed * (e.small ? 1.2f : 1.0f);
    if (e.slowT > 0) { e.slowT -= dt; spd *= e.slowK; }
    if (lanterns && dist2(e.x, e.y, doorX, doorY) < 110 * 110) spd *= 0.8f;
    e.atkT -= dt;
    e.abilT -= dt;
    e.rangedT -= dt;
    // abilities on a timer
    if (e.abilT <= 0) {
      e.abilT = 4 + rng.f01() * 2;
      if (d.ability == EA_HEAL) {
        for (auto &o : en) if (o.alive && dist2(o.x, o.y, e.x, e.y) < 60 * 60) o.hp = fminf(o.maxHp, o.hp + 10);
        addFx(FX_RING, e.x, e.y - 8, 0x87F0, nullptr, 0.5f);
      } else if (d.ability == EA_SUMMON) {
        int bat = summonFor(e.def);
        if (bat >= 0) { spawnEnemy(bat, e.x - 10, e.y, true); spawnEnemy(bat, e.x + 10, e.y, true); }
      } else if (d.ability == EA_REGEN && d.boss) {
        spawnEnemy(10, e.x + rng.range(-20, 20), e.y + 10, true);   // the colossus sheds brambles
      } else if (d.ability == EA_BEAM) {
        // the watcher's gaze: it blinds the nearest defence and scorches the wizard
        int best = -1; float bd = 120 * 120;
        for (int q = 0; q < s.nDefs; q++) { float dd2 = dist2(defX(s.defs[q]), defY(s.defs[q]), e.x, e.y); if (dd2 < bd) { bd = dd2; best = q; } }
        if (best >= 0) { defRt[best].frozenT = 5; addFx(FX_BOLT_LINE, e.x, e.y - 30, 0xF800, nullptr, 0.5f, defX(s.defs[best]), defY(s.defs[best]) - 10); }
        if (dist2(e.x, e.y, wiz.x, wiz.y) < 160 * 160) { addFx(FX_BOLT_LINE, e.x, e.y - 30, 0xF800, nullptr, 0.5f, wiz.x, wiz.y - 10); woundWizard(10); }
      } else if (d.ability == EA_FREEZE) {
        for (int q = 0; q < s.nDefs; q++) if (dist2(defX(s.defs[q]), defY(s.defs[q]), e.x, e.y) < 60 * 60) defRt[q].frozenT = 4;
        addFx(FX_RING, e.x, e.y - 8, 0xBFFF, nullptr, 0.6f);
      }
    }
    // ranged creatures pelt the wizard as they pass
    if (d.ability == EA_RANGED && !hiddenFromFoes() && e.rangedT <= 0 && dist2(e.x, e.y, wiz.x, wiz.y) < 80 * 80) {
      shoot(e.x, e.y - 12, wiz.x, wiz.y - 10, 110, d.dmg, 1, true);
      e.rangedT = 1.5f;
    }
    // the wizard blocks up to three at a time; they stop to fight him
    float dw2 = dist2(e.x, e.y, wiz.x, wiz.y);
    bool melee = d.ability != EA_RANGED && d.ability != EA_THIEF && d.ability != EA_FLY && !e.fleeing;
    if (e.engaged && (hiddenFromFoes() || dw2 > 22 * 22)) e.engaged = false;
    if (!e.engaged && melee && !hiddenFromFoes() && dw2 < 14 * 14 && engagedN < 3) { e.engaged = true; engagedN++; }
    if (e.engaged) {
      if (e.atkT <= 0) {
        e.atkT = 1.1f;
        if (d.ability == EA_EXPLODE) { woundWizard(d.dmg); addFx(FX_BURST, e.x, e.y, 0xFD20, nullptr, 0.6f); plat::sound(SND_BOOM); e.hp = 0.5f; hurtEnemy(i, 1, false); }
        else woundWizard(d.dmg * 0.6f);
      }
      continue;
    }
    // reaching the door: they get in (and the keep pays for it)
    if (dist2(e.x, e.y, doorX, doorY) < 14 * 14 && !e.fleeing) {
      if (d.ability == EA_THIEF) {
        int st = clampi((int)s.gold / 10, 0, 25);
        addGold(-st); e.carryGold += st; nightStolen += st; e.fleeing = true;
        char b[40]; snprintf(b, sizeof(b), "A thief took %d gold! Catch it!", st);
        toast(b); plat::sound(SND_FAIL);
      } else {
        float leak = d.boss ? 50 : (d.dmg * 2 + d.tier * 3 + 2) * (e.small ? 0.4f : 1.0f);
        keepHp -= leak;
        addFx(FX_BURST, doorX, doorY - 12, 0xF800, nullptr, 0.5f);
        char b[8]; snprintf(b, sizeof(b), "-%d", (int)leak);
        addFx(FX_TEXT, doorX, doorY - 30, ui::BAD, b, 0.9f);
        plat::sound(SND_HIT);
        e.alive = false;
        continue;
      }
    }
    // moving
    float mx = 0, my = 0;
    e.smashing = false;
    if (e.fleeing) {
      // off down the road with the gold
      float ex = e.x < 320 ? NIGHT_SPAWN[1].x : NIGHT_SPAWN[2].x;
      if (fabsf(e.y - 352) > 6 && fabsf(e.x - 320) < 20) { mx = 0; my = 352 - e.y; }
      else { mx = ex - e.x; my = 352 - e.y; }
      if (mx * mx + my * my < 100) { e.alive = false; continue; }   // got away with it
    } else if (d.ability == EA_FLY) {
      mx = doorX - e.x; my = doorY - e.y;
    } else {
      int tx2 = clampi((int)e.x / TILE, 0, m.w - 1), ty2 = clampi((int)(e.y - 2) / TILE, 0, m.h - 1);
      const uint16_t *f = d.ability == EA_GHOST ? flowGhost : flow;
      int here = ty2 * m.w + tx2, best = here;
      uint16_t bv = f[here];
      static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
      for (int q = 0; q < 4; q++) {
        int nx = tx2 + DX[q], ny = ty2 + DY[q];
        if (!m.inside(nx, ny)) continue;
        if (f[ny * m.w + nx] < bv) { bv = f[ny * m.w + nx]; best = ny * m.w + nx; }
      }
      if (bv == 0xFFFF) { mx = doorX - e.x; my = doorY - e.y; }   // somewhere odd: straight for the door
      else {
        float gx = (best % m.w) * TILE + 8, gy = (best / m.w) * TILE + 12;
        // a barricade in the way: smash it
        if (d.ability != EA_GHOST && barricadeCost[best]) {
          for (int q = 0; q < s.nDefs; q++) {
            DefState &df = s.defs[q];
            if (df.type == DF_BARRICADE && df.hp > 0 && df.ty * m.w + df.tx == best && dist2(e.x, e.y, gx, gy) < 20 * 20) {
              e.smashing = true;
              if (e.atkT <= 0) {
                e.atkT = 1.0f; df.hp -= d.dmg; defRt[q].flash = 0.15f; plat::sound(SND_HIT);
                if (d.ability == EA_EXPLODE) { df.hp -= 40; e.hp = 0.5f; hurtEnemy(i, 1, false); }
                if (df.hp <= 0) { df.hp = 0; rebuildFlow(); addFx(FX_BURST, gx, gy, 0x8410); toast("A palisade gave way!"); }
              }
            }
          }
        }
        if (!e.smashing) { mx = gx - e.x; my = gy - e.y; }
        if (bv <= 1) { mx = doorX - e.x; my = doorY - e.y; }
      }
      // wedged? (not getting closer for a while): nudge them on
      if (!e.smashing) {
        if (f[here] < e.lastFlow) { e.lastFlow = f[here]; e.stuckT = 0; }
        else if ((e.stuckT += dt) > 4.0f) {
          e.stuckT = 0;
          if (best != here) { e.x = (best % m.w) * TILE + 8; e.y = (best / m.w) * TILE + 12; }
          else { int fx2 = tx2, fy2 = ty2; if (nearestFree(m, fx2, fy2)) { e.x = fx2 * TILE + 8; e.y = fy2 * TILE + 12; } }
        }
      }
    }
    float ml = sqrtf(mx * mx + my * my);
    if (ml > 0.5f) {
      e.x += mx / ml * spd * dt; e.y += my / ml * spd * dt;
      if (fabsf(mx) > 1) e.flip = mx < 0;
    }
    // burning feet and sabotage put traps out of action for a while
    if (d.ability == EA_BURN || d.ability == EA_SABOTEUR) {
      for (int q = 0; q < s.nDefs; q++) {
        DefState &df = s.defs[q];
        if (DEFENCES[df.type].kind == DK_TRAP && defRt[q].frozenT <= 0 && dist2(defX(df), defY(df), e.x, e.y) < 12 * 12) {
          defRt[q].frozenT = 6;
          addFx(FX_TEXT, defX(df), defY(df) - 16, ui::BAD, d.ability == EA_BURN ? "burnt" : "jammed");
        }
      }
    }
  }

  // ---- defences ----
  for (int q = 0; q < s.nDefs; q++) {
    DefState &df = s.defs[q];
    DefRt &rt = defRt[q];
    const DefenceDef &dd = DEFENCES[df.type];
    if (rt.flash > 0) rt.flash -= dt;
    if (rt.fireT > 0) rt.fireT -= dt;
    if (rt.frozenT > 0) { rt.frozenT -= dt; continue; }
    rt.cool -= dt;
    if (nightPhase != 1) continue;
    float x = defX(df), y = defY(df), mul = lvlMul(df), range = defRange(df);
    float rate = dd.rate * lvlRate(df);
    switch (df.type) {
      case DF_SNARE:
        if (rt.cool > 0) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].ability != EA_FLY && ENEMIES[en[i].def].ability != EA_GHOST &&
                                         dist2(en[i].x, en[i].y, x, y) < 20 * 20) {
          en[i].slowT = 1.0f + 0.3f * df.level; en[i].slowK = 0.12f; hurtEnemy(i, dd.dmg * mul, true); rt.cool = rate; rt.fireT = 0.3f; break;
        }
        break;
      case DF_FIRERUNE:
        if (rt.cool > 0) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].ability != EA_FLY && dist2(en[i].x, en[i].y, x, y) < 20 * 20) {
          addFx(FX_BURST, x, y - 6, 0xFC00, nullptr, 0.5f);
          plat::sound(SND_BOOM);
          for (int j = 0; j < 64; j++) if (en[j].alive && dist2(en[j].x, en[j].y, x, y) < range * range) hurtEnemy(j, dd.dmg * mul, true);
          rt.cool = rate; rt.fireT = 0.4f; break;
        }
        break;
      case DF_WARD: {
        if (rt.cool > 0) break;
        // aim at whoever is closest to the door (the classic "first" target)
        int t = -1; uint16_t tf = 0xFFFF;
        for (int i = 0; i < 64; i++) {
          if (!en[i].alive || dist2(en[i].x, en[i].y - 8, x, y - 16) > range * range) continue;
          int ex = clampi((int)en[i].x / TILE, 0, m.w - 1), ey = clampi((int)en[i].y / TILE, 0, m.h - 1);
          uint16_t fv = flow[ey * m.w + ex];
          if (t < 0 || fv < tf) { t = i; tf = fv; }
        }
        if (t >= 0) { shoot(x, y - 24, en[t].x, en[t].y - 10, 190, dd.dmg * mul, 0, false, t); rt.cool = rate; rt.fireT = 0.15f; rt.target = (int16_t)t; }
        break;
      }
      case DF_FROST:
        if (rt.cool > 0) break;
        rt.cool = rate;
        for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, x, y) < range * range) {
          en[i].slowT = 0.7f; en[i].slowK = df.level >= 3 ? 0.35f : 0.5f; hurtEnemy(i, dd.dmg * mul * rate, true);
        }
        break;
      case DF_SPOREMINE: {
        if (rt.cool > 0) break;
        int t = nearestEnemy(x, y - 8, range);
        if (t < 0) break;
        addFx(FX_CLOUD, en[t].x, en[t].y - 8, 0xA81F, nullptr, 1.2f);
        for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, en[t].x, en[t].y) < 30 * 30) { en[i].poisonT = 4; en[i].poisonDps = dd.dmg * mul; }
        rt.cool = rate; rt.fireT = 0.4f;
        break;
      }
      case DF_LYCH: {
        // flares when anything is near: everything in reach stands still for a moment
        if (rt.cool > 0) break;
        if (nearestEnemy(x, y - 8, range) < 0) break;
        addFx(FX_RING, x, y - 14, 0x9FF3, nullptr, 0.7f, range);
        for (int i = 0; i < 64; i++) if (en[i].alive && !ENEMIES[en[i].def].boss && dist2(en[i].x, en[i].y, x, y) < range * range) {
          en[i].frozenT = fmaxf(en[i].frozenT, 0.9f + 0.25f * df.level); hurtEnemy(i, dd.dmg * mul, true);
        }
        rt.cool = rate; rt.fireT = 0.5f;
        break;
      }
      case DF_SENTINEL: {
        // the toughest thing in reach gets a heavy shot
        if (rt.cool > 0) break;
        int t = -1; float hp = -1;
        for (int i = 0; i < 64; i++)
          if (en[i].alive && dist2(en[i].x, en[i].y - 8, x, y - 16) < range * range && en[i].hp > hp) { t = i; hp = en[i].hp; }
        if (t >= 0) { shoot(x, y - 26, en[t].x, en[t].y - 10, 260, dd.dmg * mul, 0, false, t); rt.cool = rate; rt.fireT = 0.2f; rt.target = (int16_t)t; plat::sound(SND_ZAP); }
        break;
      }
      default: break;
    }
  }

  // ---- the keep's door lamp spits a spark at anything close ----
  {
    static float keepT = 0;
    keepT -= dt;
    if (keepT <= 0) {
      bool bell = s.research[RS_SANCTUS];
      int t = nearestEnemy(doorX, doorY - 20, bell ? 100 : 60);
      if (t >= 0) { shoot(doorX, doorY - 30, en[t].x, en[t].y - 10, 170, (4 + s.level * 0.5f) * (bell ? 2.5f : 1.0f), 0, false, t); keepT = bell ? 0.9f : 1.4f; }
      else keepT = 0.3f;
    }
  }
  fightStep(dt);

  if (keepHp <= 0 && !breached) {
    breached = true;
    keepHp = 0;
    int lost = (int)s.gold / 4;
    addGold(-lost);
    nightStolen += lost;
    say("The keep is breached!");
    plat::sound(SND_BOOM);
    for (auto &e : en) e.alive = false;
    spawnLeft = 0; wave = waves; bossPending = -1;
    nightPhase = 2;
    endNight();
  }
}

// The wizard's own fighting, at night and by day: bolts at the nearest creature (or the one you
// tapped), loot drifting to him, the familiar, and everything in flight.
void Game::fightStep(float dt) {
  Map &m = maps[cur];
  // ---- the wizard fights ----
  if (downT <= 0) {
    boltT -= dt;
    if (boltT <= 0) {
      int t = (targetEnemy >= 0 && en[targetEnemy].alive && dist2(en[targetEnemy].x, en[targetEnemy].y, wiz.x, wiz.y) < 130 * 130) ? targetEnemy : nearestEnemy(wiz.x, wiz.y, 110);
      if (t >= 0) {
        shoot(wiz.x + (wiz.flip ? -6 : 6), wiz.y - 22, en[t].x, en[t].y - 10, 200, 5 + s.level * 0.8f + (s.research[RS_BOLT] ? 5 : 0) + s.research[RS_R_WAND] * 2, 0, false, t);
        boltT = 0.7f;
        if (!wiz.moving) wiz.flip = en[t].x < wiz.x;
        plat::sound(SND_ZAP);
      } else boltT = 0.2f;
    }
    // loot comes to you
    for (auto &p : pk) {
      if (!p.alive) continue;
      p.t += dt;
      float d2 = dist2(p.x, p.y, wiz.x, wiz.y);
      if (d2 < 48 * 48 && p.t > 0.4f) { float d = sqrtf(d2) + 0.1f; p.x += (wiz.x - p.x) / d * 150 * dt; p.y += (wiz.y - p.y) / d * 150 * dt; }
      if (d2 < 10 * 10) {
        p.alive = false;
        if (p.gold) { addGold(p.gold); nightGold += p.gold; plat::sound(SND_COIN); }
        if (p.item) { s.inv[p.item] += p.n; nightLoot[p.item] += p.n; learn(p.item); plat::sound(SND_PICK); if (!night) { char b[40]; snprintf(b, sizeof(b), "+%d %s", p.n, ITEMS[p.item].name); toast(b, ITEMS[p.item].sprite); } }
      }
    }
  }
  if (familiarT > 0) {
    familiarT -= dt;
    famAtk -= dt;
    int t = nearestEnemy(famX, famY, 200);
    float gx = t >= 0 ? en[t].x : wiz.x + 16, gy = t >= 0 ? en[t].y : wiz.y;
    float dx = gx - famX, dy = gy - famY, dl = sqrtf(dx * dx + dy * dy);
    if (dl > 10) { famX += dx / dl * 90 * dt; famY += dy / dl * 90 * dt; }
    else if (t >= 0 && famAtk <= 0) { hurtEnemy(t, 9 + s.level, false); famAtk = 0.5f; }
  }

  // ---- shots ----
  for (auto &p : pr) {
    if (!p.alive) continue;
    // friendly bolts home in a little on their target
    if (!p.hostile && p.kind == 0 && p.target >= 0 && en[p.target].alive) {
      float dx = en[p.target].x - p.x, dy = en[p.target].y - 10 - p.y, d = sqrtf(dx * dx + dy * dy) + 0.01f;
      float sp = sqrtf(p.vx * p.vx + p.vy * p.vy);
      p.vx = p.vx * 0.8f + dx / d * sp * 0.2f; p.vy = p.vy * 0.8f + dy / d * sp * 0.2f;
    }
    p.x += p.vx * dt; p.y += p.vy * dt; p.life -= dt;
    if (p.hostile) {
      if (downT <= 0 && dist2(p.x, p.y, wiz.x, wiz.y - 10) < 10 * 10) { woundWizard(p.dmg); p.alive = false; continue; }
    } else if (p.kind == 2) {
      if (p.life <= 0) {
        addFx(FX_BURST, p.x, p.y, 0xFC00, nullptr, 0.6f);
        plat::sound(SND_BOOM);
        for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y - 8, p.x, p.y) < 38 * 38) hurtEnemy(i, p.dmg, false);
        p.alive = false; continue;
      }
    } else {
      for (int i = 0; i < 64; i++) {
        if (!en[i].alive) continue;
        if (dist2(p.x, p.y, en[i].x, en[i].y - 10) < 11 * 11) { hurtEnemy(i, p.dmg, false); p.alive = false; break; }
      }
    }
    if (p.life <= 0 || p.x < -40 || p.y < -40 || p.x > m.w * TILE + 40 || p.y > m.h * TILE + 40) p.alive = false;
  }

}

void Game::endNight() {
  for (auto &p : pk) if (p.alive) {
    p.alive = false;
    if (p.gold) { addGold(p.gold); nightGold += p.gold; }
    if (p.item) { s.inv[p.item] += p.n; nightLoot[p.item] += p.n; learn(p.item); }
  }
  // barricades are mended by morning
  for (int q = 0; q < s.nDefs; q++) if (s.defs[q].type == DF_BARRICADE) s.defs[q].hp = (int16_t)(DEFENCES[DF_BARRICADE].hp * s.defs[q].level);
  s.nights++;
  if (!breached) addRenown(8 + s.nights * 2);
  if (s.away.opening) {
    s.away.opening = 0;
    if (!breached) { s.away.realmOpen = 1; say("The way through is open"); addRenown(150); }
    else toast("The way stayed shut. It will take another Black Mirror.");
  }
  if (s.brewItem) { s.brewDay = s.day; s.brewMin = 0; }   // brews finish overnight
  for (int k = 0; k < 2; k++) if (s.away.slotItem[k]) { s.away.slotDay8[k] = (uint8_t)s.day; s.away.slotMin[k] = 0; }
  placing = 0; spellArmed = -1; selDef = -1;
  panel = P_SUMMARY;
  plat::sound(breached ? SND_FAIL : SND_DAWN);
}
