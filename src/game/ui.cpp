// The interface: the top bar, the buttons, and the panels that open over the world.
// Everything is drawn and hit-tested in one pass (a tap is used by the first thing that wants it).
#include "game.h"

static const int PX = 6, PY = 20, PW = 308, PH = 216;   // the standard panel

bool Game::hit(int x, int y, int w, int h) {
  if (!in.tap || tapUsed) return false;
  if (in.x >= x && in.x < x + w && in.y >= y && in.y < y + h) { tapUsed = true; return true; }
  return false;
}

bool Game::btn(int x, int y, int w, int h, const char *label, bool enabled, bool lit) {
  gfx.button(x, y, w, h, label, enabled, lit);
  if (!hit(x, y, w, h)) return false;
  if (!enabled) { plat::sound(SND_FAIL); return false; }
  plat::sound(SND_TAP);
  return true;
}

void Game::itemIcon(int item, int x, int y, int n) {
  if (item <= 0 || item >= IT_COUNT) return;
  gfx.sprBox(ITEMS[item].sprite, x, y, 16, 16);
  if (n >= 0) {
    char b[12]; snprintf(b, sizeof(b), "%d", n);
    gfx.textShadow(x + 16 - gfx.textW(b) + 3, y + 8, b, 0xFFFF);
  }
}

static void coinIcon(int x, int y) { gfx.circle(x + 5, y + 5, 5, 0x8A00); gfx.circle(x + 5, y + 5, 4, ui::GOLD); gfx.fill(x + 4, y + 3, 2, 5, 0xC4A0); }

static void title(const char *t) {
  gfx.panel(PX, PY, PW, PH);
  gfx.fill(PX + 2, PY + 2, PW - 4, 18, ui::PLUM);
  gfx.textShadow(PX + 10, PY + 5, t, ui::GOLD);
}

// a close button in the corner of every panel; true when tapped
static bool closeBox(Game &g) {
  int x = PX + PW - 26, y = PY + 2;
  gfx.fill(x, y, 22, 18, 0x8000);
  gfx.text(x + 8, y + 4, "x", 0xFFFF);
  return g.hit(x - 6, y - 4, 32, 26);
}

void Game::openConfirm(const char *text, uint8_t act) {
  strncpy(confirmText, text, sizeof(confirmText) - 1); confirmText[sizeof(confirmText) - 1] = 0;
  confirmAct = act;
  panel = P_CONFIRM;
}

// ------------------------------------------------------------------ the top bar
void Game::hud() {
  gfx.fillA(0, 0, SCR_W, 18, ui::INK, 200);
  gfx.hline(0, 18, SCR_W, ui::EDGE_D);
  char b[48];
  if (night) {
    gfx.circle(9, 9, 5, 0xE73C); gfx.circle(11, 7, 4, ui::INK);
    snprintf(b, sizeof(b), "Night %d", s.nights + (nightPhase == 2 ? 0 : 1));
    gfx.textShadow(18, 4, b, 0xC69F);
  } else {
    int h = (int)s.minute / 60, mi = (int)s.minute % 60;
    bool dusk = s.minute > 17 * 60;
    gfx.circle(9, 9, 5, dusk ? 0xFC60 : 0xFEA0);
    snprintf(b, sizeof(b), "Day %d  %d:%02d", s.day, h, mi);
    gfx.textShadow(18, 4, b, ui::TEXT);
    // the day's progress toward nightfall
    float f = (s.minute - DAY_START) / (float)(NIGHT_START - DAY_START);
    gfx.fill(18, 15, 70, 2, 0x2104);
    gfx.fill(18, 15, (int)(70 * f), 2, dusk ? 0xFC60 : 0xFEA0);
  }
  coinIcon(104, 4);
  snprintf(b, sizeof(b), "%u", (unsigned)s.gold);
  gfx.textShadow(118, 4, b, ui::GOLD);
  if (night) {
    // essence: the night's building currency
    gfx.fill(164, 4, 3, 10, 0xC41F); gfx.fill(162, 7, 7, 4, 0xC41F); gfx.fill(165, 5, 1, 3, 0xF7BF);
    snprintf(b, sizeof(b), "%d", essence);
    gfx.textShadow(173, 4, b, 0xD45F);
  }
  // renown
  snprintf(b, sizeof(b), "Lv %d", s.level);
  gfx.textShadow(214, 4, b, 0xC69F);
  int a = renownForLevel(s.level), z = renownForLevel(s.level + 1);
  float f = z > a ? (float)(s.renown - a) / (z - a) : 1;
  gfx.fill(246, 7, 66, 6, 0x2104);
  gfx.fill(246, 7, (int)(66 * clampf(f, 0, 1)), 6, 0xB41F);
  gfx.rect(245, 6, 68, 8, ui::EDGE_D);
}

// ------------------------------------------------------------------ the whole interface
void Game::drawUi() {
  gfx.noClip();
  if (panel == P_TITLE) { panelTitle(); return; }
  hud();
  // hardware buttons
  if (in.btnC) {
    if (placing) { placing = 0; }
    else if (panel == P_TOWER) { panel = P_NONE; selDef = -1; }
    else if (spellArmed >= 0) spellArmed = -1;
    else if (panel == P_DIALOG) { /* answer on screen */ }
    else if (panel != P_SUMMARY) panel = P_NONE;
    plat::sound(SND_TAP);
  }
  if (panel == P_NONE && !night) {
    if (in.btnA) { panel = P_BAG; scroll = 0; sel = -1; tab = 0; }
    else if (in.btnB) { panel = P_JOURNAL; scroll = 0; tab = 0; sel = -1; }
  }
  if (night && panel == P_NONE) {
    if (in.btnA) barMode ^= 1;
    if (in.btnB) nightSpeed = nightSpeed == 1 ? 2 : 1;
    nightHud();
  }
  if (!night && panel == P_NONE && wild) wildHud();
  else if (!night && panel == P_NONE) {
    if (btn(214, 210, 48, 26, "Bag")) { panel = P_BAG; scroll = 0; sel = -1; tab = 0; }
    if (btn(266, 210, 50, 26, "Journal")) { panel = P_JOURNAL; scroll = 0; tab = 0; sel = -1; }
    // the fetch: cast in the shop, once a day, before you go out
    if (cur == MAP_SHOP && s.research[RS_FETCH] && s.away.fetchDay != s.day + 1 && s.minute < 17 * 60 && btn(158, 210, 52, 26, "Fetch")) sendFetch();
    // where am I
    const char *where = cur == MAP_SHOP ? "Shop" : cur == MAP_STUDY ? "Study" : cur == MAP_LAB ? "Laboratory" : cur == MAP_QUARTERS ? "Quarters" :
                        (cur == MAP_FOREST ? "Forest" : (cur == MAP_AWAY ? "The river" : "Grounds"));
    gfx.textShadow(4, 226, where, ui::DIM);
    if (s.tutorial && s.day == 1 && s.served == 0) {
      gfx.fillA(4, 192, 200, 30, ui::INK, 170);
      gfx.wrap(8, 194, 194, "Tap the floor to walk. Tap things to use them. Serve customers at the counter.", ui::TEXT, 11, 3);
    }
  }
  // toasts
  for (int i = 0; i < nToasts; i++) {
    Toast &t = toasts[i];
    int w = gfx.textW(t.txt) + (t.icon != 0xFFFF ? 24 : 10);
    int x = (SCR_W - w) / 2, y = (night ? 104 : 22) + i * 19;
    int a = t.t < 0.4f ? (int)(t.t / 0.4f * 220) : 220;
    gfx.fillA(x, y, w, 17, ui::INK, a);
    gfx.rect(x, y, w, 17, ui::EDGE_D);
    int tx = x + 5;
    if (t.icon != 0xFFFF) { gfx.sprBox(t.icon, x + 3, y + 1, 15, 15); tx += 16; }
    gfx.text(tx, y + 3, t.txt, ui::TEXT);
  }
  if (bigMsgT > 0 && panel == P_NONE) {
    int y = 84 + (bigMsgT > 2.0f ? (int)((bigMsgT - 2.0f) * 60) : 0);
    int w = gfx.textW(bigMsg, 2) + 24;
    gfx.fillA((SCR_W - w) / 2, y - 6, w, 34, ui::INK, 170);
    gfx.textCenter(SCR_W / 2, y, bigMsg, ui::GOLD, 2);
  }
  if (fadeT > 0) gfx.darken(0, 19, SCR_W, SCR_H - 19, (int)(fadeT / 0.35f * 255));
  switch (panel) {
    case P_BAG: panelBag(); break;
    case P_BREW: panelBrew(); break;
    case P_SPIRE: panelSpire(); break;
    case P_SHELF: panelShelf(); break;
    case P_PLANT: panelPlant(); break;
    case P_LOG: panelLog(); break;
    case P_BARTER: panelBarter(); break;
    case P_REALM: panelRealmStart(); break;
    case P_RESEARCH: panelResearch(); break;
    case P_JOURNAL: panelJournal(); break;
    case P_DIALOG: panelDialog(); break;
    case P_SUMMARY: panelSummary(); break;
    case P_CONFIRM: panelConfirm(); break;
    case P_TOWER: panelTower(); break;
    case P_MARKET: panelMarket(); break;
    default: break;
  }
  // nothing under an open panel takes taps
  if (panel != P_NONE && in.tap) tapUsed = true;
}

