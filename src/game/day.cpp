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
      if (!nodeReadyNow(o)) {
        char b[48]; int d = nodeDaysLeft(o);
        snprintf(b, sizeof(b), "Picked clean. Back in %d day%s.", d, d > 1 ? "s" : "");
        toast(b);
        return;
      }
      int k = objNode(o);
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
        int n = c.yieldN + (rng.chance(0.3f) ? 1 : 0) + (s.research[RS_STILLROOM] ? 1 : 0);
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
      // the tower's stairs: arrive at the foot of the stairs down (coming up), or the stairs up (coming down)
      if (inTower(cur) && inTower(o.a) && o.a != MAP_GROUNDS) {
        bool up = towerFloor(o.a) > towerFloor(cur);
        if (up) enterMap(o.a, STAIRS_DOWN_FOOT.x + 8, STAIRS_DOWN_FOOT.y + 4);
        else enterMap(o.a, STAIRS_UP_FOOT.x - 8, STAIRS_UP_FOOT.y + 4);
        break;
      }
      if (o.a == MAP_GROUNDS && cur == MAP_SHOP) enterMap(MAP_GROUNDS, GROUNDS_FROM_SHOP.x, GROUNDS_FROM_SHOP.y);
      else if (o.a == MAP_GROUNDS && cur == MAP_AWAY) leaveAway(false);
      else if (o.a == MAP_GROUNDS) enterMap(MAP_GROUNDS, GROUNDS_FROM_FOREST.x, GROUNDS_FROM_FOREST.y);
      else if (o.a == MAP_AWAY) roadEnd(o.b);
      else if (o.a == MAP_FOREST) enterMap(MAP_FOREST, FOREST_ENTRY.x - 24, FOREST_ENTRY.y);
      break;
    case OK_SHELF: panel = P_SHELF; panelArg = (uint8_t)o.a; scroll = 0; break;
    case OK_CAULDRON: useStation(ST_CAULDRON); break;
    case OK_STATION: useStation(o.a); break;
    case OK_PROP:
      switch (o.a) {
        case PA_JOURNAL: panel = P_JOURNAL; tab = 0; scroll = 0; sel = -1; break;
        case PA_QUESTS: panel = P_JOURNAL; tab = 1; scroll = 0; sel = -1; break;
        case PA_NIGHT: panel = P_JOURNAL; tab = 4; scroll = 0; sel = -1; break;
        case PA_KEEPSAKES: {
          static char b[240]; int n = snprintf(b, sizeof(b), "On the shelf:"), k = 0;
          for (int i = 1; i < IT_COUNT; i++) if (ITEMS[i].cat == CAT_KEEP && s.inv[i]) n += snprintf(b + n, sizeof(b) - n, "%s %s", k++ ? "," : "", ITEMS[i].name);
          if (!k) snprintf(b, sizeof(b), "An empty shelf, for now. Things worth keeping have a way of turning up in this job.");
          else snprintf(b + n, sizeof(b) - n, ".");
          mutter(b);
          break;
        }
        case PA_ORRERY:
          mutter(s.research[RS_ORRERY] ? "The rings turn by themselves now, keeping time with the sky. Spells come cheaper with it watching."
                                       : "Wyvil's armillary. The rings are seized. 'The Orrery' in the bookcase would set it turning, once I'm far enough along.");
          break;
        case PA_SPIRE:
          if (s.research[RS_SPIRE]) { panel = P_SPIRE; scroll = 0; break; }
          if (s.level + 1 >= RESEARCH[RS_SPIRE].minLevel) { mutter("The focus at the top of the tower, cold and dark. Wyvil's notes call it the spire, and say 'The Spire' in the bookcase will wake it. Then the tower itself fights."); break; }
          mutter("The focus at the top of the tower, cold and dark. Wyvil's notes say the tower was built round it, like a lightning rod. I don't know how to wake it yet.");
          break;
        case PA_HEARTH:
          mutter(s.research[RS_FAMILIAR] ? "The fire's in, and the cat's taken the warm spot. As usual." : "A good fire. The one room in the tower where nothing needs doing.");
          break;
      }
      break;
      break;
    case OK_BED:
      if (s.minute < 12 * 60) toast("Too early for bed. The cauldron's still warm.");
      else openConfirm("Rest until nightfall?", 1);
      break;
    case OK_BOOKCASE: panel = P_RESEARCH; scroll = 0; sel = -1; break;
    case OK_WELL: {
      int n = 0;
      for (int i = 0; i < s.nPlots; i++) if (s.plots[i].crop != 255 && !s.plots[i].watered) { s.plots[i].watered = 1; n++; }
      if (n) { char b[48]; snprintf(b, sizeof(b), "Watered %d plot%s from the well.", n, n > 1 ? "s" : ""); toast(b); advanceClock(10); plat::sound(SND_PLANT); }
      else toast("The garden's had its fill of water today.");
      break;
    }
    case OK_PORTAL: {
      if (night) { toast("The arch is open. They come through here."); break; }
      awayInit();
      const char *why = nullptr;
      if (realmUnlockedFor(&why)) {
        if (s.away.realmDay == s.day && s.day != 0) toast("The way is closed until tomorrow.");
        else { panel = P_REALM; scroll = 0; }
      } else if (why) toast(why);
      else if (s.away.opening) toast("Tonight, then. Ward everything you can.");
      else openConfirm("Open the way? Tonight everything comes through at once. It costs your Black Mirror.", 3);
      break;
    }
    case OK_NPC: talkHermit(); break;
    case OK_RIFT:
      if (realmBoss >= 0 && en[realmBoss].alive) {
        char b[56]; snprintf(b, sizeof(b), "Sealed while %s stands.", ENEMIES[en[realmBoss].def].name); toast(b);
      } else enterAway(AW_REALM, realmDepth + 1);
      break;
    case OK_CACHE:
      if (o.a) { toast("Empty. You've been through it."); break; }
      {
        // what the realm leaves lying about, richer the deeper you are
        static const uint8_t POOL[] = {IT_NIGHTGLASS, IT_AMETHYST, IT_MOONSTONE, IT_EYE, IT_WING, IT_HORN, IT_ELFSHOT, IT_STARSTONE, IT_RUBY, IT_NIGHTHEART,
                                       IT_STARCAP, IT_STARCAP, IT_EMERALD, IT_CARBUNCLE, IT_GOLDENBOUGH};
        static const uint8_t MIND[] = {1, 1, 1, 3, 3, 4, 4, 8, 10, 15, 1, 3, 10, 12, 12};
        const int NPOOL = sizeof(POOL);
        // what people have lost turns up here too, and somebody always comes asking
        static const uint8_t LOST[] = {IT_CORNDOLLY, IT_HOURSBOOK, IT_BRASSKEY, IT_OLDMAP, IT_ASTROLABE, IT_SPYGLASS, IT_HAZELROD, IT_COLOURS, IT_ARMILLARY};
        float lens = s.research[RS_NIGHTLENS] ? 1.25f : 1.0f;
        bool lostProp = s.research[RS_LOSTFOUND];
        int n = 2 + (realmDepth >= 10 ? 1 : 0) + (rng.chance(0.25f * lens) ? 1 : 0) + (lostProp ? 1 : 0);
        for (int k = 0; k < n; k++) {
          int it = IT_NIGHTGLASS;
          if (realmDepth >= 3 && rng.chance(lostProp ? 0.36f : 0.18f)) it = LOST[rng.range(0, (int)sizeof(LOST) - 1)];
          else for (int t = 0; t < 20; t++) {
            int q = rng.range(0, NPOOL - 1);
            if (MIND[q] > realmDepth || (POOL[q] == IT_NIGHTHEART && !rng.chance(0.15f)) || (POOL[q] == IT_GOLDENBOUGH && !rng.chance(0.3f))) continue;
            it = POOL[q]; break;
          }
          learn(it);
          for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = o.x - 12 + k * 8; p.y = o.y + 6; p.item = (uint8_t)it; p.n = 1; p.t = 0; break; }
        }
        for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = o.x + 10; p.y = o.y + 8; p.gold = (int16_t)(10 + realmDepth * 4); p.t = 0; break; }
        o.a = 1; o.sprite = SPR_W_CHEST_WOOD_B;
        plat::sound(SND_COIN);
      }
      break;
    case OK_GLIMMER: {
      AwayState &a = s.away;
      for (int k = 0; k < 6; k++) if (a.glimItem[k] && a.glimN[k]) { s.inv[a.glimItem[k]] += a.glimN[k]; nightLoot[a.glimItem[k]] += a.glimN[k]; learn(a.glimItem[k]); }
      addGold(a.glimGold); nightGold += a.glimGold;
      a.glimDepth = 0; a.glimGold = 0; memset(a.glimItem, 0, sizeof(a.glimItem)); memset(a.glimN, 0, sizeof(a.glimN));
      o.hidden = true;
      say("You take back what you lost");
      plat::sound(SND_LEVEL);
      break;
    }
    case OK_WAYSTONE: toast("A waystone. You can begin your next trip here."); break;
    case OK_BRAMBLE:
      toast(o.a == 1 ? "Briars, thick as a wall. The Briar Path is in your books." :
            o.a == 2 ? "Crystal grown shut. The Crystal Road is in your books." :
                       "Dead wood and fallen stones. The Barrow Road is in your books.");
      break;
    case OK_SIGN: toast("Remedies, charms, curiosities. Knock twice."); break;
    case OK_LOG: {
      LogState &L = s.logs[o.a];
      if (L.crop != 255 && s.day >= L.readyDay) {
        const LogCrop &c = LOG_CROPS[L.crop];
        int n = 2 + (rng.chance(0.4f) ? 1 : 0) + (s.research[RS_CELLAR] ? 1 : 0);
        addItem(c.item, n);
        L.readyDay = (uint16_t)(s.day + c.days);   // the log keeps fruiting
        plat::sound(SND_PICK);
        addFx(FX_SPARK, o.x, o.y - 12, 0xFFE0);
        advanceClock(5);
      } else {
        panel = P_LOG; panelArg = (uint8_t)o.a; scroll = 0;
      }
      break;
    }
    case OK_MARKET: panel = P_MARKET; scroll = 0; sel = -1; break;
    case OK_GREENHOUSE:
      if (s.greenhouseDay >= s.day) { toast("The seedlings need another day under glass."); break; }
      {
        // a few seedlings ready each morning: better ones as your renown grows
        static const uint8_t SEEDS[] = {IT_SEED_SAGE, IT_SEED_PUMPKIN, IT_SEED_MOON, IT_SEED_NIGHT, IT_SEED_GLOW, IT_SEED_FIRE,
                                        IT_SEED_WOLF, IT_SEED_HELL};
        // the barrow seeds once the downs are open
        int top = s.research[RS_BARROW] ? 7 : clampi(1 + s.level / 2, 1, 5);
        int n = 1 + (s.level >= 3) + (rng.chance(0.4f) ? 1 : 0);
        for (int k = 0; k < n; k++) addItem(SEEDS[rng.range(0, top)], 1);
        // 0.7: and a still-room herb, once you're far enough along to want it
        static const uint8_t HERBS[] = {IT_SEED_MUGWORT, IT_SEED_WORMWOOD, IT_SEED_POPPY, IT_SEED_HENBANE};
        static const uint8_t HERBL[] = {2, 6, 8, 9};
        int h = rng.range(0, 3);
        if (HERBL[h] <= s.level && rng.chance(0.5f)) addItem(HERBS[h], 1);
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
  const NodeDef &n = NODES[objNode(o)];
  int cnt = rng.range(n.nMin, n.nMax);
  if (s.research[RS_DEEPWOOD] && rng.chance(0.15f)) cnt++;
  addItem(n.item, cnt);
  if (n.extra && rng.chance(n.extraChance)) addItem(n.extra, 1);
  if (n.extra2 && rng.chance(n.extra2Chance)) { addItem(n.extra2, 1); learn(n.extra2); }
  nodeUsed(o, n.regrow);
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

// ------------------------------------------------------------------ the lab's stations
static const char *STATION_NAME[ST_COUNT] = {"the cauldron", "the workbench", "the still", "the athanor"};
static const char *const STATION_LOCKED[ST_COUNT] = {
  "", "",
  "Wyvil's old still, under a dust sheet. 'The Twin Retort' in the bookcase downstairs would tell me how to set it going again.",
  "The athanor: a tower furnace for the slow fire. Cold for forty years. 'The Athanor' in the bookcase would tell me how to light it."};

bool Game::stationOpen(int st) const {
  if (st == ST_STILL) return s.research[RS_CAULDRON];
  if (st == ST_ATHANOR) return s.research[RS_FURNACE];
  return true;
}
int Game::stationItem(int st) const {
  if (st == ST_CAULDRON) return s.brewItem;
  if (st == ST_STILL || st == ST_ATHANOR) return s.away.slotItem[st - ST_STILL];
  return 0;
}
bool Game::stationReady(int st) const {
  if (st == ST_CAULDRON) return brewReady();
  if (st != ST_STILL && st != ST_ATHANOR) return false;
  int k = st - ST_STILL;
  if (!s.away.slotItem[k]) return false;
  uint8_t gone = (uint8_t)((uint8_t)s.day - s.away.slotDay8[k]);   // days since it was due to finish
  return (gone > 0 && gone < 128) || (gone == 0 && s.minute >= s.away.slotMin[k]);
}
int Game::stationMinutesLeft(int st) const {
  if (st == ST_CAULDRON) return (int)((s.brewDay - s.day) * (NIGHT_START - DAY_START) + s.brewMin - s.minute) + 1;
  int k = st - ST_STILL;
  int days = (int8_t)(s.away.slotDay8[k] - (uint8_t)s.day);
  return days * (NIGHT_START - DAY_START) + s.away.slotMin[k] - (int)s.minute + 1;
}
// what comes out: the recipe's count, one more with the slow fire banked
static int outCount(const Game &g, int item) {
  for (int r = 0; r < RECIPE_COUNT; r++) if (RECIPES[r].out == item) return RECIPES[r].outN + (g.s.research[RS_ATHANOR] ? 1 : 0);
  return 1;
}
void Game::stationTake(int st) {
  int it = stationItem(st);
  int n = st == ST_CAULDRON ? s.brewCount : outCount(*this, it);
  addItem(it, n);
  addFx(FX_SPARK, wiz.x, wiz.y - 40, 0xF81F);
  plat::sound(SND_PICK);
  if (st == ST_CAULDRON) { s.brewItem = 0; s.brewCount = 0; }
  else s.away.slotItem[st - ST_STILL] = 0;
}
void Game::useStation(int st) {
  if (!stationOpen(st)) { mutter(STATION_LOCKED[st]); return; }
  if (stationItem(st)) {
    if (stationReady(st)) stationTake(st);
    else {
      char b[56]; snprintf(b, sizeof(b), "%s: %d min left.", ITEMS[stationItem(st)].name, stationMinutesLeft(st));
      toast(b, ITEMS[stationItem(st)].sprite);
    }
    return;
  }
  panel = P_BREW; panelArg = (uint8_t)st; tab = 0; scroll = 0; sel = -1; nMix = 0;
}
void Game::mutter(const char *text) {
  memset(&dlg, 0, sizeof(dlg));
  dlg.visitor = -1;
  dlg.portrait = SPR_PT_WIZARD;
  snprintf(dlg.name, sizeof(dlg.name), "(to himself)");
  snprintf(dlg.text, sizeof(dlg.text), "%s", text);
  dlg.nOpt = 1; snprintf(dlg.opt[0], sizeof(dlg.opt[0]), "Right."); dlg.act[0] = DA_CLOSE; dlg.optOk[0] = true;
  panel = P_DIALOG;
}

void Game::startBrew(int r) {
  const Recipe &rc = RECIPES[r];
  int st = rc.station;
  if (!stationOpen(st)) { mutter(STATION_LOCKED[st]); return; }
  if (stationItem(st)) { char b[48]; snprintf(b, sizeof(b), "Something's already in %s.", STATION_NAME[st]); toast(b); return; }
  for (int k = 0; k < 3; k++) if (rc.in[k] && have(rc.in[k]) < rc.inN[k]) { toast("Something's missing from the bench."); plat::sound(SND_FAIL); return; }
  for (int k = 0; k < 3; k++) if (rc.in[k]) takeItem(rc.in[k], rc.inN[k]);
  if (st == ST_BENCH) {
    // made by hand at the bench: no waiting on a fire, but it takes the wizard's own time
    addItem(rc.out, rc.outN);
    plat::sound(SND_PICK);
    char b[48]; snprintf(b, sizeof(b), "Made %s.", ITEMS[rc.out].name);
    toast(b, ITEMS[rc.out].sprite);
    panel = P_NONE;
    advanceClock(rc.minutes * 0.5f);
    return;
  }
  float dur = rc.minutes * (s.research[RS_CAULDRON] ? 0.5f : 1.0f);
  float fin = s.minute + dur;
  int day = s.day;
  if (fin >= NIGHT_START) { day++; fin = DAY_START + (fin - NIGHT_START); }
  if (st == ST_CAULDRON) {
    s.brewItem = rc.out; s.brewCount = (uint8_t)(rc.outN + (s.research[RS_ATHANOR] ? 1 : 0));
    s.brewDay = (uint16_t)day; s.brewMin = fin;
  } else {
    int k = st - ST_STILL;
    s.away.slotItem[k] = rc.out; s.away.slotDay8[k] = (uint8_t)day; s.away.slotMin[k] = (uint16_t)fin;
  }
  plat::sound(SND_BREW);
  static const char *VERB[ST_COUNT] = {"Brewing", "", "Distilling", "In the athanor:"};
  char b[48]; snprintf(b, sizeof(b), "%s %s...", VERB[st], ITEMS[rc.out].name);
  toast(b, ITEMS[rc.out].sprite);
  advanceClock(5);
  panel = P_NONE;
}

void Game::collectBrew() { stationTake(ST_CAULDRON); }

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
    toast("It fizzles and sulks. Beyond you, for now.");
    found = -2;
  }
  if (found >= 0) {
    bool isNew = !knowsRecipe(found);
    learnRecipe(found);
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
    int here = panelArg < ST_COUNT ? panelArg : ST_CAULDRON;
    if (rc.station != here) {
      char b[150];
      snprintf(b, sizeof(b), "%s%s isn't a thing for %s. It wants %s.%s", isNew ? "Got it! But " : "", ITEMS[rc.out].name,
               STATION_NAME[here], STATION_NAME[rc.station], stationOpen(rc.station) ? "" : " Which I haven't got going yet.");
      mutter(b);
    } else if (enough) startBrew(found);
    else { toast("Written in the book. Gather enough to make it."); panel = P_NONE; }
    nMix = 0;
    return found;
  }
  // sludge
  for (int i = 0; i < nMix; i++) takeItem(mix[i], 1);
  {
    int here = panelArg < ST_COUNT ? panelArg : ST_CAULDRON;
    float fin = fminf(s.minute + 10, NIGHT_START - 1);
    if (here == ST_STILL || here == ST_ATHANOR) {
      int k = here - ST_STILL; s.away.slotItem[k] = IT_SLUDGE; s.away.slotDay8[k] = (uint8_t)s.day; s.away.slotMin[k] = (uint16_t)fin;
    } else if (here == ST_CAULDRON) { s.brewItem = IT_SLUDGE; s.brewCount = 1; s.brewDay = s.day; s.brewMin = fin; }
    else addItem(IT_SLUDGE, 1);   // a botched job at the bench
  }
  toast("It blackens. Caput mortuum: the dead head.");
  // but a failed brew still teaches something: anything in the pot that belongs in a brew you've
  // heard of (and could make now) gets marked in the grimoire, and the best lead is told
  int best = -1, bestNew = 0, bestHits = 0, bestK = -1;
  for (int r = 0; r < RECIPE_COUNT; r++) {
    const Recipe &rc = RECIPES[r];
    if (knowsRecipe(r) || rc.minLevel > s.level + 1 || !knows(rc.out)) continue;
    int hits = 0, fresh = 0, firstNew = -1;
    for (int k = 0; k < 3; k++) {
      if (!rc.in[k] || !cnt[rc.in[k]]) continue;
      hits++;
      if (!hasClue(r, k)) { fresh++; if (firstNew < 0) firstNew = k; s.clues[r] |= 1 << k; }
    }
    if (hits && (fresh > bestNew || (fresh == bestNew && hits > bestHits))) { best = r; bestNew = fresh; bestHits = hits; bestK = firstNew; }
  }
  if (best >= 0) {
    const Recipe &rc = RECIPES[best];
    int need = 0; for (int k = 0; k < 3; k++) if (rc.in[k]) need++;
    char b[48];
    if (bestHits == need) snprintf(b, sizeof(b), "Too much in the pot for %s.", ITEMS[rc.out].name);
    else if (bestNew) snprintf(b, sizeof(b), "%s goes in %s.", ITEMS[rc.in[bestK]].name, ITEMS[rc.out].name);
    else snprintf(b, sizeof(b), "Partly right for %s.", ITEMS[rc.out].name);
    toast(b, ITEMS[bestNew ? rc.in[bestK] : rc.out].sprite);
  }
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
// what a study costs now: the repeatable ones cost more each rank
int Game::researchGold(int r) const {
  const ResearchDef &d = RESEARCH[r];
  if (!researchRepeats(r)) return d.gold;
  return d.gold * (s.research[r] + 1);
}
int Game::researchItemN(int r) const {
  const ResearchDef &d = RESEARCH[r];
  if (!researchRepeats(r)) return d.itemN;
  return clampi(d.itemN * (1 + s.research[r] / 2), 1, 12);
}
bool Game::researchOpen(int r) const {
  const ResearchDef &d = RESEARCH[r];
  if (!researchRepeats(r) ? s.research[r] != 0 : s.research[r] >= RS_MAX_RANK) return false;
  if (s.level < d.minLevel) return false;
  return d.needs == 255 || s.research[d.needs];
}
float Game::priceMul() const {
  return 1.0f + (s.research[RS_LANTERNS] ? 0.10f : 0) + s.research[RS_R_NAME] * 0.04f;
}

