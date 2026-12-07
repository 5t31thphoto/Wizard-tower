// The day: using things, the garden, the cauldron, the shelves, and the people who come to the shop.
#include "game.h"

static int recipeFor(int item) { for (int r = 0; r < RECIPE_COUNT; r++) if (RECIPES[r].out == item) return r; return -1; }

// ------------------------------------------------------------------ using things
void Game::interact(int oi) {
  Map &m = maps[cur];
  if (oi < 0 || oi >= m.nObj) return;
  Obj &o = m.objs[oi];
  switch (o.kind) {
    case OK_NODE: {
      if (s.nodeReady[o.b] > s.day) {
        char b[48]; int d = s.nodeReady[o.b] - s.day;
        snprintf(b, sizeof(b), "Picked clean. Back in %d day%s.", d, d > 1 ? "s" : "");
        toast(b);
        return;
      }
      int k = nodeKind(o.b, o.a);
      actT = NODES[k].chop ? 1.4f : 0.8f;
      actObj = oi;
      plat::sound(NODES[k].chop ? SND_CHOP : SND_PICK);
      wiz.flip = o.x < wiz.x;
      break;
    }
    case OK_PLOT: {
      PlotState &p = s.plots[o.a];
      if (p.crop == 255) { panel = P_PLANT; panelArg = (uint8_t)o.a; scroll = 0; return; }
      const CropDef &c = CROPS[p.crop];
      if (p.days >= c.days) {
        int n = c.yieldN + (rng.chance(0.3f) ? 1 : 0);
        addItem(c.yield, n);
        if (rng.chance(0.5f)) addItem(c.seed, 1);
        p.crop = 255; p.days = 0; p.watered = 0;
        plat::sound(SND_PICK);
        advanceClock(5);
        addFx(FX_SPARK, o.x - 8, o.y - 16, 0x7FE0);
      } else if (!p.watered) {
        p.watered = 1;
        plat::sound(SND_PLANT);
        toast("Watered.");
        addFx(FX_CLOUD, o.x - 8, o.y - 12, 0x4D9F);
        advanceClock(3);
      } else {
        char b[48]; snprintf(b, sizeof(b), "%s: ready in %d day%s.", ITEMS[c.yield].name, c.days - p.days, c.days - p.days > 1 ? "s" : "");
        toast(b);
      }
      break;
    }
    case OK_DOOR: enterMap(MAP_SHOP, SHOP_DOOR.x, SHOP_DOOR.y - 12); break;
    case OK_EXIT:
      if (o.a == MAP_GROUNDS && cur == MAP_SHOP) enterMap(MAP_GROUNDS, GROUNDS_FROM_SHOP.x, GROUNDS_FROM_SHOP.y);
      else if (o.a == MAP_GROUNDS) enterMap(MAP_GROUNDS, GROUNDS_FROM_FOREST.x, GROUNDS_FROM_FOREST.y);
      else if (o.a == MAP_FOREST) enterMap(MAP_FOREST, FOREST_ENTRY.x - 24, FOREST_ENTRY.y);
      break;
    case OK_SHELF: panel = P_SHELF; panelArg = (uint8_t)o.a; scroll = 0; break;
    case OK_CAULDRON:
      if (s.brewItem) {
        if (brewReady()) collectBrew();
        else {
          float left = (s.brewDay - s.day) * (NIGHT_START - DAY_START) + s.brewMin - s.minute;
          char b[48]; snprintf(b, sizeof(b), "%s brewing: %d min left.", ITEMS[s.brewItem].name, (int)left + 1);
          toast(b, ITEMS[s.brewItem].sprite);
        }
      } else { panel = P_BREW; tab = 0; scroll = 0; sel = -1; nMix = 0; }
      break;
    case OK_BED:
      if (s.minute < 12 * 60) toast("Sleep at this hour? The cauldron would never forgive you.");
      else openConfirm("Rest until nightfall?", 1);
      break;
    case OK_BOOKCASE: panel = P_RESEARCH; scroll = 0; sel = -1; break;
    case OK_WELL: {
      int n = 0;
      for (int i = 0; i < s.nPlots; i++) if (s.plots[i].crop != 255 && !s.plots[i].watered) { s.plots[i].watered = 1; n++; }
      if (n) { char b[48]; snprintf(b, sizeof(b), "Watered %d plot%s from the well.", n, n > 1 ? "s" : ""); toast(b); advanceClock(10); plat::sound(SND_PLANT); }
      else toast("Cold, deep water. The garden has had its fill today.");
      break;
    }
    case OK_PORTAL: toast(night ? "The arch is open. They come through here." : "An old arch, older than the tower. It hums at dusk."); break;
    case OK_BRAMBLE:
      toast(o.a == 1 ? "Briars, thick as a wall. The Briar Path is in your books." : "Crystal grown shut. The Crystal Road is in your books.");
      break;
    case OK_SIGN: toast("WIZARD'S KEEP. Remedies, charms, curiosities. Knock twice."); break;
    case OK_MARKET: panel = P_MARKET; scroll = 0; sel = -1; break;
    case OK_GREENHOUSE:
      if (s.greenhouseDay >= s.day) { toast("The seedlings need another day under glass."); break; }
      {
        // a few seedlings ready each morning: better ones as your renown grows
        static const uint8_t SEEDS[] = {IT_SEED_SAGE, IT_SEED_PUMPKIN, IT_SEED_MOON, IT_SEED_NIGHT, IT_SEED_GLOW, IT_SEED_FIRE};
        int top = clampi(1 + s.level / 2, 1, 5);
        int n = 1 + (s.level >= 3) + (rng.chance(0.4f) ? 1 : 0);
        for (int k = 0; k < n; k++) addItem(SEEDS[rng.range(0, top)], 1);
        s.greenhouseDay = s.day;
        plat::sound(SND_PICK);
        advanceClock(5);
      }
      break;
    default: break;
  }
}