// ------------------------------------------------------------------ item grids
// lays out icons in a grid, returns the tapped list index (or -1)
static int grid(Game &g, int x, int y, int cols, int rows, const uint8_t *list, int n, int first, int selItem, int counts) {
  int tapped = -1;
  const int CW = 48, CH = 34;
  for (int k = 0; k < cols * rows; k++) {
    int li = first + k;
    int cx = x + (k % cols) * CW, cy = y + (k / cols) * CH;
    bool on = li < n && list[li] == selItem;
    gfx.fill(cx, cy, CW - 4, CH - 4, on ? ui::SEL : ui::PANEL2);
    gfx.rect(cx, cy, CW - 4, CH - 4, on ? ui::GOLD : 0x4228);
    if (li >= n) continue;
    int it = list[li];
    gfx.sprBox(ITEMS[it].sprite, cx + 4, cy + 3, 24, 24);
    if (counts) {
      char b[8]; snprintf(b, sizeof(b), "%d", g.have(it));
      gfx.textShadow(cx + CW - 6 - gfx.textW(b), cy + 18, b, 0xFFFF);
    }
    if (g.hit(cx, cy, CW - 4, CH - 4)) { tapped = li; plat::sound(SND_TAP); }
  }
  return tapped;
}

static bool pager(Game &g, int x, int y, int &first, int perPage, int n) {
  bool changed = false;
  if (n <= perPage) return false;
  if (g.btn(x, y, 30, 24, "<", first > 0)) { first -= perPage; changed = true; }
  char b[24]; snprintf(b, sizeof(b), "%d/%d", first / perPage + 1, (n + perPage - 1) / perPage);
  gfx.textCenter(x + 52, y + 7, b, ui::DIM);
  if (g.btn(x + 74, y, 30, 24, ">", first + perPage < n)) { first += perPage; changed = true; }
  if (first < 0) first = 0;
  return changed;
}

// ------------------------------------------------------------------ the bag
void Game::panelBag() {
  title(night ? "Bag - night" : "Bag");
  if (closeBox(*this)) { panel = P_NONE; return; }
  static const char *TABS[] = {"All", "Found", "Brews", "Charms"};
  for (int t = 0; t < 4; t++) if (btn(PX + 80 + t * 56, PY + 2, 52, 18, TABS[t], true, tab == t)) { tab = t; scroll = 0; sel = -1; }
  uint8_t list[IT_COUNT]; int n = 0;
  for (int i = 1; i < IT_COUNT; i++) {
    if (!s.inv[i]) continue;
    uint8_t c = ITEMS[i].cat;
    if (tab == 1 && !(c == CAT_MAT || c == CAT_DROP || c == CAT_SEED)) continue;
    if (tab == 2 && c != CAT_BREW) continue;
    if (tab == 3 && c != CAT_CHARM) continue;
    list[n++] = (uint8_t)i;
  }
  if (!n) { gfx.textCenter(SCR_W / 2, 100, "Nothing here yet.", ui::DIM); return; }
  int t = grid(*this, PX + 10, PY + 26, 6, 3, list, n, scroll, sel, 1);
  if (t >= 0) sel = list[t];
  pager(*this, PX + 10, PY + 130, scroll, 18, n);
  if (sel > 0 && have(sel)) {
    int y = PY + 158;
    gfx.fill(PX + 8, y, PW - 16, 52, ui::INK);
    gfx.sprBox(ITEMS[sel].sprite, PX + 12, y + 4, 24, 24);
    gfx.textShadow(PX + 42, y + 3, ITEMS[sel].name, ui::GOLD);
    char b[32]; snprintf(b, sizeof(b), "worth %d", ITEMS[sel].value);
    gfx.text(PX + PW - 14 - gfx.textW(b), y + 3, b, ui::DIM);
    gfx.wrap(PX + 42, y + 16, 180, ITEMS[sel].desc, ui::TEXT, 11, 3);
    if (!night && btn(PX + PW - 76, y + 22, 64, 26, "Notes")) {
      int it = sel;
      panel = P_JOURNAL; tab = 2; sel = it;
      // turn to the page it's on
      int idx = 0; for (int i = 1; i < it; i++) if (inGrimoire(i)) idx++;
      scroll = idx / 16 * 16;
      return;
    }
    if (night || wild) {
      int df = -1; for (int d = 0; d < DF_COUNT && night; d++) if (DEFENCES[d].item == sel) df = d;
      if (df >= 0 && btn(PX + PW - 76, y + 22, 64, 26, "Place")) { placing = (uint8_t)(df + 1); panel = P_NONE; barMode = 1; }
      if (df < 0 && canUse(sel) && btn(PX + PW - 76, y + 22, 64, 26, "Use")) { if (useItem(sel)) panel = P_NONE; }
    }
  }
}

// ------------------------------------------------------------------ using brews and charms in a fight
bool Game::canUse(int it) const {
  switch (it) {
    case IT_HEAL: case IT_MANA: case IT_STARFALL: case IT_FIRETONIC: case IT_ALLHEAL: case IT_FERNCHARM: case IT_SEAL: return true;
    case IT_CARBLAMP: return wild && awayKind == AW_REALM && !wayLit;
    default: return false;
  }
}
// the three quick slots: the best healing, the aether, and the strongest charm to hand
int Game::quickItem(int k) const {
  static const uint8_t HEALS[] = {IT_ALLHEAL, IT_HEAL};
  static const uint8_t BIG[] = {IT_SEAL, IT_STARFALL, IT_CARBLAMP, IT_FERNCHARM, IT_FIRETONIC};
  if (k == 0) { for (int it : HEALS) if (have(it)) return it; return 0; }
  if (k == 1) return have(IT_MANA) ? IT_MANA : 0;
  for (int it : BIG) if (have(it) && canUse(it)) return it;
  return 0;
}
bool Game::useItem(int it) {
  if (!have(it) || !canUse(it)) return false;
  takeItem(it, 1);
  switch (it) {
    case IT_HEAL: wizHp = fminf(wizMax, wizHp + wizMax * 0.6f); if (night) keepHp = fminf(keepMax, keepHp + 10); break;
    case IT_ALLHEAL:
      wizHp = wizMax; if (night) keepHp = keepMax;
      addFx(FX_RING, wiz.x, wiz.y - 10, 0x87F0, nullptr, 0.8f); say(night ? "All-heal: you, and the door" : "All-heal");
      break;
    case IT_MANA: mana = manaMax; break;
    case IT_FIRETONIC: for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, wiz.x, wiz.y) < 60 * 60) hurtEnemy(i, 30, false); break;
    case IT_STARFALL:
      for (int i = 0; i < 64; i++) if (en[i].alive) { addFx(FX_BURST, en[i].x, en[i].y - 10, 0xFFE0, nullptr, 0.8f); hurtEnemy(i, 80, false); }
      say("The stars answer!");
      break;
    case IT_FERNCHARM:
      unseenT = 10;
      for (auto &e : en) if (e.alive) { e.engaged = false; if (wild) e.aggro = false; }
      say("Fern seed: they've lost sight of you");
      break;
    case IT_SEAL:
      for (auto &e : en) if (e.alive) e.frozenT = fmaxf(e.frozenT, ENEMIES[e.def].boss ? 3.0f : 6.0f);
      addFx(FX_RING, wiz.x, wiz.y - 10, 0xFFE0, nullptr, 1.0f);
      say("Everything kneels");
      break;
    case IT_CARBLAMP: wayLit = true; say("The carbuncle shows the way"); break;
  }
  plat::sound(SND_SPELL);
  return true;
}

