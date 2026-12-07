// The night: the portal opens and things come for the keep. Set traps, cast, survive till dawn.
#include "game.h"

static const int DOOR_TX = 20, DOOR_TY = 13;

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

void Game::rebuildFlow() {
  Map &m = maps[MAP_GROUNDS];
  memset(barricadeCost, 0, sizeof(barricadeCost));
  for (int i = 0; i < s.nDefs; i++)
    if (s.defs[i].type == DF_BARRICADE && s.defs[i].hp > 0) barricadeCost[s.defs[i].ty * m.w + s.defs[i].tx] = 12;
  // the keep door tile itself is inside the footprint edge; aim at the yard in front of it
  buildFlow(m, DOOR_TX, DOOR_TY, barricadeCost, flow);
  buildFlow(m, DOOR_TX, DOOR_TY, nullptr, flowGhost);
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

// ------------------------------------------------------------------ dusk
void Game::startNight() {
  night = true;
  nightPhase = 0;
  prepT = 40;
  wave = 0;
  int n = s.nights + 1;
  waves = clampi(2 + n / 2, 2, 6);
  bossPending = -1;
  if (n % 5 == 0) {
    int b = clampi(n / 5 - 1, 0, 5);
    int k = 0;
    for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) { if (k == b) { bossPending = i; break; } k++; }
  }
  for (auto &e : en) e.alive = false;
  for (auto &p : pr) p.alive = false;
  for (auto &p : pk) p.alive = false;
  for (auto &v : vis) v.active = false;
  for (int i = 0; i < MAX_DEFS; i++) defRt[i] = DefRt();
  memset(nightLoot, 0, sizeof(nightLoot));
  nightKills = nightGold = nightStolen = 0;
  breached = false;
  keepMax = 150 + (s.research[RS_WALLS] ? 100 : 0) + s.level * 12;
  keepHp = keepMax;
  wizMax = 40 + s.level * 6;
  wizHp = wizMax;
  manaMax = 50 + (s.research[RS_MANA] ? 40 : 0) + s.level * 3;
  mana = manaMax;
  for (int i = 0; i < SP_COUNT; i++) spellCd[i] = 0;
  spellArmed = -1; targetEnemy = -1; familiarT = 0; downT = 0; placing = 0;
  panel = P_NONE; pendingObj = -1; pendingVisitor = -1; actT = 0;
  enterMap(MAP_GROUNDS, KEEP_DOOR.x, KEEP_DOOR.y + 20);
  rebuildFlow();
  char b[48];
  if (bossPending >= 0) snprintf(b, sizeof(b), "Night %d - something big stirs", n);
  else snprintf(b, sizeof(b), "Night %d falls", n);
  say(b);
  toast("Place defences, then tap Start.");
  plat::sound(SND_NIGHT);
}

void Game::placeDefence(int tx, int ty) {
  Map &m = maps[MAP_GROUNDS];
  int item = placing;
  int type = -1;
  for (int d = 0; d < DF_COUNT; d++) if (DEFENCES[d].item == item) type = d;
  if (type < 0 || !have(item)) { placing = 0; return; }
  if (!m.free(tx, ty) || (abs(tx - DOOR_TX) <= 1 && abs(ty - DOOR_TY) <= 0)) { toast("Can't place it there."); plat::sound(SND_FAIL); return; }
  for (int i = 0; i < s.nDefs; i++) if (s.defs[i].tx == tx && s.defs[i].ty == ty) { toast("Something is already there."); return; }
  if (s.nDefs >= MAX_DEFS) { toast("No room for more defences."); placing = 0; return; }
  // a barricade must not seal the keep off completely: they'd have nothing to walk to
  DefState &d = s.defs[s.nDefs];
  d.type = (uint8_t)type; d.tx = (uint8_t)tx; d.ty = (uint8_t)ty;
  d.charges = DEFENCES[type].charges; d.hp = (int16_t)DEFENCES[type].hp;
  s.nDefs++;
  takeItem(item, 1);
  defRt[s.nDefs - 1] = DefRt();
  if (type == DF_BARRICADE) rebuildFlow();
  plat::sound(SND_PLANT);
  addFx(FX_RING, tx * TILE + 8, ty * TILE + 12, ui::GOOD);
  if (!have(item)) placing = 0;
}