void Game::gatherDone() {
  Map &m = maps[cur];
  if (actObj < 0 || actObj >= m.nObj) return;
  Obj &o = m.objs[actObj];
  actObj = -1;
  if (o.kind != OK_NODE) return;
  const NodeDef &n = NODES[nodeKind(o.b, o.a)];
  int cnt = rng.range(n.nMin, n.nMax);
  if (s.research[RS_DEEPWOOD] && rng.chance(0.15f)) cnt++;
  addItem(n.item, cnt);
  if (n.extra && rng.chance(n.extraChance)) addItem(n.extra, 1);
  s.nodeReady[o.b] = (uint16_t)(s.day + (n.chop ? 3 : 2));
  addFx(FX_SPARK, o.x, o.y - 12, 0xFFE0);
  advanceClock(n.chop ? 20 : 10);
}

// ------------------------------------------------------------------ the garden
void Game::growGarden() {
  for (int i = 0; i < s.nPlots; i++) {
    PlotState &p = s.plots[i];
    if (p.crop == 255) continue;
    if (p.watered || raining) p.days = (uint8_t)clampi(p.days + 1, 0, 9);
    p.watered = raining ? 1 : 0;
  }
}

// ------------------------------------------------------------------ the cauldron
bool Game::brewReady() const {
  if (!s.brewItem) return false;
  if (night) return true;
  return s.day > s.brewDay || (s.day == s.brewDay && s.minute >= s.brewMin);
}

void Game::startBrew(int r) {
  const Recipe &rc = RECIPES[r];
  for (int k = 0; k < 3; k++) if (rc.in[k] && have(rc.in[k]) < rc.inN[k]) { toast("Something's missing from the bench."); plat::sound(SND_FAIL); return; }
  for (int k = 0; k < 3; k++) if (rc.in[k]) takeItem(rc.in[k], rc.inN[k]);
  float dur = rc.minutes * (s.research[RS_CAULDRON] ? 0.5f : 1.0f);
  s.brewItem = rc.out; s.brewCount = rc.outN;
  float fin = s.minute + dur;
  s.brewDay = s.day;
  if (fin >= NIGHT_START) { s.brewDay++; fin = DAY_START + (fin - NIGHT_START); }
  s.brewMin = fin;
  plat::sound(SND_BREW);
  char b[48]; snprintf(b, sizeof(b), "Brewing %s...", ITEMS[rc.out].name);
  toast(b, ITEMS[rc.out].sprite);
  advanceClock(5);
  panel = P_NONE;
}