// ------------------------------------------------------------------ the cauldron
void Game::panelBrew() {
  static const char *TITLE[ST_COUNT] = {"Cauldron", "Workbench", "The Still", "The Athanor"};
  int st = panelArg < ST_COUNT ? panelArg : ST_CAULDRON;
  title(TITLE[st]);
  if (closeBox(*this)) { panel = P_NONE; return; }
  if (btn(PX + 92, PY + 2, 70, 18, "Recipes", true, tab == 0)) { tab = 0; scroll = 0; }
  if (btn(PX + 166, PY + 2, 80, 18, "Experiment", true, tab == 1)) { tab = 1; scroll = 0; nMix = 0; }
  if (tab == 0) {
    int list[RECIPE_COUNT], n = 0, elsewhere = 0;
    for (int r = 0; r < RECIPE_COUNT; r++) if (knowsRecipe(r)) { if (RECIPES[r].station == st) list[n++] = r; else elsewhere++; }
    for (int k = 0; k < 4; k++) {
      int li = scroll + k;
      if (li >= n) break;
      const Recipe &rc = RECIPES[list[li]];
      int y = PY + 26 + k * 40;
      gfx.fill(PX + 8, y, PW - 16, 36, ui::PANEL2);
      gfx.sprBox(ITEMS[rc.out].sprite, PX + 12, y + 4, 26, 26);
      gfx.textShadow(PX + 44, y + 3, ITEMS[rc.out].name, ui::GOLD);
      bool can = true;
      int ix = PX + 44;
      for (int q = 0; q < 3; q++) {
        if (!rc.in[q]) continue;
        bool ok = have(rc.in[q]) >= rc.inN[q];
        if (!ok) can = false;
        gfx.sprBox(ITEMS[rc.in[q]].sprite, ix, y + 17, 16, 16);
        char b[12]; snprintf(b, sizeof(b), "%d/%d", have(rc.in[q]), rc.inN[q]);
        gfx.text(ix + 17, y + 21, b, ok ? ui::GOOD : ui::BAD);
        ix += 18 + gfx.textW(b) + 8;
      }
      char t[16];
      if (st == ST_BENCH) snprintf(t, sizeof(t), "%dm", (int)(rc.minutes * 0.5f));
      else snprintf(t, sizeof(t), "%dm", (int)(rc.minutes * (s.research[RS_CAULDRON] ? 0.5f : 1)));
      gfx.text(PX + PW - 100, y + 3, t, ui::DIM);
      if (btn(PX + PW - 70, y + 6, 58, 24, st == ST_BENCH ? "Make" : st == ST_STILL ? "Distil" : st == ST_ATHANOR ? "Fire" : "Brew", can)) { startBrew(list[li]); return; }
    }
    pager(*this, PX + 10, PY + 188, scroll, 4, n);
    char b[40];
    if (!n) gfx.wrap(PX + 14, PY + 40, PW - 28, st == ST_BENCH ? "Nothing to make here yet. Snares, charms and the like get made at this bench." : "Nothing I know is made here yet. Experiments might turn something up.", ui::DIM, 11, 3);
    snprintf(b, sizeof(b), "%d here, %d made elsewhere", n, elsewhere);
    gfx.text(PX + 120, PY + 194, b, ui::DIM);
  } else {
    // three slots, the ingredients below
    static const char *TRY[ST_COUNT] = {"Two or three things in the pot. See what comes of it.", "Two or three things on the bench. See what they make.",
                                        "Two or three things through the still.", "Two or three things into the slow fire."};
    gfx.text(PX + 12, PY + 28, TRY[st], ui::DIM);
    for (int q = 0; q < 3; q++) {
      int x = PX + 12 + q * 40, y = PY + 44;
      gfx.fill(x, y, 34, 30, ui::INK);
      gfx.rect(x, y, 34, 30, ui::EDGE_D);
      if (q < nMix) { gfx.sprBox(ITEMS[mix[q]].sprite, x + 5, y + 3, 24, 24); if (hit(x, y, 34, 30)) { for (int k = q; k + 1 < nMix; k++) mix[k] = mix[k + 1]; nMix--; } }
    }
    if (btn(PX + 140, PY + 46, 70, 26, "Mix!", nMix >= 2)) { experiment(); return; }
    if (btn(PX + 216, PY + 46, 70, 26, "Clear", nMix > 0)) nMix = 0;
    uint8_t list[IT_COUNT]; int n = 0;
    for (int i = 1; i < IT_COUNT; i++) if (s.inv[i] && (ITEMS[i].cat == CAT_MAT || ITEMS[i].cat == CAT_DROP)) list[n++] = (uint8_t)i;
    int t = grid(*this, PX + 10, PY + 82, 6, 3, list, n, scroll, -1, 1);
    if (t >= 0 && nMix < 3) {
      int used = 0; for (int k = 0; k < nMix; k++) if (mix[k] == list[t]) used++;
      if (used < have(list[t])) mix[nMix++] = list[t];
    }
    pager(*this, PX + 10, PY + 186, scroll, 18, n);
  }
}

// ------------------------------------------------------------------ a shelf
void Game::panelShelf() {
  char tb[32]; snprintf(tb, sizeof(tb), "Shelf %d", panelArg + 1);
  title(tb);
  if (closeBox(*this)) { panel = P_NONE; return; }
  ShelfState &st = s.shelves[panelArg];
  int y = PY + 26;
  gfx.fill(PX + 8, y, PW - 16, 40, ui::INK);
  if (st.count) {
    gfx.sprBox(ITEMS[st.item].sprite, PX + 14, y + 6, 28, 28);
    char b[64]; snprintf(b, sizeof(b), "%d x %s", st.count, ITEMS[st.item].name);
    gfx.textShadow(PX + 48, y + 6, b, ui::GOLD);
    snprintf(b, sizeof(b), "Sells for about %d each", ITEMS[st.item].value);
    gfx.text(PX + 48, y + 20, b, ui::DIM);
    if (btn(PX + PW - 90, y + 8, 78, 24, "Take back")) { addItem(st.item, st.count, true); st.item = 0; st.count = 0; }
  } else gfx.text(PX + 16, y + 14, "Empty. Pick something to put out for sale:", ui::DIM);
  uint8_t list[IT_COUNT]; int n = 0;
  for (int i = 1; i < IT_COUNT; i++) if (s.inv[i] && ITEMS[i].cat != CAT_KEEP && ITEMS[i].value > 0) list[n++] = (uint8_t)i;
  if (!n) { gfx.textCenter(SCR_W / 2, PY + 110, "Your bag is empty.", ui::DIM); return; }
  // brews and charms sell best: list them first
  for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) {
    int ca = ITEMS[list[a]].cat == CAT_BREW || ITEMS[list[a]].cat == CAT_CHARM, cb = ITEMS[list[b]].cat == CAT_BREW || ITEMS[list[b]].cat == CAT_CHARM;
    if (cb > ca) { uint8_t t = list[a]; list[a] = list[b]; list[b] = t; }
  }
  int t = grid(*this, PX + 10, PY + 72, 6, 3, list, n, scroll, st.item, 1);
  if (t >= 0) stockShelf(panelArg, list[t]);
  pager(*this, PX + 10, PY + 176, scroll, 18, n);
  gfx.text(PX + 130, PY + 182, "Tap to stock (up to 6)", ui::DIM);
}