void Game::spawnEnemy(int def, float x, float y, bool small) {
  for (auto &e : en) {
    if (e.alive) continue;
    e = Enemy();
    e.alive = true; e.def = (uint8_t)def; e.x = x; e.y = y; e.small = small;
    float scale = 1.0f + s.nights * 0.06f;
    e.maxHp = e.hp = ENEMIES[def].hp * scale * (small ? 0.35f : 1.0f);
    e.abilT = 3 + rng.f01() * 3;
    s.seen[def >> 3] |= 1 << (def & 7);
    return;
  }
}

void Game::hurtEnemy(int i, float dmg, bool trap) {
  Enemy &e = en[i];
  if (!e.alive) return;
  const EnemyDef &d = ENEMIES[e.def];
  if (d.ability == EA_ARMOR && trap) dmg *= 0.5f;
  e.hp -= dmg;
  e.flash = 0.12f;
  char b[8]; snprintf(b, sizeof(b), "%d", (int)(dmg + 0.5f));
  addFx(FX_TEXT, e.x + rng.range(-4, 4), e.y - SPRITES[d.sprite].h - 2, 0xFFFF, b, 0.6f);
  if (e.hp > 0) return;
  // gone
  e.alive = false;
  nightKills++; s.kills++;
  plat::sound(SND_HIT);
  addFx(FX_BURST, e.x, e.y - 8, d.boss ? 0xFD20 : 0xC618, nullptr, d.boss ? 1.2f : 0.45f);
  if (targetEnemy == i) targetEnemy = -1;
  if (d.ability == EA_SPLIT && !e.small) { spawnEnemy(e.def, e.x - 6, e.y, true); spawnEnemy(e.def, e.x + 6, e.y, true); }
  // loot
  int gold = rng.range(1, 2 + d.tier * 2) + (d.boss ? 60 + d.tier * 40 : 0) + e.carryGold;
  for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x; p.y = e.y; p.gold = (int16_t)gold; p.t = 0; break; }
  if (d.drop && rng.chance(e.small ? d.dropChance * 0.3f : d.dropChance)) {
    for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x + 8; p.y = e.y - 2; p.item = d.drop; p.n = 1; p.t = 0; break; }
  }
  if (d.boss) {
    s.inv[d.drop] += 1; nightLoot[d.drop]++;
    char b2[48]; snprintf(b2, sizeof(b2), "%s is defeated!", d.name);
    say(b2);
    plat::sound(SND_LEVEL);
    addRenown(40 + d.tier * 20);
  } else addRenown(e.small ? 0 : 1);
}