void Game::collectBrew() {
  addItem(s.brewItem, s.brewCount);
  addFx(FX_SPARK, 262, 80, 0xF81F);
  plat::sound(SND_PICK);
  s.brewItem = 0; s.brewCount = 0;
}

// mix whatever's in the pot: a recipe you don't know yet, or sludge
int Game::experiment() {
  uint8_t cnt[IT_COUNT];
  memset(cnt, 0, sizeof(cnt));
  for (int i = 0; i < nMix; i++) cnt[mix[i]]++;
  for (int i = 0; i < nMix; i++) if (have(mix[i]) < cnt[mix[i]]) { toast("You don't have enough of those."); return -1; }
  int found = -1;
  for (int r = 0; r < RECIPE_COUNT && found < 0; r++) {
    const Recipe &rc = RECIPES[r];
    bool ok = true;
    int need = 0;
    for (int k = 0; k < 3; k++) if (rc.in[k]) { need++; if (!cnt[rc.in[k]]) ok = false; }
    int distinct = 0;
    for (int i = 0; i < IT_COUNT; i++) if (cnt[i]) distinct++;
    if (ok && distinct == need) found = r;
  }
  if (found >= 0 && RECIPES[found].minLevel > s.level + 1) {
    toast("It fizzles and sulks. That one is beyond you, for now.");
    found = -2;
  }
  if (found >= 0) {
    bool isNew = !knowsRecipe(found);
    s.recipesKnown |= 1u << found;
    // make sure there's enough for the real recipe
    const Recipe &rc = RECIPES[found];
    bool enough = true;
    for (int k = 0; k < 3; k++) if (rc.in[k] && have(rc.in[k]) < rc.inN[k]) enough = false;
    if (isNew) {
      char b[48]; snprintf(b, sizeof(b), "Discovery! %s", ITEMS[rc.out].name);
      say(b);
      addRenown(5);
      plat::sound(SND_LEVEL);
    }
    if (enough) startBrew(found);
    else { toast("Written in the book. Gather enough to brew it properly."); panel = P_NONE; }
    nMix = 0;
    return found;
  }
  // sludge
  for (int i = 0; i < nMix; i++) takeItem(mix[i], 1);
  s.brewItem = IT_SLUDGE; s.brewCount = 1; s.brewDay = s.day; s.brewMin = s.minute + 10;
  if (s.brewMin >= NIGHT_START) s.brewMin = NIGHT_START - 1;
  toast("It blackens and dies. Caput mortuum: the dead head.");
  plat::sound(SND_FAIL);
  nMix = 0;
  panel = P_NONE;
  return -1;
}

// ------------------------------------------------------------------ shelves
void Game::stockShelf(int sh, int item) {
  ShelfState &st = s.shelves[sh];
  if (st.item && st.item != item && st.count) addItem(st.item, st.count, true);
  if (st.item != item) st.count = 0;
  int n = clampi(have(item), 0, 6 - st.count);
  if (n <= 0) return;
  takeItem(item, n);
  st.item = (uint8_t)item; st.count = (uint8_t)(st.count + n);
  plat::sound(SND_PICK);
}

// ------------------------------------------------------------------ research
void Game::study(int r) {
  const ResearchDef &d = RESEARCH[r];
  if (s.research[r] || s.gold < d.gold || have(d.item) < d.itemN || s.level < d.minLevel) return;
  if (d.needs != 255 && !s.research[d.needs]) return;
  addGold(-(int)d.gold);
  takeItem(d.item, d.itemN);
  s.research[r] = 1;
  plat::sound(SND_LEVEL);
  char b[48]; snprintf(b, sizeof(b), "Learned: %s", d.name);
  say(b);
  switch (r) {
    case RS_PLOTS: s.nPlots = (uint8_t)clampi(s.nPlots + 3, 0, MAX_PLOTS); for (int i = 0; i < MAX_PLOTS; i++) if (i >= 3 && s.plots[i].crop == 0 && s.plots[i].days == 0 && !s.plots[i].watered) s.plots[i].crop = 255; break;
    case RS_SHELVES: s.nShelves = (uint8_t)clampi(s.nShelves + 2, 0, 6); break;
    case RS_FIREBALL: s.spells |= 1 << SP_FIREBALL; break;
    case RS_FROST: s.spells |= 1 << SP_FROST; break;
    case RS_LIGHTNING: s.spells |= 1 << SP_LIGHTNING; break;
    case RS_FAMILIAR: s.spells |= 1 << SP_FAMILIAR; break;
    default: break;
  }
  addRenown(10);
  float wx = wiz.x, wy = wiz.y;
  rebuildMaps();
  wiz.x = wx; wiz.y = wy;
  saveGame();
}