// ------------------------------------------------------------------ planting
void Game::panelPlant() {
  title("Garden plot");
  if (closeBox(*this)) { panel = P_NONE; return; }
  uint8_t list[16]; int n = 0;
  for (int i = 0; i < CROP_COUNT; i++) if (s.inv[CROPS[i].seed]) list[n++] = CROPS[i].seed;
  if (!n) {
    gfx.textCenter(SCR_W / 2, 90, "You have no seeds.", ui::DIM);
    gfx.textCenter(SCR_W / 2, 106, "Seeds turn up while gathering, harvesting,", ui::DIM);
    gfx.textCenter(SCR_W / 2, 118, "and from a certain rabbit merchant.", ui::DIM);
    return;
  }
  gfx.text(PX + 12, PY + 26, "Plant what? Water it each day and it grows.", ui::DIM);
  int t = grid(*this, PX + 10, PY + 44, 6, 2, list, n, 0, -1, 1);
  for (int k = 0; k < n && k < 12; k++) {
    int c = cropForSeed(list[k]);
    char b[24]; snprintf(b, sizeof(b), "%dd", CROPS[c].days);
    gfx.text(PX + 14 + (k % 6) * 48, PY + 44 + (k / 6) * 34 + 2, b, ui::DIM);
  }
  if (t >= 0) {
    int c = cropForSeed(list[t]);
    PlotState &p = s.plots[panelArg];
    takeItem(list[t], 1);
    p.crop = (uint8_t)c; p.days = 0; p.watered = raining ? 1 : 0;
    plat::sound(SND_PLANT);
    char b[48]; snprintf(b, sizeof(b), "Planted %s. Water it!", ITEMS[CROPS[c].yield].name);
    toast(b);
    advanceClock(5);
    panel = P_NONE;
  }
}

// ------------------------------------------------------------------ a spawn log
// Rub a mushroom into the bark and the log fruits every few days from then on.
void Game::panelLog() {
  title("Spawn log");
  if (closeBox(*this)) { panel = P_NONE; return; }
  LogState &L = s.logs[panelArg];
  char b[64];
  if (L.crop != 255) {
    const LogCrop &c = LOG_CROPS[L.crop];
    int d = L.readyDay - s.day;
    gfx.sprBox(ITEMS[c.item].sprite, PX + 12, PY + 24, 20, 20);
    snprintf(b, sizeof(b), "%s. Ready in %d day%s.", ITEMS[c.item].name, d, d == 1 ? "" : "s");
    gfx.text(PX + 38, PY + 30, b, ui::TEXT);
  } else {
    gfx.text(PX + 12, PY + 30, "A bare log, soaked and ready.", ui::TEXT);
  }
  uint8_t list[16]; int n = 0;
  for (int i = 0; i < LOG_CROP_COUNT; i++) if (have(LOG_CROPS[i].item)) list[n++] = LOG_CROPS[i].item;
  if (!n) {
    gfx.wrap(PX + 12, PY + 60, PW - 24, "Rub a mushroom into the bark and the log grows more of it, every few days, for good. "
             "You have none to spare. Fly agarics and inkcaps grow at the forest edge.", ui::DIM);
    return;
  }
  gfx.text(PX + 12, PY + 50, L.crop != 255 ? "Start again with something else?" : "Rub which mushroom into the bark?", ui::DIM);
  int t = grid(*this, PX + 10, PY + 66, 6, 2, list, n, 0, -1, 1);
  for (int k = 0; k < n && k < 12; k++) {
    int c = 0; for (int i = 0; i < LOG_CROP_COUNT; i++) if (LOG_CROPS[i].item == list[k]) c = i;
    snprintf(b, sizeof(b), "%dd", LOG_CROPS[c].days);
    gfx.text(PX + 14 + (k % 6) * 48, PY + 66 + (k / 6) * 34 + 2, b, ui::DIM);
  }
  gfx.wrap(PX + 12, PY + 150, PW - 24, "It uses one. After that the log fruits on its own: pick it when the caps are up.", ui::DIM, 11, 3);
  if (t >= 0) {
    int c = 0; for (int i = 0; i < LOG_CROP_COUNT; i++) if (LOG_CROPS[i].item == list[t]) c = i;
    takeItem(list[t], 1);
    L.crop = (uint8_t)c; L.readyDay = (uint16_t)(s.day + LOG_CROPS[c].days);
    plat::sound(SND_PLANT);
    snprintf(b, sizeof(b), "%s spawn in the log. Back in %d days.", ITEMS[list[t]].name, LOG_CROPS[c].days);
    toast(b, ITEMS[list[t]].sprite);
    advanceClock(5);
    panel = P_NONE;
  }
}

// ------------------------------------------------------------------ the bookcase: research
void Game::panelResearch() {
  title("The bookcase");
  if (closeBox(*this)) { panel = P_NONE; return; }
  // what's open to study comes first, then what's still out of reach, then what's done
  uint8_t order[RS_COUNT]; int n = 0;
  for (int pass = 0; pass < 3; pass++)
    for (int r = 0; r < RS_COUNT; r++) {
      bool rep = researchRepeats(r);
      bool done = rep ? s.research[r] >= RS_MAX_RANK : s.research[r] != 0;
      bool open = researchOpen(r);
      if ((pass == 0 && open) || (pass == 1 && !open && !done) || (pass == 2 && done)) order[n++] = (uint8_t)r;
    }
  // three to a page: name, a two-line description beside the Study button, then the cost
  for (int k = 0; k < 3; k++) {
    if (scroll + k >= n) break;
    int r = order[scroll + k];
    const ResearchDef &d = RESEARCH[r];
    bool rep = researchRepeats(r);
    int y = PY + 24 + k * 54;
    bool done = rep ? s.research[r] >= RS_MAX_RANK : s.research[r] != 0;
    bool locked = !done && !researchOpen(r);
    char b[48];
    gfx.fill(PX + 8, y, PW - 16, 50, done ? 0x2A85 : ui::PANEL2);
    if (rep && s.research[r]) snprintf(b, sizeof(b), "%s (rank %d)", d.name, s.research[r]);
    else snprintf(b, sizeof(b), "%s", d.name);
    gfx.textShadow(PX + 12, y + 3, b, done ? ui::GOOD : (locked ? ui::DIM : ui::GOLD));
    gfx.wrap(PX + 12, y + 14, PW - 96, d.desc, ui::TEXT, 11, 2);
    if (done) { gfx.text(PX + PW - 60, y + 18, "Known", ui::GOOD); continue; }
    if (locked) {
      if (s.level < d.minLevel) snprintf(b, sizeof(b), "Needs Lv %d", d.minLevel);
      else snprintf(b, sizeof(b), "Needs %s", RESEARCH[d.needs].name);
      gfx.text(PX + 12, y + 37, b, ui::BAD);
      continue;
    }
    int gold = researchGold(r), need = researchItemN(r);
    coinIcon(PX + 12, y + 37);
    snprintf(b, sizeof(b), "%d", gold);
    gfx.text(PX + 26, y + 37, b, s.gold >= (uint32_t)gold ? ui::GOLD : ui::BAD);
    gfx.sprBox(ITEMS[d.item].sprite, PX + 60, y + 34, 14, 14);
    snprintf(b, sizeof(b), "%d/%d", have(d.item), need);
    gfx.text(PX + 76, y + 37, b, have(d.item) >= need ? ui::GOOD : ui::BAD);
    bool can = s.gold >= (uint32_t)gold && have(d.item) >= need;
    if (btn(PX + PW - 76, y + 12, 64, 26, "Study", can)) study(r);
  }
  pager(*this, PX + 10, PY + 190, scroll, 3, n);
}