void Game::castSpell(int sp, float wx, float wy) {
  if (spellCd[sp] > 0 || mana < SPELLS[sp].mana) { plat::sound(SND_FAIL); return; }
  mana -= SPELLS[sp].mana;
  spellCd[sp] = SPELLS[sp].cooldown;
  plat::sound(SND_SPELL);
  float pw = 1.0f + s.level * 0.08f;
  switch (sp) {
    case SP_FIREBALL:
      shoot(wiz.x, wiz.y - 18, wx, wy, 220, 0, 2, false, -1);
      // the explosion happens where the ball lands (handled when it reaches its spot)
      for (auto &p : pr) if (p.alive && p.kind == 2 && p.dmg == 0) { p.dmg = 30 * pw; p.life = sqrtf(dist2(wiz.x, wiz.y - 18, wx, wy)) / 220; }
      break;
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

static float defX(const DefState &d) { return d.tx * TILE + 8.0f; }
static float defY(const DefState &d) { return d.ty * TILE + 14.0f; }

// ------------------------------------------------------------------ the night's frame
void Game::updateNight(float dt) {
  Map &m = maps[MAP_GROUNDS];
  // the wizard
  if (downT > 0) {
    downT -= dt;
    if (downT <= 0) { wizHp = wizMax * 0.6f; wiz.x = KEEP_DOOR.x; wiz.y = KEEP_DOOR.y + 18; toast("Back on your feet."); }
  } else {
    wiz.step(dt);
    if (wiz.moving) { /* walking */ }
  }
  float tx = clampf(wiz.x - SCR_W / 2, 0, (float)m.w * TILE - SCR_W);
  float ty = clampf(wiz.y - SCR_H / 2 - 8, -18, (float)m.h * TILE - SCR_H + 24);
  float k = clampf(dt * 5, 0, 1);
  camX += (tx - camX) * k; camY += (ty - camY) * k;
  mana = clampf(mana + dt * (3 + (s.research[RS_MANA] ? 2 : 0)), 0, manaMax);
  if (downT <= 0 && nearestEnemy(wiz.x, wiz.y, 40) < 0) wizHp = fminf(wizMax, wizHp + dt * 3);
  for (int i = 0; i < SP_COUNT; i++) if (spellCd[i] > 0) spellCd[i] -= dt;
  for (auto &f : fx) if (f.alive) { f.t += dt; if (f.t >= f.life) f.alive = false; }

  if (nightPhase == 0) {
    prepT -= dt;
    if (prepT <= 0) { nightPhase = 1; waveT = 0; placing = 0; }
    return;
  }
  if (nightPhase == 2) return;

  // ---- waves ----
  if (spawnLeft <= 0) {
    bool any = false;
    for (auto &e : en) if (e.alive) { any = true; break; }
    waveT -= dt;
    if (!any && waveT > 4) waveT = 4;
    if (!any && wave >= waves) {
      nightPhase = 2;
      endNight();
      return;
    }
    if (waveT <= 0) {
      if (wave < waves) {
        wave++;
        spawnLeft = 3 + s.nights + wave + s.level / 2;
        if (spawnLeft > 18) spawnLeft = 18;
        spawnT = 0.5f;
        waveT = 40;
        char b[32]; snprintf(b, sizeof(b), "Wave %d of %d", wave, waves);
        say(b);
        plat::sound(SND_BELL);
        if (wave == waves && bossPending >= 0) {
          spawnEnemy(bossPending, NIGHT_SPAWN[0].x, NIGHT_SPAWN[0].y + 8);
          char b2[48]; snprintf(b2, sizeof(b2), "%s comes!", ENEMIES[bossPending].name);
          say(b2);
          plat::sound(SND_BOOM);
          bossPending = -1;
        }
      }
    }
  } else {
    spawnT -= dt;
    if (spawnT <= 0) {
      spawnT = clampf(1.6f - s.nights * 0.08f, 0.5f, 1.6f) + rng.f01() * 0.5f;
      spawnLeft--;
      int maxT = enemyTier();
      int pick = -1;
      for (int tries = 0; tries < 50 && pick < 0; tries++) {
        int e = rng.range(0, ENEMY_COUNT - 1);
        if (ENEMIES[e].boss) continue;
        int t = ENEMIES[e].tier;
        if (t > maxT) continue;
        if (t < maxT - 2 && tries < 30) continue;
        pick = e;
      }
      if (pick < 0) pick = 1;
      int sp = (s.nights >= 1 && rng.chance(0.35f)) ? 1 : 0;
      if (s.nights >= 4 && rng.chance(0.2f)) sp = 2;
      spawnEnemy(pick, NIGHT_SPAWN[sp].x + rng.range(-8, 8), NIGHT_SPAWN[sp].y + rng.range(-6, 6));
    }
  }

  // ---- creatures ----
  float doorX = KEEP_DOOR.x, doorY = KEEP_DOOR.y + 10;
  bool lanterns = s.research[RS_LANTERNS];
  for (int i = 0; i < 64; i++) {
    Enemy &e = en[i];
    if (!e.alive) continue;
    const EnemyDef &d = ENEMIES[e.def];
    if (e.flash > 0) e.flash -= dt;
    if (e.frozenT > 0) { e.frozenT -= dt; continue; }
    if (e.poisonT > 0) { e.poisonT -= dt; hurtEnemy(i, 4 * dt, true); if (!e.alive) continue; }
    if (d.ability == EA_REGEN) e.hp = fminf(e.maxHp, e.hp + dt * (d.boss ? 6 : 2));
    float spd = d.speed * (e.small ? 1.2f : 1.0f);
    if (e.slowT > 0) { e.slowT -= dt; spd *= e.slowK; }
    if (lanterns && dist2(e.x, e.y, doorX, doorY) < 110 * 110) spd *= 0.8f;
    e.atkT -= dt;
    e.abilT -= dt;
    // abilities on a timer
    if (e.abilT <= 0) {
      e.abilT = 4 + rng.f01() * 2;
      if (d.ability == EA_HEAL) {
        for (auto &o : en) if (o.alive && dist2(o.x, o.y, e.x, e.y) < 60 * 60) o.hp = fminf(o.maxHp, o.hp + 10);
        addFx(FX_RING, e.x, e.y - 8, 0x87F0, nullptr, 0.5f);
      } else if (d.ability == EA_SUMMON) {
        spawnEnemy(7, e.x - 10, e.y); spawnEnemy(7, e.x + 10, e.y);
      } else if (d.ability == EA_REGEN && d.boss) {
        spawnEnemy(10, e.x + rng.range(-20, 20), e.y + 10, true);
      } else if (d.ability == EA_BEAM) {
        // the watcher's gaze: a line toward the wizard that burns what it crosses
        addFx(FX_BOLT_LINE, e.x, e.y - 30, 0xF800, nullptr, 0.5f, wiz.x, wiz.y - 10);
        if (downT <= 0 && dist2(e.x, e.y, wiz.x, wiz.y) < 200 * 200) { wizHp -= 12; plat::sound(SND_HURT); }
        for (int k2 = 0; k2 < s.nDefs; k2++) if (dist2(defX(s.defs[k2]), defY(s.defs[k2]), wiz.x, wiz.y) < 40 * 40) s.defs[k2].hp -= 30;
      } else if (d.ability == EA_FREEZE) {
        for (int k2 = 0; k2 < s.nDefs; k2++) if (dist2(defX(s.defs[k2]), defY(s.defs[k2]), e.x, e.y) < 60 * 60) defRt[k2].frozenT = 4;
        addFx(FX_RING, e.x, e.y - 8, 0xBFFF, nullptr, 0.6f);
      }
    }
    // near the wizard: fight
    float dw2 = dist2(e.x, e.y, wiz.x, wiz.y);
    float dd2 = dist2(e.x, e.y, doorX, doorY);
    bool ranged = d.ability == EA_RANGED;
    if (downT <= 0 && dw2 < (ranged ? 80 * 80 : 14 * 14) && d.ability != EA_THIEF) {
      if (e.atkT <= 0) {
        e.atkT = 1.1f;
        if (ranged) shoot(e.x, e.y - 12, wiz.x, wiz.y - 10, 110, d.dmg, 1, true);
        else if (d.ability == EA_EXPLODE) { wizHp -= d.dmg; e.hp = 0; hurtEnemy(i, 1, false); addFx(FX_BURST, e.x, e.y, 0xFD20, nullptr, 0.6f); plat::sound(SND_BOOM); }
        else { wizHp -= d.dmg * 0.6f; plat::sound(SND_HURT); }
        if (wizHp <= 0) { wizHp = 0; downT = 6; wiz.moving = false; say("The wizard is down!"); }
      }
      if (!ranged) continue;
    }
    // at the door: attack the keep
    if (dd2 < (ranged ? 70 * 70 : 16 * 16)) {
      if (d.ability == EA_THIEF && !e.fleeing) {
        int st = clampi((int)s.gold / 10, 0, 25);
        addGold(-st); e.carryGold = st; nightStolen += st; e.fleeing = true;
        char b[40]; snprintf(b, sizeof(b), "A goblin stole %d gold!", st);
        toast(b); plat::sound(SND_FAIL);
      } else if (e.atkT <= 0) {
        e.atkT = 1.2f;
        if (ranged) shoot(e.x, e.y - 12, doorX, doorY - 8, 110, d.dmg, 1, true, -2);
        else if (d.ability == EA_EXPLODE) { keepHp -= d.dmg * 2; e.hp = 0; hurtEnemy(i, 1, false); plat::sound(SND_BOOM); }
        else { keepHp -= d.dmg * 0.7f; addFx(FX_SPARK, doorX, doorY - 10, 0xF800, nullptr, 0.3f); plat::sound(SND_HIT); }
      }
      if (!e.fleeing) continue;
    }
    // movement
    float mx = 0, my = 0;
    if (e.fleeing) {
      mx = NIGHT_SPAWN[1].x - e.x; my = NIGHT_SPAWN[1].y - e.y;
      if (mx * mx + my * my < 100) { e.alive = false; continue; }   // got away with it
    } else if (d.ability == EA_FLY || (d.boss && d.ability == EA_FLY)) {
      mx = doorX - e.x; my = doorY - e.y;
    } else {
      int tx2 = clampi((int)e.x / TILE, 0, m.w - 1), ty2 = clampi((int)(e.y - 2) / TILE, 0, m.h - 1);
      const uint16_t *f = d.ability == EA_GHOST ? flowGhost : flow;
      int best = ty2 * m.w + tx2;
      uint16_t bv = f[best];
      static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
      for (int q = 0; q < 4; q++) {
        int nx = tx2 + DX[q], ny = ty2 + DY[q];
        if (!m.inside(nx, ny)) continue;
        if (f[ny * m.w + nx] < bv) { bv = f[ny * m.w + nx]; best = ny * m.w + nx; }
      }
      if (bv == 0xFFFF) { mx = doorX - e.x; my = doorY - e.y; }   // lost: just head for the door
      else {
        float gx = (best % m.w) * TILE + 8, gy = (best / m.w) * TILE + 12;
        // a barricade in the way: smash it
        if (d.ability != EA_GHOST && barricadeCost[best]) {
          for (int k2 = 0; k2 < s.nDefs; k2++) {
            DefState &df = s.defs[k2];
            if (df.type == DF_BARRICADE && df.hp > 0 && df.ty * m.w + df.tx == best && dist2(e.x, e.y, gx, gy) < 22 * 22) {
              if (e.atkT <= 0) { e.atkT = 1.0f; df.hp -= d.dmg; defRt[k2].flash = 0.15f; plat::sound(SND_HIT);
                if (df.hp <= 0) { rebuildFlow(); addFx(FX_BURST, gx, gy, 0x8410); } }
              gx = e.x; gy = e.y;
            }
          }
        }
        mx = gx - e.x; my = gy - e.y;
        if (bv <= 1) { mx = doorX - e.x; my = doorY - e.y; }
      }
    }
    float ml = sqrtf(mx * mx + my * my);
    if (ml > 0.5f) {
      e.x += mx / ml * spd * dt; e.y += my / ml * spd * dt;
      if (fabsf(mx) > 1) e.flip = mx < 0;
    }
    // burning feet and sabotage
    if (d.ability == EA_BURN || d.ability == EA_SABOTEUR) {
      for (int k2 = 0; k2 < s.nDefs; k2++) {
        DefState &df = s.defs[k2];
        if (df.charges && dist2(defX(df), defY(df), e.x, e.y) < 10 * 10 && (df.type == DF_SNARE || df.type == DF_FIRERUNE || df.type == DF_SPOREMINE)) {
          df.charges = 0;
          addFx(FX_TEXT, defX(df), defY(df) - 16, ui::BAD, d.ability == EA_BURN ? "burnt" : "disarmed");
        }
      }
    }
  }

  // ---- defences ----
  for (int k2 = 0; k2 < s.nDefs; k2++) {
    DefState &df = s.defs[k2];
    DefRt &rt = defRt[k2];
    if (rt.flash > 0) rt.flash -= dt;
    if (rt.frozenT > 0) { rt.frozenT -= dt; continue; }
    rt.cool -= dt;
    float x = defX(df), y = defY(df);
    switch (df.type) {
      case DF_SNARE:
        if (!df.charges || rt.cool > 0) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].ability != EA_FLY && ENEMIES[en[i].def].ability != EA_GHOST &&
                                         dist2(en[i].x, en[i].y, x, y) < 12 * 12) {
          en[i].slowT = 1.5f; en[i].slowK = 0.35f; hurtEnemy(i, 4, true); df.charges--; rt.cool = 0.5f; break;
        }
        break;
      case DF_FIRERUNE:
        if (!df.charges || rt.cool > 0) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].ability != EA_FLY && dist2(en[i].x, en[i].y, x, y) < 12 * 12) {
          addFx(FX_BURST, x, y - 6, 0xFC00, nullptr, 0.5f);
          plat::sound(SND_BOOM);
          for (int j = 0; j < 64; j++) if (en[j].alive && dist2(en[j].x, en[j].y, x, y) < 30 * 30) hurtEnemy(j, 24, true);
          df.charges--; rt.cool = 1.2f; break;
        }
        break;
      case DF_WARD:
        if (df.hp <= 0 || rt.cool > 0) break;
        {
          int t = nearestEnemy(x, y - 16, 90);
          if (t >= 0) { shoot(x, y - 26, en[t].x, en[t].y - 10, 180, 7 + s.level * 0.6f, 0, false, t); rt.cool = 1.0f; }
        }
        break;
      case DF_FROST:
        if (df.hp <= 0) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, x, y) < 44 * 44) { en[i].slowT = 0.3f; en[i].slowK = 0.5f; }
        break;
      case DF_SPOREMINE:
        if (!df.charges) break;
        for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].ability != EA_FLY && dist2(en[i].x, en[i].y, x, y) < 14 * 14) {
          addFx(FX_CLOUD, x, y - 8, 0xA81F, nullptr, 1.5f);
          for (int j = 0; j < 64; j++) if (en[j].alive && dist2(en[j].x, en[j].y, x, y) < 40 * 40) en[j].poisonT = 5;
          df.charges = 0; break;
        }
        break;
      default: break;
    }
  }
  // used-up and broken defences go away
  int w2 = 0;
  bool flowDirty = false;
  for (int k2 = 0; k2 < s.nDefs; k2++) {
    DefState &df = s.defs[k2];
    bool gone = DEFENCES[df.type].charges ? df.charges == 0 : df.hp <= 0;
    if (gone) { if (df.type == DF_BARRICADE) flowDirty = true; continue; }
    defRt[w2] = defRt[k2];
    s.defs[w2++] = df;
  }
  s.nDefs = (uint8_t)w2;
  if (flowDirty) rebuildFlow();

  // ---- the keep's own door lamp spits sparks at anything close ----
  {
    static float keepT = 0;
    keepT -= dt;
    if (keepT <= 0) {
      int t = nearestEnemy(doorX, doorY - 20, 70);
      if (t >= 0) { shoot(doorX, doorY - 30, en[t].x, en[t].y - 10, 170, 4 + s.level * 0.5f, 0, false, t); keepT = 1.4f; }
      else keepT = 0.3f;
    }
  }
  // ---- the wizard fights back ----
  if (downT <= 0) {
    boltT -= dt;
    if (boltT <= 0) {
      int t = (targetEnemy >= 0 && en[targetEnemy].alive && dist2(en[targetEnemy].x, en[targetEnemy].y, wiz.x, wiz.y) < 130 * 130) ? targetEnemy : nearestEnemy(wiz.x, wiz.y, 110);
      if (t >= 0) {
        shoot(wiz.x + (wiz.flip ? -6 : 6), wiz.y - 22, en[t].x, en[t].y - 10, 200, 7 + s.level * 1.2f + (s.research[RS_BOLT] ? 5 : 0), 0, false, t);
        boltT = 0.55f;
        wiz.flip = en[t].x < wiz.x;
        plat::sound(SND_ZAP);
      } else boltT = 0.2f;
    }
    // loot
    for (auto &p : pk) {
      if (!p.alive) continue;
      p.t += dt;
      float d2 = dist2(p.x, p.y, wiz.x, wiz.y);
      if (d2 < 40 * 40 && p.t > 0.4f) { float d = sqrtf(d2) + 0.1f; p.x += (wiz.x - p.x) / d * 140 * dt; p.y += (wiz.y - p.y) / d * 140 * dt; }
      if (d2 < 10 * 10) {
        p.alive = false;
        if (p.gold) { addGold(p.gold); nightGold += p.gold; plat::sound(SND_COIN); }
        if (p.item) { s.inv[p.item] += p.n; nightLoot[p.item] += p.n; plat::sound(SND_PICK); }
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
    p.x += p.vx * dt; p.y += p.vy * dt; p.life -= dt;
    if (p.hostile) {
      if (p.target == -2 && dist2(p.x, p.y, doorX, doorY - 8) < 12 * 12) { keepHp -= p.dmg; p.alive = false; continue; }
      if (downT <= 0 && dist2(p.x, p.y, wiz.x, wiz.y - 10) < 10 * 10) {
        wizHp -= p.dmg; p.alive = false; plat::sound(SND_HURT);
        if (wizHp <= 0) { wizHp = 0; downT = 6; wiz.moving = false; say("The wizard is down!"); }
        continue;
      }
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
    if (p.life <= 0) p.alive = false;
  }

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
  }
}

void Game::endNight() {
  // whatever's lying about gets swept up at dawn
  for (auto &p : pk) if (p.alive) {
    p.alive = false;
    if (p.gold) { addGold(p.gold); nightGold += p.gold; }
    if (p.item) { s.inv[p.item] += p.n; nightLoot[p.item] += p.n; }
  }
  s.nights++;
  if (!breached) addRenown(8 + s.nights * 2);
  if (s.brewItem) { s.brewDay = s.day; s.brewMin = 0; }   // brews finish overnight
  panel = P_SUMMARY;
  plat::sound(breached ? SND_FAIL : SND_DAWN);
}