// ------------------------------------------------------------------ visitors
int Game::waitingCount() const {
  int n = 0;
  for (auto &v : vis) if (v.active && (v.state == VS_WAIT || v.state == VS_QUEUE)) n++;
  return n;
}

void Game::questCheckDue() {
  for (int q = 1; q < QUEST_COUNT; q++) {
    QuestState &st = s.quests[q];
    if (st.state == 1 && QUESTS[q].days && s.day > st.due) {
      st.state = 3;
      char b[48]; snprintf(b, sizeof(b), "Quest failed: %s", QUESTS[q].title);
      toast(b);
    }
  }
}

static bool visitorBusy(const Game &g, int def) {
  for (auto &v : g.vis) if (v.active && v.def == def) return true;
  return false;
}

void Game::spawnVisitor() {
  int slot = -1;
  for (int i = 0; i < 6; i++) if (!vis[i].active) { slot = i; break; }
  if (slot < 0) return;
  int maxT = visitorTier();
  int pick = -1;
  // the story first: a quest giver with something to say
  if (rng.chance(0.45f) || (s.day == 2 && s.minute < 10 * 60)) {
    for (int k = 0; k < 40 && pick < 0; k++) {
      int v = rng.range(0, VISITOR_COUNT - 1);
      const VisitorDef &d = VISITORS[v];
      if (d.tier > maxT || visitorBusy(*this, v)) continue;
      if (d.kind == VK_QUEST) {
        uint8_t st = s.quests[d.quest].state;
        if (st == 0 || st == 1) pick = v;
      } else if (d.kind == VK_SPECIAL) {
        uint8_t st = s.quests[d.quest].state;
        if (d.quest == 7 && s.nights >= 3) continue;       // the warning comes before the first boss
        if (d.quest == 10 && s.research[RS_LANTERNS]) continue;
        if (d.quest == 3 && s.day % 4 != 0) continue;       // Hopwick does rounds
        if (st == 0 || d.quest == 3) pick = v;
      }
    }
  }
  if (pick < 0) {
    // ordinary custom, leaning toward the strangest tier you've reached
    int t = maxT;
    float r = rng.f01();
    if (r < 0.25f) t = maxT - 2; else if (r < 0.55f) t = maxT - 1;
    t = clampi(t, 0, 5);
    for (int k = 0; k < 60 && pick < 0; k++) {
      int v = rng.range(0, VISITOR_COUNT - 1);
      const VisitorDef &d = VISITORS[v];
      if (d.tier != t && k < 40) continue;
      if (d.tier > maxT || visitorBusy(*this, v)) continue;
      if (d.kind != VK_BUYER && d.kind != VK_REQUEST) continue;
      pick = v;
    }
  }
  if (s.day == 1 && s.served == 0 && s.minute < 9 * 60 && !visitorBusy(*this, 1)) pick = 1;   // Mara starts things gently
  if (pick < 0) return;
  Visitor &v = vis[slot];
  v = Visitor();
  v.active = true; v.def = (uint8_t)pick; v.map = MAP_GROUNDS; v.state = VS_ROAD_IN;
  v.w.x = ROAD_IN.x; v.w.y = ROAD_IN.y; v.w.speed = 42 + rng.range(0, 12);
  v.w.go(maps[MAP_GROUNDS], PATH_TURN.x, PATH_TURN.y);
  v.patience = 70 + rng.range(0, 30);
  s.met[pick >> 3] |= 1 << (pick & 7);
  plat::sound(SND_BELL);
}