void Game::study(int r) {
  const ResearchDef &d = RESEARCH[r];
  int gold = researchGold(r), n = researchItemN(r);
  if (!researchOpen(r) || s.gold < (uint32_t)gold || have(d.item) < n) return;
  addGold(-gold);
  takeItem(d.item, n);
  s.research[r]++;
  plat::sound(SND_LEVEL);
  char b[48];
  if (researchRepeats(r)) snprintf(b, sizeof(b), "%s: rank %d", d.name, s.research[r]);
  else snprintf(b, sizeof(b), "Learned: %s", d.name);
  say(b);
  switch (r) {
    case RS_PLOTS: case RS_WALLGARDEN:
      s.nPlots = (uint8_t)clampi(s.nPlots + 3, 0, MAX_PLOTS);
      for (int i = 0; i < MAX_PLOTS; i++) if (i >= 3 && s.plots[i].crop == 0 && s.plots[i].days == 0 && !s.plots[i].watered) s.plots[i].crop = 255;
      break;
    case RS_SHELVES: s.nShelves = (uint8_t)clampi(s.nShelves + 2, 0, 6); break;
    case RS_FIREBALL: s.spells |= 1 << SP_FIREBALL; break;
    case RS_FROST: s.spells |= 1 << SP_FROST; break;
    case RS_LIGHTNING: s.spells |= 1 << SP_LIGHTNING; break;
    case RS_FAMILIAR: s.spells |= 1 << SP_FAMILIAR; break;
    case RS_LOGS: case RS_CELLAR:
      for (int i = 0; i < MAX_LOGS; i++) if (s.logs[i].crop == 0 && s.logs[i].readyDay == 0) s.logs[i].crop = 255;
      break;
    case RS_BARROW: toast("The way west is open. Mind the old ones."); break;
    default: break;
  }
  addRenown(researchRepeats(r) ? 4 : 10);
  float wx = wiz.x, wy = wiz.y;
  rebuildMaps();
  wiz.x = wx; wiz.y = wy;
  saveGame();
}