// ------------------------------------------------------------------ the journal
void Game::panelJournal() {
  title("");   // the tabs are the title: five of them don't leave room for the word "Journal" too
  if (closeBox(*this)) { panel = P_NONE; return; }
  static const char *TABS[] = {"Notes", "Quests", "Grimoire", "Folk", "Night"};
  int tw = (PW - 34) / 5;
  for (int t = 0; t < 5; t++) if (btn(PX + 4 + t * tw, PY + 2, tw - 2, 18, TABS[t], true, tab == t)) { tab = t; scroll = 0; sel = -1; }
  char b[96];
  if (tab == 0) {
    // the wizard's notes to himself: what to do next, worked out from where he is
    static char notes[6][150];
    int n = notesToSelf(notes, 6), y = PY + 28;
    for (int k = 0; k < n && y < PY + 196; k++) {
      gfx.fill(PX + 12, y + 4, 3, 3, ui::GOLD);
      y += 2 + gfx.wrap(PX + 20, y, PW - 32, notes[k], ui::TEXT, 11, 4) * 11 + 4;
    }
  } else if (tab == 1) {
    int y = PY + 26, shown = 0;
    if (s.away.jobState == 1) {
      shown++;
      gfx.textShadow(PX + 12, y, s.away.jobItem == IT_LYCH && !s.away.fenOpen ? "Ambrose: the fen causeway" : "Ambrose's errand", ui::GOLD);
      int left = s.away.jobDue - s.day;
      snprintf(b, sizeof(b), "Bring %d %s to the ford (have %d), %d day%s left", s.away.jobCount, ITEMS[s.away.jobItem].name,
               have(s.away.jobItem), left, left == 1 ? "" : "s");
      gfx.sprBox(ITEMS[s.away.jobItem].sprite, PX + 12, y + 12, 14, 14);
      int nl = gfx.wrap(PX + 30, y + 14, PW - 44, b, ui::TEXT, 11, 2);
      y += 18 + nl * 11;
    }
    for (int q = 1; q < QUEST_COUNT && y < PY + 190; q++) {
      QuestState &st = s.quests[q];
      if (st.state == 0 || QUESTS[q].item == IT_NONE) continue;
      shown++;
      uint16_t c = st.state == 1 ? ui::GOLD : (st.state == 2 ? ui::GOOD : ui::BAD);
      const char *tag = st.state == 1 ? "" : (st.state == 2 ? " (done)" : " (failed)");
      snprintf(b, sizeof(b), "%s%s", QUESTS[q].title, tag);
      gfx.textShadow(PX + 12, y, b, c);
      if (st.state == 1) {
        int left = st.due - s.day;
        snprintf(b, sizeof(b), "Bring %d %s (have %d), %d day%s left", QUESTS[q].count, ITEMS[QUESTS[q].item].name, have(QUESTS[q].item), left, left == 1 ? "" : "s");
        gfx.sprBox(ITEMS[QUESTS[q].item].sprite, PX + 12, y + 12, 14, 14);
        int nl = gfx.wrap(PX + 30, y + 14, PW - 44, b, ui::TEXT, 11, 2);
        y += 18 + nl * 11;
      } else y += 16;
    }
    if (!shown) gfx.wrap(PX + 12, PY + 30, PW - 24, "No quests yet. Some visitors have favours to ask; keep the shop open and they'll come.", ui::DIM);
    snprintf(b, sizeof(b), "Served %d   Nights held %d   Creatures beaten %d", s.served, s.nights, s.kills);
    gfx.text(PX + 12, PY + 198, b, ui::DIM);
  } else if (tab == 2) {
    // the grimoire: everything you've come across, with the wizard's notes in plain words
    uint8_t list[IT_COUNT]; int n = 0;
    for (int i = 1; i < IT_COUNT; i++) if (inGrimoire(i)) list[n++] = (uint8_t)i;
    for (int k = 0; k < 16; k++) {
      int li = scroll + k;
      int x = PX + 10 + (k % 8) * 37, y = PY + 24 + (k / 8) * 36;
      bool on = li < n && list[li] == sel;
      gfx.fill(x, y, 34, 33, on ? ui::SEL : ui::INK);
      if (on) gfx.rect(x, y, 34, 33, ui::GOLD);
      if (li >= n) continue;
      gfx.sprBox(ITEMS[list[li]].sprite, x + 5, y + 4, 24, 24);
      if (hit(x, y, 34, 33)) { sel = list[li]; plat::sound(SND_TAP); }
    }
    int y = PY + 100;
    if (sel > 0 && sel < IT_COUNT && inGrimoire(sel)) {
      gfx.textShadow(PX + 12, y, ITEMS[sel].name, ui::GOLD);
      // how it's made, if you know
      int r = -1, ur = -1;
      for (int q = 0; q < RECIPE_COUNT; q++) if (RECIPES[q].out == sel) { if (knowsRecipe(q)) r = q; else ur = q; }
      int ny = y + 14;
      int ix = PX + 12 + gfx.textW(ITEMS[sel].name) + 10;
      if (r >= 0) {
        for (int q = 0; q < 3; q++) {
          if (!RECIPES[r].in[q]) continue;
          gfx.sprBox(ITEMS[RECIPES[r].in[q]].sprite, ix, y - 3, 14, 14);
          snprintf(b, sizeof(b), "%d", RECIPES[r].inN[q]);
          gfx.text(ix + 15, y, b, ui::DIM);
          ix += 30;
        }
      } else if (ur >= 0) {
        // not worked out yet: one box per ingredient, filled in as failed brews show what's right
        for (int q = 0; q < 3; q++) {
          if (!RECIPES[ur].in[q]) continue;
          if (hasClue(ur, q)) gfx.sprBox(ITEMS[RECIPES[ur].in[q]].sprite, ix, y - 3, 14, 14);
          else { gfx.rect(ix, y - 3, 14, 14, ui::DIM); gfx.textCenter(ix + 7, y, "?", ui::DIM); }
          ix += 20;
        }
        if (RECIPES[ur].minLevel > s.level + 1) gfx.text(ix + 4, y, "beyond me yet", ui::DIM);
      }
      gfx.wrap(PX + 12, ny, PW - 24, ITEM_NOTES[sel], ui::TEXT, 11, 6);
    } else {
      gfx.wrap(PX + 12, y + 4, PW - 24, "Everything you gather, brew, or hear asked for ends up in here, with what I know about it. Tap one to read.", ui::DIM, 11, 3);
    }
    pager(*this, PX + 10, PY + 186, scroll, 16, n);
    snprintf(b, sizeof(b), "%d entries", n);
    gfx.text(PX + 130, PY + 192, b, ui::DIM);
  } else if (tab == 3) {
    int met = 0;
    for (int v = 0; v < VISITOR_COUNT; v++) if (metVisitor(v)) met++;
    // portraits, 8 x 2 per page
    for (int k = 0; k < 16; k++) {
      int v = scroll + k;
      if (v >= VISITOR_COUNT) break;
      int x = PX + 10 + (k % 8) * 37, y = PY + 26 + (k / 8) * 56;
      gfx.fill(x, y, 34, 52, sel == v ? ui::SEL : ui::INK);
      if (metVisitor(v)) gfx.sprBox(VISITORS[v].portrait, x + 1, y + 1, 32, 50);
      else gfx.textCenter(x + 17, y + 20, "?", ui::DIM);
      if (hit(x, y, 34, 52)) sel = v;
    }
    if (sel >= 0 && metVisitor(sel)) {
      snprintf(b, sizeof(b), "%s, %s", VISITORS[sel].name, VISITORS[sel].title);
      gfx.textShadow(PX + 12, PY + 142, b, ui::GOLD);
      gfx.wrap(PX + 12, PY + 156, PW - 24, VISITORS[sel].hello, ui::TEXT, 11, 2);
    } else {
      snprintf(b, sizeof(b), "You've met %d of %d visitors.", met, VISITOR_COUNT);
      gfx.text(PX + 12, PY + 146, b, ui::DIM);
      gfx.wrap(PX + 12, PY + 160, PW - 24, "As your renown grows, stranger folk find their way to the keep.", ui::DIM, 11, 2);
    }
    pager(*this, PX + 10, PY + 186, scroll, 16, VISITOR_COUNT);
  } else {
    for (int k = 0; k < 16; k++) {
      int e = scroll + k;
      if (e >= ENEMY_COUNT) break;
      bool seen = (s.seen[e >> 3] >> (e & 7)) & 1;
      int x = PX + 10 + (k % 8) * 37, y = PY + 26 + (k / 8) * 48;
      gfx.fill(x, y, 34, 44, sel == e ? ui::SEL : ui::INK);
      if (seen) gfx.sprBox(ENEMIES[e].sprite, x + 1, y + 2, 32, 40);
      else gfx.textCenter(x + 17, y + 16, "?", ui::DIM);
      if (hit(x, y, 34, 44)) sel = e;
    }
    if (sel >= 0 && sel < ENEMY_COUNT && ((s.seen[sel >> 3] >> (sel & 7)) & 1)) {
      gfx.textShadow(PX + 12, PY + 128, ENEMIES[sel].name, ENEMIES[sel].boss ? ui::BAD : ui::GOLD);
      gfx.wrap(PX + 12, PY + 142, PW - 24, ENEMIES[sel].note, ui::TEXT, 11, 2);
      if (ENEMIES[sel].drop) { snprintf(b, sizeof(b), "Drops: %s", ITEMS[ENEMIES[sel].drop].name); gfx.text(PX + 12, PY + 166, b, ui::DIM); }
    } else gfx.wrap(PX + 12, PY + 134, PW - 24, "Creatures you've faced at night are recorded here. Tap one to read about it.", ui::DIM, 11, 3);
    pager(*this, PX + 10, PY + 186, scroll, 16, ENEMY_COUNT);
  }
}