void Game::updateVisitors(float dt) {
  // the schedule: more people as your renown grows, none after six
  if (s.minute >= 7 * 60 + 30 && s.minute < 18 * 60) {
    visitorTimer -= dt;
    int busy = 0;
    for (auto &v : vis) if (v.active) busy++;
    if (visitorTimer <= 0 && busy < 3 + (s.level >= 4 ? 1 : 0)) {
      spawnVisitor();
      visitorTimer = clampf(46 - s.level * 2.5f, 22, 46) + rng.range(0, 14);
    }
  }
  Map &shop = maps[MAP_SHOP];
  for (int i = 0; i < 6; i++) {
    Visitor &v = vis[i];
    if (!v.active) continue;
    Map &m = maps[v.map];
    bool was = v.w.moving;
    v.w.step(dt);
    bool arrived = was && !v.w.moving;
    const VisitorDef &d = VISITORS[v.def];
    switch (v.state) {
      case VS_ROAD_IN:
        if (!v.w.moving) { v.state = VS_TO_DOOR; v.w.go(m, KEEP_DOOR.x, KEEP_DOOR.y + 12); }
        break;
      case VS_TO_DOOR:
        if (!v.w.moving) {
          v.state = VS_ENTER; v.map = MAP_SHOP;
          v.w.x = SHOP_DOOR.x; v.w.y = SHOP_DOOR.y - 6;
          if (cur == MAP_SHOP) plat::sound(SND_DOOR);
          // buyers browse a stocked shelf first
          v.shelf = -1;
          if (d.kind == VK_BUYER) {
            int opts[6], n = 0;
            for (int sh = 0; sh < s.nShelves; sh++) if (s.shelves[sh].count) {
              if (d.want && s.shelves[sh].item == d.want) { opts[0] = sh; n = 1; break; }
              opts[n++] = sh;
            }
            if (n) v.shelf = (int8_t)opts[rng.range(0, n - 1)];
          }
          v.timer = v.patience * 1.6f;   // how long they'll put up with the queue
          if (v.shelf >= 0) { v.state = VS_BROWSE; v.w.go(shop, SHELF_POS[v.shelf].x, SHELF_POS[v.shelf].y + 18); }
          else { v.state = VS_QUEUE; v.w.go(shop, SHOP_CUSTOMER.x, SHOP_CUSTOMER.y); }
        }
        break;
      case VS_BROWSE:
        if (!v.w.moving) {
          if (v.timer > v.patience * 1.6f - 3) v.timer -= dt;   // three seconds of browsing
          else {
            v.timer = v.patience * 1.6f;
            ShelfState &st = s.shelves[v.shelf];
            if (st.count) { v.carry = st.item; st.count--; if (!st.count) st.item = 0; }
            v.state = VS_QUEUE; v.w.go(shop, SHOP_CUSTOMER.x, SHOP_CUSTOMER.y);
          }
        }
        break;
      case VS_QUEUE: {
        // one at a time at the counter; the rest wait behind (and only so long)
        bool counterFree = true;
        for (int j = 0; j < 6; j++) if (j != i && vis[j].active && vis[j].state == VS_WAIT) counterFree = false;
        v.timer -= dt;
        if (v.timer <= 0) {
          if (v.carry) { int sh = v.shelf >= 0 ? v.shelf : 0; s.shelves[sh].item = v.carry; s.shelves[sh].count++; v.carry = 0; }
          char b[48]; snprintf(b, sizeof(b), "%s got tired of the queue.", d.name);
          toast(b, d.portrait);
          v.state = VS_LEAVE; v.happy = false;
          v.w.go(shop, SHOP_DOOR.x, SHOP_DOOR.y - 4);
          break;
        }
        if (!v.w.moving) {
          float qx = SHOP_CUSTOMER.x + (i % 2 ? 24 : -24) + (i / 2) * 6, qy = SHOP_CUSTOMER.y + 32 + (i / 2) * 10;
          if (counterFree) {
            if (dist2(v.w.x, v.w.y, SHOP_CUSTOMER.x, SHOP_CUSTOMER.y) > 9) v.w.go(shop, SHOP_CUSTOMER.x, SHOP_CUSTOMER.y);
            else { v.state = VS_WAIT; v.timer = clampf(v.timer, 40, v.patience); v.w.flip = false; if (cur == MAP_SHOP) plat::sound(SND_BELL); }
          } else if (dist2(v.w.x, v.w.y, qx, qy) > 64) {
            v.w.go(shop, qx, qy);
          }
        }
        break;
      }
      case VS_WAIT:
        v.timer -= dt;
        if (!v.toldWaiting && cur != MAP_SHOP) { v.toldWaiting = true; toast("The shop bell rang. Someone is waiting.", d.portrait); }
        if (v.timer <= 0) {
          // gave up
          if (v.carry) { s.shelves[v.shelf >= 0 ? v.shelf : 0].count++; s.shelves[v.shelf >= 0 ? v.shelf : 0].item = v.carry; v.carry = 0; }
          char b[48]; snprintf(b, sizeof(b), "%s got tired of waiting.", d.name);
          toast(b, d.portrait);
          v.state = VS_LEAVE; v.happy = false;
          v.w.go(shop, SHOP_DOOR.x, SHOP_DOOR.y - 4);
        }
        break;
      case VS_LEAVE:
        if (!v.w.moving) {
          v.state = VS_OUT; v.map = MAP_GROUNDS;
          v.w.x = KEEP_DOOR.x; v.w.y = KEEP_DOOR.y + 14;
          v.w.go(maps[MAP_GROUNDS], ROAD_IN.x + 4, ROAD_IN.y + (i % 2) * 8);
        }
        break;
      case VS_OUT:
        if (!v.w.moving) v.active = false;
        break;
      default: break;
    }
    (void)arrived;
  }
}