// ------------------------------------------------------------------ visitors
// the fetch: a double of the wizard that minds the counter for three hours, once a day
void Game::sendFetch() {
  if (!s.research[RS_FETCH] || s.away.fetchDay == s.day + 1 || night) return;
  s.away.fetchDay = (uint16_t)(s.day + 1);
  fetchOn = (uint16_t)(s.day + 1); fetchUntil = s.minute + 180; fetchWarned = false;
  addFx(FX_RING, SHOP_SERVE.x, SHOP_SERVE.y - 14, 0x780F, nullptr, 0.8f);
  say("Your fetch takes the counter");
  plat::sound(SND_SPELL);
}
// the portal's feats: the six great creatures, a black mirror, the Opening Night
int Game::portalFeats() const {
  if (s.away.realmOpen) return 8;
  int n = 0; for (int k = 0; k < 6; k++) n += (s.away.bossesBeaten >> k) & 1;
  if (have(IT_MIRROR)) n++;
  return n;
}

int Game::waitingCount() const {
  int n = 0;
  for (auto &v : vis) if (v.active && (v.state == VS_WAIT || v.state == VS_QUEUE)) n++;
  return n;
}

void Game::questCheckDue() {
  if (s.away.jobState == 1 && s.day > s.away.jobDue) { s.away.jobState = 0; toast("Ambrose's errand lapsed. He'll find another."); }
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
        int q = questOf(v);
        if (s.level < QUESTS[q].minLevel) continue;
        uint8_t st = s.quests[q].state;
        if (st == 0 || st == 1 || (st == 3 && QUESTS[q].retry)) pick = v;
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
    t = clampi(t, 0, 7);
    for (int k = 0; k < 60 && pick < 0; k++) {
      int v = rng.range(0, VISITOR_COUNT - 1);
      const VisitorDef &d = VISITORS[v];
      if (d.tier != t && k < 40) continue;
      if (d.tier > maxT || visitorBusy(*this, v)) continue;
      if (d.kind != VK_BUYER && d.kind != VK_REQUEST) continue;
      // folk asking after lost things wait until the portal is half earned, so the realm isn't far off
      if (d.want >= IT_CORNDOLLY && d.want <= IT_ARMILLARY && portalFeats() < 4) continue;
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
  v.patience = (70 + rng.range(0, 30)) * (s.research[RS_HALCYON] ? 1.4f : 1.0f);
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
  bool fetch = fetchActive();
  if (fetchOn == s.day + 1 && !fetch && !fetchWarned && !night) {
    fetchWarned = true;
    toast("Your fetch has faded. The queue will start getting restless.");
  }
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
        if (!fetch) v.timer -= dt;   // with the fetch at the counter, nobody minds waiting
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
        if (fetch) break;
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
  int dq = d.kind == VK_QUEST ? questOf(v.def) : d.quest;
  if (dq && QUESTS[dq].item) learn(QUESTS[dq].item);
  snprintf(dlg.name, sizeof(dlg.name), "%s, %s", d.name, d.title);
  panel = P_DIALOG;
  wiz.flip = false;
  if (d.kind == VK_BUYER) {
    if (v.carry) {
      int price = ITEMS[v.carry].value + d.pay;
      price = (int)(price * priceMul() + 0.5f);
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
    int q = dq;
    const QuestDef &qd = QUESTS[q];
    QuestState &st = s.quests[q];
    if (d.kind == VK_SPECIAL) {
      snprintf(dlg.text, sizeof(dlg.text), "%s %s", d.hello, qd.offer);
      if (q == 3) { setOpt(dlg, "Buy (30g)", DA_BUY_SEEDS, s.gold >= 30); setOpt(dlg, "No thanks", DA_DECLINE); }
      else if (q == 10) { setOpt(dlg, "Light them (80g)", DA_BUY_LANTERNS, s.gold >= 80); setOpt(dlg, "Not now", DA_DECLINE); }
      else if (q == 7) { setOpt(dlg, "Take the letter", DA_LETTER); }
      else setOpt(dlg, "Goodbye", DA_DECLINE);
    } else if (st.state == 0 || (st.state == 3 && qd.retry)) {
      if (st.state == 3) snprintf(dlg.text, sizeof(dlg.text), "%s", qd.offer);   // a second try: straight to it
      else snprintf(dlg.text, sizeof(dlg.text), "%s %s", d.hello, qd.offer);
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
  if (dlg.visitor <= -2) { npcAction(act); return; }   // the hermit, the ferryman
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
      price = (int)(price * priceMul() + 0.5f);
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
      int q = d.kind == VK_QUEST ? questOf(v.def) : d.quest;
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
      int q = d.kind == VK_QUEST ? questOf(v.def) : d.quest;
      const QuestDef &qd = QUESTS[q];
      takeItem(qd.item, qd.count);
      if (q == 11) takeItem(IT_FIRETONIC, 1);
      s.quests[q].state = 2;
      addGold(qd.gold); addRenown(qd.renown);
      switch (qd.reward) {
        case QR_RECIPE: { int r = recipeFor(qd.rewardArg); if (r >= 0) learnRecipe(r); break; }
        case QR_PLOTS: s.nPlots = (uint8_t)clampi(s.nPlots + qd.rewardArg, 0, MAX_PLOTS); break;
        case QR_SHELF: s.nShelves = (uint8_t)clampi(s.nShelves + 1, 0, 6); break;
        case QR_SPELL: s.spells |= 1 << qd.rewardArg; break;
        case QR_KEEP: s.research[RS_WALLS] = 1; break;
        case QR_ITEM: addItem(qd.rewardArg, 1); learn(qd.rewardArg); break;
        default: break;
      }
      if (qd.item == IT_LASTLAMP) s.away.flags |= 1;   // the lamp burns in the tower window from now on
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

// ------------------------------------------------------------------ the journal's first page
// What to do next, worked out from the state of things and written the way the wizard would
// write it to himself. The most pressing first.
int Game::notesToSelf(char out[][150], int max) {
  int n = 0;
#define ADD(...) do { if (n < max) snprintf(out[n++], 150, __VA_ARGS__); } while (0)
  static const char *WHERE[ST_COUNT] = {"the cauldron", "the bench", "the still", "the athanor"};
  static const int STUDY[ST_COUNT] = {-1, -1, RS_CAULDRON, RS_FURNACE};
  // 1. something finished upstairs
  for (int st = 0; st < ST_COUNT; st++)
    if (stationItem(st) && stationReady(st)) ADD("%s is done in %s, up in the lab.", ITEMS[stationItem(st)].name, WHERE[st]);
  // 2. somebody waiting
  if (cur != MAP_SHOP && !night) for (int i = 0; i < 6; i++) if (vis[i].active && vis[i].state == VS_WAIT) { ADD("Someone's waiting at the counter in the shop."); break; }
  // 3. a recipe I know, for equipment I haven't got going
  for (int st = ST_STILL; st < ST_COUNT; st++) {
    if (stationOpen(st)) continue;
    int known = -1, rs = STUDY[st];
    for (int r = 0; r < RECIPE_COUNT && known < 0; r++) if (RECIPES[r].station == st && knowsRecipe(r)) known = r;
    const ResearchDef &R = RESEARCH[rs];
    if (known >= 0) {
      if (s.level >= R.minLevel)
        ADD("I know how to make %s, but it wants %s, and that's still cold. '%s' in the study's bookcase: %d gold and %d %s.",
            ITEMS[RECIPES[known].out].name, WHERE[st], R.name, R.gold, R.itemN, ITEMS[R.item].name);
      else ADD("%s wants %s, which I can't work yet. Wyvil's notes say I'm not ready (level %d).", ITEMS[RECIPES[known].out].name, WHERE[st], R.minLevel);
    } else if (s.level + 1 >= R.minLevel) {
      ADD(st == ST_STILL ? "There's a still under a dust sheet in the lab. '%s', in the bookcase, would set it going."
                         : "The athanor in the lab has been cold for forty years. '%s', in the bookcase, says how to light it.", R.name);
    }
  }
  // 3b. mushrooms: the wood is stingy with them, the logs aren't
  if (!s.research[RS_LOGS] && s.level >= RESEARCH[RS_LOGS].minLevel)
    ADD("The wood won't give me mushrooms when I want them. 'The Spawn Logs', in the bookcase: logs by the garden that fruit every few days, from any mushroom I rub in.");
  else if (s.research[RS_LOGS]) {
    bool bare = false; for (int i = 0; i < MAX_LOGS; i++) if (s.logs[i].crop == 255 && (i < 3 || s.research[RS_CELLAR])) bare = true;
    if (bare) ADD("There's a bare spawn log by the garden. Rub a mushroom into it and it'll fruit from then on. Hopwick sells some.");
  }
  // 4. errands with a deadline
  int shown = 0;
  for (int q = 1; q < QUEST_COUNT && shown < 2; q++) {
    const QuestState &qs = s.quests[q];
    if (qs.state != 1 || !QUESTS[q].item) continue;
    int left = qs.due - s.day;
    ADD("'%s': %d %s, %d day%s left. I have %d.", QUESTS[q].title, QUESTS[q].count, ITEMS[QUESTS[q].item].name, left, left == 1 ? "" : "s", have(QUESTS[q].item));
    shown++;
  }
  if (s.away.jobState == 1) ADD("Ambrose wants %d %s at the ford by day %d.", s.away.jobCount, ITEMS[s.away.jobItem].name, s.away.jobDue);
  // 5. the portal, once it's in sight
  if (s.level >= 16 && !s.away.realmOpen) {
    int b = 0; for (int k = 0; k < 6; k++) b += (s.away.bossesBeaten >> k) & 1;
    ADD("The portal wants the six great creatures beaten (%d so far), a black mirror (%s), and me at level 20%s.",
        b, have(IT_MIRROR) ? "I have one" : "not yet", s.level >= 20 ? ", which I am" : "");
  }
  // 6. what the next level brings
  for (int r = 0; r < RS_COUNT; r++)
    if (RESEARCH[r].minLevel == s.level + 1 && !s.research[r]) { ADD("At level %d, '%s' turns up in the bookcase. A recipe idea or two as well.", s.level + 1, RESEARCH[r].name); break; }
  // 7. the house rules, for the first days or when there's nothing else to say
  if (s.day <= 2 || n < 2) {
    ADD("Customers come to the counter in the shop. Brewing's done two floors up, in the lab; then stock the shelves.");
    ADD("Brews go in the cauldron. Snares, charms and wards get made by hand at the bench. Anything distilled goes through the still.");
  }
  return n;
#undef ADD
}