// ------------------------------------------------------------------ talking
void Game::panelDialog() {
  int y0 = 118;
  gfx.panel(4, y0, 312, 118);
  // portrait in a frame
  gfx.fill(10, y0 + 8, 56, 68, ui::INK);
  gfx.rect(9, y0 + 7, 58, 70, ui::EDGE);
  gfx.sprBox(dlg.portrait, 12, y0 + 10, 52, 64);
  gfx.textShadow(74, y0 + 7, dlg.name, ui::GOLD);
  int lines = gfx.wrap(74, y0 + 21, 236, dlg.text, ui::TEXT, 11, 5);
  if (dlg.showItem) {
    int y = y0 + 22 + lines * 11 + 1;
    if (y < y0 + 72) {
      gfx.sprBox(ITEMS[dlg.showItem].sprite, 74, y, 16, 16);
      char b[64];
      bool buying = dlg.visitor >= 0 && vis[dlg.visitor].carry == dlg.showItem && VISITORS[vis[dlg.visitor].def].kind == VK_BUYER;
      if (buying) snprintf(b, sizeof(b), "%s (from your shelf)", ITEMS[dlg.showItem].name);
      else snprintf(b, sizeof(b), "x%d %s  (you have %d)", dlg.showN, ITEMS[dlg.showItem].name, have(dlg.showItem));
      gfx.text(92, y + 4, b, buying || have(dlg.showItem) >= dlg.showN ? ui::GOOD : ui::DIM);
    }
  }
  int n = dlg.nOpt ? dlg.nOpt : 1;
  int w = (240 - (n - 1) * 6) / n;
  for (int k = 0; k < dlg.nOpt; k++) {
    if (btn(72 + k * (w + 6), y0 + 84, w, 28, dlg.opt[k], dlg.optOk[k], k == 0)) { dialogAction(dlg.act[k]); return; }
  }
  if (in.btnC && dlg.nOpt) dialogAction(dlg.act[dlg.nOpt - 1]);
}

// ------------------------------------------------------------------ dawn
void Game::panelSummary() {
  gfx.darken(0, 0, SCR_W, SCR_H, 120);
  gfx.panel(30, 26, 260, 196);
  char b[64];
  bool realm = summaryKind != 0;
  if (!realm) {
    snprintf(b, sizeof(b), "Dawn of day %d", s.day + 1);
    gfx.textCenter(160, 34, b, ui::GOLD, 2);
    gfx.textCenter(160, 60, breached ? "The keep was breached..." : "The keep held!", breached ? ui::BAD : ui::GOOD);
  } else {
    gfx.textCenter(160, 34, summaryKind == 1 ? "Back through" : "Thrown out", ui::GOLD, 2);
    snprintf(b, sizeof(b), summaryKind == 1 ? "You came back from depth %d." : "You fell at depth %d.", realmDepth);
    gfx.textCenter(160, 60, b, summaryKind == 1 ? ui::GOOD : ui::BAD);
  }
  snprintf(b, sizeof(b), "Creatures beaten: %d", nightKills);
  gfx.text(48, 80, b, ui::TEXT);
  snprintf(b, sizeof(b), "Gold gathered: %d", nightGold);
  gfx.text(48, 94, b, ui::GOLD);
  if (!realm && nightStolen) { snprintf(b, sizeof(b), "Gold lost: %d", nightStolen); gfx.text(48, 108, b, ui::BAD); }
  if (summaryKind == 2) {
    snprintf(b, sizeof(b), "Half left behind: a glimmer at depth %d.", realmDepth);
    gfx.text(48, 108, b, ui::BAD);
  }
  gfx.text(48, 124, summaryKind == 2 ? "Kept:" : "Spoils:", ui::DIM);
  int x = 48, y = 138, n = 0;
  for (int i = 1; i < IT_COUNT && n < 12; i++) {
    int kept = nightLoot[i] - (summaryKind == 2 ? tripLost[i] : 0);
    if (kept > 0) { itemIcon(i, x, y, kept); x += 34; n++; if (n == 6) { x = 48; y += 22; } }
  }
  if (!n) gfx.text(98, 124, "nothing this time", ui::DIM);
  if (btn(100, 186, 120, 28, realm ? "Onward" : "Good morning") || in.btnB) {
    panel = P_NONE;
    if (!realm) { enterMap(MAP_QUARTERS, QUARTERS_BED.x, QUARTERS_BED.y); startDay(false); }
    summaryKind = 0;
  }
}

void Game::panelConfirm() {
  gfx.panel(40, 80, 240, 92);
  gfx.wrap(54, 92, 212, confirmText, ui::TEXT, 12, 3);
  if (btn(56, 134, 96, 28, "Yes", true, true)) {
    panel = P_NONE;
    if (confirmAct == 1) { s.minute = NIGHT_START - 1; say("You rest until dusk..."); advanceClock(2); }
    if (confirmAct == 2) { newGame(); panel = P_NONE; }
    if (confirmAct == 3 && takeItem(IT_MIRROR, 1)) { s.away.opening = 1; say("Tonight the way opens"); saveGame(); }
    return;
  }
  if (btn(168, 134, 96, 28, "No")) panel = confirmAct == 2 ? P_TITLE : P_NONE;
}

// ------------------------------------------------------------------ the title
void Game::titleArt() {
  gfx.fillA(0, 0, SCR_W, 70, ui::INK, 140);
  gfx.textCenter(SCR_W / 2, 12, "Wizard's Keep", ui::GOLD, 3);
  gfx.textCenter(SCR_W / 2, 50, "potions by day, defences by night", 0xC69F);
  gfx.text(SCR_W - 6 - gfx.textW(WK_VERSION), SCR_H - 12, WK_VERSION, ui::DIM);
}

void Game::panelTitle() {
  titleArt();
  if (hasSave) {
    char b[48]; snprintf(b, sizeof(b), "Continue - day %d", s.day);
    if (btn(80, 150, 160, 30, b, true, true)) {
      panel = P_NONE; enterMap(MAP_SHOP, SHOP_SERVE.x, SHOP_SERVE.y); setLighting();
      // first time on this build: the wizard notices what's changed about the place
      if (s.away.seenBuild < WK_BUILD) {
        s.away.seenBuild = WK_BUILD;
        mutter("Funny. There are stairs at the back I never paid attention to. A study and a laboratory up top, my bed down below, and dust sheets over half the lab. I'd best read my notes.");
      }
    }
    if (btn(80, 188, 160, 28, "New game")) openConfirm("Start over? Your current keep will be lost.", 2);
  } else {
    if (btn(80, 160, 160, 34, "Begin", true, true)) { newGame(); panel = P_NONE; }
  }
  if (panel == P_CONFIRM) return;
  if (in.tap) tapUsed = true;
}