// ------------------------------------------------------------------ talking
void Game::talkTo(int vi) {
  Visitor &v = vis[vi];
  if (!v.active || v.state != VS_WAIT) return;
  openDialog(vi);
}

static void setOpt(Dialog &d, const char *t, uint8_t act, bool ok = true) {
  if (d.nOpt >= 3) return;
  strncpy(d.opt[d.nOpt], t, 27); d.opt[d.nOpt][27] = 0;
  d.act[d.nOpt] = act; d.optOk[d.nOpt] = ok; d.nOpt++;
}

void Game::openDialog(int vi) {
  Visitor &v = vis[vi];
  const VisitorDef &d = VISITORS[v.def];
  memset(&dlg, 0, sizeof(dlg));
  dlg.visitor = (int8_t)vi;
  dlg.portrait = d.portrait;
  if (d.want) learn(d.want);                       // whatever they ask about, you can look up
  if (d.quest && QUESTS[d.quest].item) learn(QUESTS[d.quest].item);
  snprintf(dlg.name, sizeof(dlg.name), "%s, %s", d.name, d.title);
  panel = P_DIALOG;
  wiz.flip = false;
  if (d.kind == VK_BUYER) {
    if (v.carry) {
      int price = ITEMS[v.carry].value + d.pay;
      if (s.research[RS_LANTERNS]) price += price / 10;
      snprintf(dlg.text, sizeof(dlg.text), "%s I'll take the %s, if you'll part with it. %d gold?", d.hello, ITEMS[v.carry].name, price);
      dlg.showItem = v.carry; dlg.showN = 1;
      setOpt(dlg, "Sell", DA_SELL);
      setOpt(dlg, "Haggle", DA_NEXT);
      setOpt(dlg, "Not for sale", DA_REFUSE);
    } else if (d.want && have(d.want)) {
      int price = ITEMS[d.want].value + d.pay;
      snprintf(dlg.text, sizeof(dlg.text), "%s Your shelves are bare. A %s from under the counter, perhaps? %d gold.", d.hello, ITEMS[d.want].name, price);
      dlg.showItem = d.want; dlg.showN = 1;
      setOpt(dlg, "Sell one", DA_GIVE);
      setOpt(dlg, "Sorry", DA_SORRY);
    } else {
      snprintf(dlg.text, sizeof(dlg.text), "%s Nothing on your shelves for me today.", d.hello);
      setOpt(dlg, "Come again", DA_SORRY);
    }
  } else if (d.kind == VK_REQUEST) {
    int price = ITEMS[d.want].value * d.wantN + d.pay;
    snprintf(dlg.text, sizeof(dlg.text), "%s %s (%d gold)", d.hello, d.ask, price);
    dlg.showItem = d.want; dlg.showN = d.wantN;
    char b[28]; snprintf(b, sizeof(b), "Give %d", d.wantN);
    setOpt(dlg, b, DA_GIVE, have(d.want) >= d.wantN);
    setOpt(dlg, "Sorry", DA_SORRY);
  } else {
    int q = d.quest;
    const QuestDef &qd = QUESTS[q];
    QuestState &st = s.quests[q];
    if (d.kind == VK_SPECIAL) {
      snprintf(dlg.text, sizeof(dlg.text), "%s %s", d.hello, qd.offer);
      if (q == 3) { setOpt(dlg, "Buy (30g)", DA_BUY_SEEDS, s.gold >= 30); setOpt(dlg, "No thanks", DA_DECLINE); }
      else if (q == 10) { setOpt(dlg, "Light them (80g)", DA_BUY_LANTERNS, s.gold >= 80); setOpt(dlg, "Not now", DA_DECLINE); }
      else if (q == 7) { setOpt(dlg, "Take the letter", DA_LETTER); }
      else setOpt(dlg, "Goodbye", DA_DECLINE);
    } else if (st.state == 0) {
      snprintf(dlg.text, sizeof(dlg.text), "%s %s", d.hello, qd.offer);
      dlg.showItem = qd.item; dlg.showN = qd.count;
      setOpt(dlg, "Accept", DA_ACCEPT);
      setOpt(dlg, "Decline", DA_DECLINE);
    } else {
      int left = st.due - s.day;
      snprintf(dlg.text, sizeof(dlg.text), "Have you brought the %d %s? %d day%s left.", qd.count, ITEMS[qd.item].name, left < 0 ? 0 : left, left == 1 ? "" : "s");
      dlg.showItem = qd.item; dlg.showN = qd.count;
      char b[28]; snprintf(b, sizeof(b), "Hand over %d", qd.count);
      bool ok = have(qd.item) >= qd.count;
      if (q == 11) ok = ok && have(IT_FIRETONIC) >= 1;
      setOpt(dlg, b, DA_HANDOVER, ok);
      setOpt(dlg, "Not yet", DA_NOTYET);
    }
  }
}