// ------------------------------------------------------------------ night controls
static void essenceIcon(int x, int y) { gfx.fill(x + 2, y, 3, 10, 0xC41F); gfx.fill(x, y + 3, 7, 4, 0xC41F); gfx.fill(x + 3, y + 1, 1, 3, 0xF7BF); }

static bool towerUnlocked(const Game &g, int t) { return g.s.level >= DEFENCES[t].minLevel || g.have(DEFENCES[t].item) > 0; }

void snareMark(int cx, int cy, int r, bool hot);   // draw.cpp
static void defIcon(int t, int x, int y, int w, int h) {
  if (t == DF_SNARE) { snareMark(x + w / 2, y + h / 2, 8, false); return; }
  if (DEFENCES[t].sprite == 0xFFFF) {
    // the fire rune is drawn, not a sprite
    int cx = x + w / 2, cy = y + h / 2;
    gfx.ring(cx, cy, 7, 0xFC60); gfx.ring(cx, cy, 5, 0xFC60);
    gfx.line(cx - 5, cy, cx + 5, cy, 0xFD20); gfx.line(cx, cy - 5, cx, cy + 5, 0xFD20);
  } else gfx.sprBox(DEFENCES[t].sprite, x, y, w, h);
}

void Game::nightHud() {
  char b[64];
  gfx.fillA(0, 19, SCR_W, 14, ui::INK, 150);
  gfx.text(4, 21, "Keep", ui::DIM);
  gfx.bar(32, 23, 80, 7, keepHp / keepMax, ui::GOLD);
  gfx.text(120, 21, "HP", ui::DIM);
  gfx.bar(138, 23, 70, 7, wizHp / wizMax, ui::BAD);
  gfx.text(216, 21, "MP", ui::DIM);
  gfx.bar(234, 23, 80, 7, mana / manaMax, ui::MANA);
  // speed
  if (btn(284, 36, 32, 20, nightSpeed == 2 ? "x2" : "x1", true, nightSpeed == 2)) nightSpeed = nightSpeed == 1 ? 2 : 1;
  // the boss
  for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].boss) {
    gfx.fillA(30, 58, 250, 18, ui::INK, 180);
    gfx.textCenter(155, 58, ENEMIES[en[i].def].name, ui::BAD);
    gfx.bar(50, 70, 210, 4, en[i].hp / en[i].maxHp, ui::BAD);
    break;
  }
  // between waves: what's coming, and a button to bring it on
  if (nightPhase == 0 && wave < waves) {
    const WavePlan &p = plan[wave];
    gfx.fillA(0, 34, 282, 24, ui::INK, 170);
    snprintf(b, sizeof(b), "Wave %d/%d in %d", wave + 1, waves, (int)buildT + 1);
    gfx.textShadow(4, 40, b, ui::GOLD);
    int x = 98;
    for (int k = 0; k < 2; k++) {
      if (!p.n[k]) continue;
      gfx.sprBox(ENEMIES[p.type[k]].sprite, x, 36, 18, 20);
      snprintf(b, sizeof(b), "x%d", p.n[k]);
      gfx.text(x + 19, 42, b, ui::TEXT);
      x += 44;
    }
    if (p.boss) { gfx.text(x, 42, "+BOSS", ui::BAD); }
    if (btn(214, 36, 66, 20, "Send now", true, true)) {
      int bonus = (int)buildT / 3;
      if (bonus > 0) { essence += bonus; snprintf(b, sizeof(b), "Early! +%d essence", bonus); toast(b); }
      startWave();
    }
  } else if (nightPhase == 1) {
    int alive = 0; for (auto &e : en) if (e.alive) alive++;
    snprintf(b, sizeof(b), "Wave %d/%d  %d left", wave, waves, alive + spawnLeft);
    gfx.fillA(0, 34, 150, 16, ui::INK, 140);
    gfx.textShadow(4, 37, b, ui::TEXT);
  }
  // placing: say what and how
  if (placing) {
    const DefenceDef &dd = DEFENCES[placing - 1];
    gfx.fillA(0, 182, SCR_W, 20, ui::INK, 180);
    snprintf(b, sizeof(b), "%s: tap a green tile %s", dd.name, dd.kind == DK_TOWER ? "beside the path" : "on the path");
    gfx.textShadow(4, 186, b, ui::GOOD);
  }
  if (spellArmed >= 0) gfx.textCenter(160, 186, "Tap where to cast", ui::GOLD);
  if (downT > 0) { snprintf(b, sizeof(b), "Getting up... %d", (int)downT + 1); gfx.textCenter(160, 120, b, ui::BAD, 2); }

  // ---- the bottom bar ----
  gfx.fillA(0, 203, SCR_W, 37, ui::INK, 170);
  if (barMode == 1) {
    const int SW = 270 / DF_COUNT;   // slot width: eight defences share the bar
    for (int t = 0; t < DF_COUNT; t++) {
      int x = 2 + t * SW, y = 205;
      const DefenceDef &dd = DEFENCES[t];
      bool unlocked = towerUnlocked(*this, t);
      int charms = have(dd.item);
      bool afford = charms > 0 || essence >= dd.cost;
      bool on = placing == t + 1;
      gfx.fill(x, y, SW - 2, 33, on ? ui::PLUM : (unlocked && afford ? 0x3186 : 0x2104));
      gfx.rect(x, y, SW - 2, 33, on ? ui::GOLD : ui::EDGE_D);
      if (!unlocked) {
        defIcon(t, x + (SW - 24) / 2, y + 2, 22, 20);
        gfx.darken(x + 1, y + 1, SW - 4, 31, 150);
        snprintf(b, sizeof(b), "Lv%d", dd.minLevel);
        gfx.textCenter(x + SW / 2 - 1, y + 21, b, ui::DIM);
      } else {
        defIcon(t, x + 2, y + 2, 22, 20);
        if (charms) { snprintf(b, sizeof(b), "%d", charms); gfx.textShadow(x + SW - 9, y + 2, b, ui::GOOD); gfx.text(x + 3, y + 22, "free", ui::GOOD); }
        else { essenceIcon(x + 3, y + 22); snprintf(b, sizeof(b), "%d", dd.cost); gfx.text(x + 12, y + 22, b, afford ? 0xD45F : ui::BAD); }
      }
      if (hit(x, y, SW - 2, 33)) {
        if (!unlocked) { snprintf(b, sizeof(b), "%s unlocks at renown level %d.", dd.name, dd.minLevel); toast(b); plat::sound(SND_FAIL); }
        else if (!afford) { toast("Not enough essence."); plat::sound(SND_FAIL); }
        else { placing = on ? 0 : (uint8_t)(t + 1); spellArmed = -1; plat::sound(SND_TAP); }
      }
    }
    if (btn(274, 205, 44, 33, placing ? "Done" : "Spells")) { if (placing) placing = 0; else barMode = 0; }
    return;
  }
  // spells and quick potions
  int x = 2;
  for (int sp = 0; sp < SP_COUNT; sp++) {
    if (!((s.spells >> sp) & 1)) continue;
    bool ready = spellCd[sp] <= 0 && mana >= spellCost(sp);
    bool armed = spellArmed == sp;
    gfx.fill(x, 205, 40, 33, armed ? ui::PLUM : (ready ? 0x4208 : 0x2945));
    gfx.rect(x, 205, 40, 33, armed ? ui::GOLD : ui::EDGE_D);
    gfx.sprBox(SPELLS[sp].icon, x + 4, 207, 20, 20);
    snprintf(b, sizeof(b), "%d", spellCost(sp));
    gfx.text(x + 26, 209, b, ui::MANA);
    if (spellCd[sp] > 0) gfx.fillA(x, 205, (int)(40 * spellCd[sp] / SPELLS[sp].cooldown), 33, 0x0000, 140);
    if (hit(x, 205, 40, 33)) {
      if (!ready) plat::sound(SND_FAIL);
      else if (sp == SP_FROST || sp == SP_FAMILIAR) castSpell(sp, wiz.x, wiz.y);
      else { spellArmed = armed ? -1 : sp; placing = 0; }
    }
    x += 42;
  }
  if (!s.spells) gfx.wrap(4, 208, 150, "No spells yet: study them at the bookcase.", ui::DIM, 11, 2);
  int qx = 172;
  for (int k = 0; k < 3; k++) {
    int it = quickItem(k);
    if (!it) continue;
    gfx.fill(qx, 205, 32, 33, 0x4208);
    gfx.rect(qx, 205, 32, 33, ui::EDGE_D);
    itemIcon(it, qx + 8, 210, have(it));
    if (hit(qx, 205, 32, 33)) useItem(it);
    qx += 34;
  }
  if (btn(274, 205, 44, 33, "Build")) barMode = 1;
}

// ------------------------------------------------------------------ a defence's panel
void Game::panelTower() {
  if (selDef < 0 || selDef >= s.nDefs) { panel = P_NONE; selDef = -1; return; }
  DefState &d = s.defs[selDef];
  const DefenceDef &dd = DEFENCES[d.type];
  // out of the way of the defence itself: at the top if it sits low on the screen
  int y0 = (d.ty * TILE + 8 - (int)camY) > 120 ? 22 : 128;
  gfx.panel(4, y0, 312, 108);
  defIcon(d.type, 12, y0 + 8, 34, 40);
  char b[96];
  bool greater = d.level >= GREATER_LEVEL;
  const char *nm = greater ? GREATER_NAME[d.type] : dd.name;
  gfx.textShadow(54, y0 + 6, nm, ui::GOLD);
  if (!greater) for (int k = 0; k < defMaxLevel(); k++) {
    int sx = 54 + gfx.textW(nm) + 8 + k * 10;
    gfx.fill(sx, y0 + 8, 7, 7, k < d.level ? ui::GOLD : 0x4208);
  }
  gfx.wrap(54, y0 + 20, 254, greater ? "Three fused into one: it hits far harder and reaches further, and takes a single spot." : dd.desc, ui::TEXT, 11, 2);
  float mul = greater ? 6.0f : 1.0f + 0.6f * (d.level - 1);
  int maxHp = greater ? dd.hp * 6 : dd.hp * d.level;
  if (dd.kind == DK_BLOCK) snprintf(b, sizeof(b), "Strength %d/%d", d.hp, maxHp);
  else snprintf(b, sizeof(b), "Hits %d   Reach %d   Every %.1fs", (int)(dd.dmg * mul + 0.5f), (int)defRange(d), dd.rate * (greater ? 0.45f : 1.0f - 0.15f * (d.level - 1)));
  gfx.text(54, y0 + 44, b, ui::DIM);
  int c = upgradeCost(selDef), parts[2];
  if (!c && !greater && mergePartners(selDef, parts)) {
    if (btn(12, y0 + 70, 110, 30, "Fuse three", true, true)) mergeDefence(selDef);
  } else if (!c && !greater && s.research[RS_GREATER] && d.level == defMaxLevel()) {
    gfx.wrap(14, y0 + 72, 108, "Two more like it, fully raised, and they'd fuse.", ui::DIM, 10, 3);
  } else if (c) {
    if (night) snprintf(b, sizeof(b), "Upgrade %d", c);
    else snprintf(b, sizeof(b), "Upgrade %dg", c * 2);
    bool can = night ? essence >= c : (int)s.gold >= c * 2;
    if (btn(12, y0 + 70, 110, 30, b, can, true)) upgradeDefence(selDef, !night);
  } else gfx.text(20, y0 + 80, "Fully upgraded", ui::GOOD);
  const char *rm = night ? "Remove (refund)" : "Take back";
  if (btn(128, y0 + 70, 112, 30, rm)) { removeDefence(selDef); panel = P_NONE; selDef = -1; return; }
  if (btn(246, y0 + 70, 62, 30, "Close")) { panel = P_NONE; selDef = -1; }
}

// ------------------------------------------------------------------ the spire's focus, in the lab
void Game::panelSpire() {
  title("The Spire");
  if (closeBox(*this)) { panel = P_NONE; return; }
  int rank = clampi(s.research[RS_SPIRE], 0, 5);
  char b[96];
  int y = PY + 28;
  for (int r = 1; r <= 5; r++) {
    const SpireRank &R = SPIRE[r];
    bool have_ = r <= rank, next = r == rank + 1;
    gfx.fill(PX + 8, y, PW - 16, 30, have_ ? ui::PANEL2 : 0x2104);
    gfx.fill(PX + 12, y + 4, 6, 22, have_ ? 0x87FF : 0x4208);
    gfx.textShadow(PX + 24, y + 3, R.name, have_ ? ui::GOLD : ui::DIM);
    gfx.wrap(PX + 24, y + 15, PW - 120, R.desc, have_ ? ui::TEXT : ui::DIM, 10, 1);
    if (next) {
      bool lvl = s.level >= R.minLevel, can = lvl && (int)s.gold >= R.gold && have(R.item) >= R.itemN;
      if (!lvl) { snprintf(b, sizeof(b), "Level %d", R.minLevel); gfx.text(PX + PW - 84, y + 10, b, ui::DIM); }
      else {
        snprintf(b, sizeof(b), "%dg %dx", R.gold, R.itemN);
        gfx.text(PX + PW - 150, y + 4, b, can ? ui::GOLD : ui::BAD);
        gfx.sprBox(ITEMS[R.item].sprite, PX + PW - 150 + gfx.textW(b) + 2, y + 1, 12, 12);
        if (btn(PX + PW - 76, y + 3, 64, 24, "Charge", can)) {
          addGold(-(int)R.gold); takeItem(R.item, R.itemN);
          s.research[RS_SPIRE] = (uint8_t)(rank + 1);
          snprintf(b, sizeof(b), "The spire: %s", R.name); toast(b);
          plat::sound(SND_LEVEL);
        }
      }
    }
    y += 33;
  }
}

// ------------------------------------------------------------------ the market stall
void Game::panelMarket() {
  title("Market stall");
  if (closeBox(*this)) { panel = P_NONE; return; }
  const MarketGood *GOODS = MARKET;
  const int N = MARKET_COUNT;
  gfx.text(PX + 12, PY + 24, "Tap to buy one. More stock as renown grows.", ui::DIM);
  for (int j = 0; j < 16; j++) {
    int k = scroll + j;
    if (k >= N) break;
    const MarketGood &g = GOODS[k];
    int x = PX + 10 + (j % 4) * 74, y = PY + 38 + (j / 4) * 38;
    bool open = s.level >= g.level;
    bool afford = s.gold >= g.price;
    gfx.fill(x, y, 70, 35, open ? ui::PANEL2 : 0x2104);
    gfx.rect(x, y, 70, 35, 0x4228);
    gfx.sprBox(ITEMS[g.item].sprite, x + 3, y + 3, 22, 22);
    char b[16];
    snprintf(b, sizeof(b), "%d", have(g.item));
    gfx.textShadow(x + 4, y + 23, b, 0xFFFF);
    if (open) { coinIcon(x + 30, y + 6); snprintf(b, sizeof(b), "%d", g.price); gfx.text(x + 43, y + 7, b, afford ? ui::GOLD : ui::BAD); }
    else { snprintf(b, sizeof(b), "Lv%d", g.level); gfx.text(x + 34, y + 7, b, ui::DIM); }
    if (hit(x, y, 70, 35)) {
      sel = g.item;
      if (!open) { toast("Not stocked for you yet."); plat::sound(SND_FAIL); }
      else if (!afford) { toast("Not enough gold."); plat::sound(SND_FAIL); }
      else { addGold(-(int)g.price); addItem(g.item, 1, true); learn(g.item); plat::sound(SND_COIN); }
    }
  }
  pager(*this, PX + 10, PY + 192, scroll, 16, N);
  if (sel > 0) gfx.textShadow(PX + 122, PY + 199, ITEMS[sel].name, ui::GOLD);
}