static void leave(Game &g, Visitor &v, bool happy) {
  v.happy = happy;
  v.state = VS_LEAVE;
  v.w.go(g.maps[MAP_SHOP], SHOP_DOOR.x, SHOP_DOOR.y - 4);
}

void Game::dialogAction(int act) {
  if (dlg.visitor < 0) { panel = P_NONE; return; }
  Visitor &v = vis[dlg.visitor];
  const VisitorDef &d = VISITORS[v.def];
  auto closeWith = [&](const char *line, bool happy) {
    // one last line, then they go
    snprintf(dlg.text, sizeof(dlg.text), "%s", line);
    dlg.nOpt = 0;
    setOpt(dlg, "Goodbye", DA_CLOSE);
    dlg.showItem = 0;
    leave(*this, v, happy);
  };
  switch (act) {
    case DA_CLOSE: panel = P_NONE; dlg.visitor = -1; break;
    case DA_SELL: case DA_NEXT: {
      int price = ITEMS[v.carry].value + d.pay;
      if (s.research[RS_LANTERNS]) price += price / 10;
      if (act == DA_NEXT) {
        // haggling: stranger folk have deeper pockets and shorter tempers
        if (rng.chance(0.55f)) {
          price = price * 3 / 2;
          addGold(price); s.served++; addRenown(1 + d.tier);
          plat::sound(SND_COIN);
          char b[240]; snprintf(b, sizeof(b), "Robbery. Fine, %d. %s", price, d.thanks);
          closeWith(b, true);
        } else {
          s.shelves[v.shelf >= 0 ? v.shelf : 0].item = v.carry;
          s.shelves[v.shelf >= 0 ? v.shelf : 0].count++;
          v.carry = 0;
          plat::sound(SND_FAIL);
          closeWith("At that price I'll go without. Good day.", false);
        }
        break;
      }
      addGold(price); s.served++; addRenown(2 + d.tier);
      plat::sound(SND_COIN);
      addFx(FX_TEXT, v.w.x, v.w.y - 40, ui::GOLD, "+gold");
      v.carry = 0;
      closeWith(d.thanks, true);
      break;
    }
    case DA_REFUSE:
      if (v.carry) { int sh = v.shelf >= 0 ? v.shelf : 0; s.shelves[sh].item = v.carry; s.shelves[sh].count++; v.carry = 0; }
      closeWith(d.sorry, false);
      break;
    case DA_GIVE: {
      int item = d.want, n = d.kind == VK_REQUEST ? d.wantN : 1;
      if (!takeItem(item, n)) { plat::sound(SND_FAIL); break; }
      int price = ITEMS[item].value * n + d.pay;
      addGold(price); s.served++; addRenown(3 + d.tier * 2);
      plat::sound(SND_COIN);
      closeWith(d.thanks, true);
      break;
    }
    case DA_SORRY: closeWith(d.sorry[0] ? d.sorry : "Another time, then.", false); break;
    case DA_ACCEPT: {
      int q = d.quest;
      s.quests[q].state = 1; s.quests[q].giver = v.def;
      s.quests[q].due = (uint16_t)(s.day + QUESTS[q].days);
      plat::sound(SND_LEVEL);
      char b[48]; snprintf(b, sizeof(b), "Quest: %s", QUESTS[q].title);
      toast(b);
      closeWith("Good. I'll come back for it.", true);
      break;
    }
    case DA_DECLINE: closeWith("Suit yourself.", false); break;
    case DA_NOTYET: closeWith("Then I'll come back. Don't make me come back twice.", false); break;
    case DA_HANDOVER: {
      int q = d.quest;
      const QuestDef &qd = QUESTS[q];
      takeItem(qd.item, qd.count);
      if (q == 11) takeItem(IT_FIRETONIC, 1);
      s.quests[q].state = 2;
      addGold(qd.gold); addRenown(qd.renown);
      switch (qd.reward) {
        case QR_RECIPE: { int r = recipeFor(qd.rewardArg); if (r >= 0) s.recipesKnown |= 1u << r; break; }
        case QR_PLOTS: s.nPlots = (uint8_t)clampi(s.nPlots + qd.rewardArg, 0, MAX_PLOTS); break;
        case QR_SHELF: s.nShelves = (uint8_t)clampi(s.nShelves + 1, 0, 6); break;
        case QR_SPELL: s.spells |= 1 << qd.rewardArg; break;
        case QR_KEEP: s.research[RS_WALLS] = 1; break;
        default: break;
      }
      if (q == 5) s.research[RS_DEEPWOOD] = 1;
      if (q == 6) s.research[RS_CAULDRON] = 1;
      plat::sound(SND_LEVEL);
      char b[48]; snprintf(b, sizeof(b), "Quest complete: %s", qd.title);
      say(b);
      closeWith(qd.done, true);
      float wx = wiz.x, wy = wiz.y;
      rebuildMaps();
      wiz.x = wx; wiz.y = wy;
      break;
    }
    case DA_BUY_SEEDS: {
      addGold(-30);
      static const uint8_t RARE[] = {IT_SEED_MOON, IT_SEED_NIGHT, IT_SEED_GLOW, IT_SEED_FIRE, IT_SEED_PUMPKIN};
      for (int k = 0; k < 5; k++) addItem(RARE[rng.range(0, 4)], 1, true);
      toast("+5 rare seeds", SPR_I_SEED_MOONWORT);
      plat::sound(SND_COIN);
      closeWith(QUESTS[3].done, true);
      break;
    }
    case DA_BUY_LANTERNS: {
      addGold(-80);
      s.research[RS_LANTERNS] = 1; s.quests[10].state = 2;
      float wx = wiz.x, wy = wiz.y;
      rebuildMaps();
      wiz.x = wx; wiz.y = wy;
      plat::sound(SND_COIN);
      closeWith(QUESTS[10].done, true);
      break;
    }
    case DA_LETTER:
      addItem(IT_LETTER, 1);
      s.quests[7].state = 2;
      s.letterSeen = 1;
      closeWith(QUESTS[7].offer, true);
      break;
    default: panel = P_NONE; break;
  }
}
