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
    char b[8]; snprintf(b, sizeof(b), "%d", n);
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
  coinIcon(124, 4);
  snprintf(b, sizeof(b), "%u", (unsigned)s.gold);
  gfx.textShadow(138, 4, b, ui::GOLD);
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
    else if (spellArmed >= 0) spellArmed = -1;
    else if (panel == P_DIALOG) { /* answer on screen */ }
    else if (panel != P_SUMMARY) panel = P_NONE;
    plat::sound(SND_TAP);
  }
  if (panel == P_NONE && !night) {
    if (in.btnA) { panel = P_BAG; scroll = 0; sel = -1; tab = 0; }
    else if (in.btnB) { panel = P_JOURNAL; scroll = 0; tab = 0; sel = -1; }
  }
  if (night && panel == P_NONE) nightHud();
  if (!night && panel == P_NONE) {
    if (btn(214, 210, 48, 26, "Bag")) { panel = P_BAG; scroll = 0; sel = -1; tab = 0; }
    if (btn(266, 210, 50, 26, "Journal")) { panel = P_JOURNAL; scroll = 0; tab = 0; sel = -1; }
    // where am I
    const char *where = cur == MAP_SHOP ? "Shop" : (cur == MAP_FOREST ? "Forest" : "Grounds");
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
    int x = (SCR_W - w) / 2, y = 22 + i * 19;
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
    case P_SHELF: panelShelf(); break;
    case P_PLANT: panelPlant(); break;
    case P_RESEARCH: panelResearch(); break;
    case P_JOURNAL: panelJournal(); break;
    case P_DIALOG: panelDialog(); break;
    case P_SUMMARY: panelSummary(); break;
    case P_CONFIRM: panelConfirm(); break;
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
  char b[16]; snprintf(b, sizeof(b), "%d/%d", first / perPage + 1, (n + perPage - 1) / perPage);
  gfx.textCenter(x + 52, y + 7, b, ui::DIM);
  if (g.btn(x + 74, y, 30, 24, ">", first + perPage < n)) { first += perPage; changed = true; }
  if (first < 0) first = 0;
  return changed;
}

// ------------------------------------------------------------------ the bag
void Game::panelBag() {
  title(night ? "Bag - night" : "Bag");
  if (closeBox(*this)) { panel = P_NONE; return; }
  static const char *TABS[] = {"All", "Gathered", "Brews", "Charms"};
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
    if (night) {
      bool usable = sel == IT_HEAL || sel == IT_MANA || sel == IT_STARFALL || sel == IT_FIRETONIC;
      int df = -1; for (int d = 0; d < DF_COUNT; d++) if (DEFENCES[d].item == sel) df = d;
      if (df >= 0 && nightPhase == 0 && btn(PX + PW - 76, y + 22, 64, 26, "Place")) { placing = (uint8_t)sel; panel = P_NONE; toast("Tap the ground to place it."); }
      if (usable && btn(PX + PW - 76, y + 22, 64, 26, "Use")) {
        takeItem(sel, 1);
        if (sel == IT_HEAL) { wizHp = fminf(wizMax, wizHp + wizMax * 0.6f); keepHp = fminf(keepMax, keepHp + 10); }
        if (sel == IT_MANA) mana = manaMax;
        if (sel == IT_FIRETONIC) for (int i = 0; i < 64; i++) if (en[i].alive && dist2(en[i].x, en[i].y, wiz.x, wiz.y) < 60 * 60) hurtEnemy(i, 30, false);
        if (sel == IT_STARFALL) { for (int i = 0; i < 64; i++) if (en[i].alive) { addFx(FX_BURST, en[i].x, en[i].y - 10, 0xFFE0, nullptr, 0.8f); hurtEnemy(i, 80, false); } say("Starfall!"); }
        plat::sound(SND_SPELL);
        panel = P_NONE;
      }
    }
  }
}

// ------------------------------------------------------------------ the cauldron
void Game::panelBrew() {
  title("Cauldron");
  if (closeBox(*this)) { panel = P_NONE; return; }
  if (btn(PX + 92, PY + 2, 70, 18, "Recipes", true, tab == 0)) { tab = 0; scroll = 0; }
  if (btn(PX + 166, PY + 2, 80, 18, "Experiment", true, tab == 1)) { tab = 1; scroll = 0; nMix = 0; }
  if (tab == 0) {
    int list[32], n = 0;
    for (int r = 0; r < RECIPE_COUNT; r++) if (knowsRecipe(r)) list[n++] = r;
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
      char t[16]; snprintf(t, sizeof(t), "%dm", (int)(rc.minutes * (s.research[RS_CAULDRON] ? 0.5f : 1)));
      gfx.text(PX + PW - 100, y + 3, t, ui::DIM);
      if (btn(PX + PW - 70, y + 6, 58, 24, "Brew", can)) { startBrew(list[li]); return; }
    }
    pager(*this, PX + 10, PY + 188, scroll, 4, n);
    char b[32]; snprintf(b, sizeof(b), "%d of %d recipes known", n, RECIPE_COUNT);
    gfx.text(PX + 130, PY + 194, b, ui::DIM);
  } else {
    // three slots, the ingredients below
    gfx.text(PX + 12, PY + 28, "Mix up to three things and see what happens.", ui::DIM);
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

// ------------------------------------------------------------------ the bookcase: research
void Game::panelResearch() {
  title("Bookcase - research");
  if (closeBox(*this)) { panel = P_NONE; return; }
  for (int k = 0; k < 4; k++) {
    int r = scroll + k;
    if (r >= RS_COUNT) break;
    const ResearchDef &d = RESEARCH[r];
    int y = PY + 24 + k * 42;
    bool done = s.research[r];
    bool locked = s.level < d.minLevel || (d.needs != 255 && !s.research[d.needs]);
    gfx.fill(PX + 8, y, PW - 16, 38, done ? 0x2A85 : ui::PANEL2);
    gfx.textShadow(PX + 12, y + 3, d.name, done ? ui::GOOD : (locked ? ui::DIM : ui::GOLD));
    gfx.text(PX + 12, y + 15, d.desc, ui::TEXT);
    if (done) { gfx.text(PX + PW - 60, y + 12, "Known", ui::GOOD); continue; }
    if (locked) {
      char b[32];
      if (s.level < d.minLevel) snprintf(b, sizeof(b), "Needs Lv %d", d.minLevel);
      else snprintf(b, sizeof(b), "Needs %s", RESEARCH[d.needs].name);
      gfx.text(PX + 12, y + 26, b, ui::BAD);
      continue;
    }
    coinIcon(PX + 12, y + 26);
    char b[16]; snprintf(b, sizeof(b), "%d", d.gold);
    gfx.text(PX + 26, y + 26, b, s.gold >= d.gold ? ui::GOLD : ui::BAD);
    gfx.sprBox(ITEMS[d.item].sprite, PX + 60, y + 23, 14, 14);
    snprintf(b, sizeof(b), "%d/%d", have(d.item), d.itemN);
    gfx.text(PX + 76, y + 26, b, have(d.item) >= d.itemN ? ui::GOOD : ui::BAD);
    bool can = s.gold >= d.gold && have(d.item) >= d.itemN;
    if (btn(PX + PW - 72, y + 8, 60, 24, "Study", can)) study(r);
  }
  pager(*this, PX + 10, PY + 192, scroll, 4, RS_COUNT);
}

// ------------------------------------------------------------------ the journal
void Game::panelJournal() {
  title("Journal");
  if (closeBox(*this)) { panel = P_NONE; return; }
  static const char *TABS[] = {"Quests", "Recipes", "Folk", "Night"};
  for (int t = 0; t < 4; t++) if (btn(PX + 72 + t * 56, PY + 2, 52, 18, TABS[t], true, tab == t)) { tab = t; scroll = 0; sel = -1; }
  char b[96];
  if (tab == 0) {
    int y = PY + 26, shown = 0;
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
        snprintf(b, sizeof(b), "Bring %d %s - you have %d. %d day%s left.", QUESTS[q].count, ITEMS[QUESTS[q].item].name, have(QUESTS[q].item), left, left == 1 ? "" : "s");
        gfx.sprBox(ITEMS[QUESTS[q].item].sprite, PX + 12, y + 12, 14, 14);
        gfx.text(PX + 30, y + 14, b, ui::TEXT);
        y += 30;
      } else y += 16;
    }
    if (!shown) gfx.wrap(PX + 12, PY + 30, PW - 24, "No quests yet. Some visitors have favours to ask; keep the shop open and they'll come.", ui::DIM);
    snprintf(b, sizeof(b), "Served %d   Nights held %d   Creatures beaten %d", s.served, s.nights, s.kills);
    gfx.text(PX + 12, PY + 198, b, ui::DIM);
  } else if (tab == 1) {
    int list[32], n = 0;
    for (int r = 0; r < RECIPE_COUNT; r++) if (knowsRecipe(r)) list[n++] = r;
    for (int k = 0; k < 6 && scroll + k < n; k++) {
      const Recipe &rc = RECIPES[list[scroll + k]];
      int y = PY + 26 + k * 26;
      gfx.sprBox(ITEMS[rc.out].sprite, PX + 12, y, 20, 20);
      gfx.textShadow(PX + 36, y + 5, ITEMS[rc.out].name, ui::GOLD);
      int ix = PX + 150;
      for (int q = 0; q < 3; q++) {
        if (!rc.in[q]) continue;
        gfx.sprBox(ITEMS[rc.in[q]].sprite, ix, y + 2, 16, 16);
        snprintf(b, sizeof(b), "x%d", rc.inN[q]);
        gfx.text(ix + 17, y + 6, b, ui::TEXT);
        ix += 44;
      }
    }
    pager(*this, PX + 10, PY + 186, scroll, 6, n);
    snprintf(b, sizeof(b), "%d of %d. Experiment to find more.", n, RECIPE_COUNT);
    gfx.text(PX + 124, PY + 192, b, ui::DIM);
  } else if (tab == 2) {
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
      char b[48]; snprintf(b, sizeof(b), "x%d %s  (you have %d)", dlg.showN, ITEMS[dlg.showItem].name, have(dlg.showItem));
      gfx.text(92, y + 4, b, have(dlg.showItem) >= dlg.showN ? ui::GOOD : ui::DIM);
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
  snprintf(b, sizeof(b), "Dawn of day %d", s.day + 1);
  gfx.textCenter(160, 34, b, ui::GOLD, 2);
  gfx.textCenter(160, 60, breached ? "The keep was breached..." : "The keep held!", breached ? ui::BAD : ui::GOOD);
  snprintf(b, sizeof(b), "Creatures beaten: %d", nightKills);
  gfx.text(48, 80, b, ui::TEXT);
  snprintf(b, sizeof(b), "Gold gathered: %d", nightGold);
  gfx.text(48, 94, b, ui::GOLD);
  if (nightStolen) { snprintf(b, sizeof(b), "Gold lost: %d", nightStolen); gfx.text(48, 108, b, ui::BAD); }
  gfx.text(48, 124, "Spoils:", ui::DIM);
  int x = 48, y = 138, n = 0;
  for (int i = 1; i < IT_COUNT && n < 12; i++) if (nightLoot[i]) { itemIcon(i, x, y, nightLoot[i]); x += 34; n++; if (n == 6) { x = 48; y += 22; } }
  if (!n) gfx.text(98, 124, "nothing this time", ui::DIM);
  if (btn(100, 186, 120, 28, "Good morning") || in.btnB) {
    panel = P_NONE;
    enterMap(MAP_SHOP, SHOP_BED.x + 24, SHOP_BED.y);
    startDay(false);
  }
}

void Game::panelConfirm() {
  gfx.panel(40, 80, 240, 92);
  gfx.wrap(54, 92, 212, confirmText, ui::TEXT, 12, 3);
  if (btn(56, 134, 96, 28, "Yes", true, true)) {
    panel = P_NONE;
    if (confirmAct == 1) { s.minute = NIGHT_START - 1; say("You rest until dusk..."); advanceClock(2); }
    if (confirmAct == 2) { newGame(); panel = P_NONE; }
    return;
  }
  if (btn(168, 134, 96, 28, "No")) panel = confirmAct == 2 ? P_TITLE : P_NONE;
}

// ------------------------------------------------------------------ the title
void Game::panelTitle() {
  gfx.fillA(0, 0, SCR_W, 70, ui::INK, 140);
  gfx.textCenter(SCR_W / 2, 12, "Wizard's Keep", ui::GOLD, 3);
  gfx.textCenter(SCR_W / 2, 50, "potions by day, defences by night", 0xC69F);
  if (hasSave) {
    char b[48]; snprintf(b, sizeof(b), "Continue - day %d", s.day);
    if (btn(80, 150, 160, 30, b, true, true)) { panel = P_NONE; enterMap(MAP_SHOP, SHOP_SERVE.x, SHOP_SERVE.y); setLighting(); }
    if (btn(80, 188, 160, 28, "New game")) openConfirm("Start over? Your current keep will be lost.", 2);
  } else {
    if (btn(80, 160, 160, 34, "Begin", true, true)) { newGame(); panel = P_NONE; }
  }
  if (panel == P_CONFIRM) return;
  if (in.tap) tapUsed = true;
}

// ------------------------------------------------------------------ night controls
void Game::nightHud() {
  char b[48];
  // keep and wizard
  gfx.fillA(0, 19, SCR_W, 14, ui::INK, 150);
  gfx.text(4, 21, "Keep", ui::DIM);
  gfx.bar(32, 23, 80, 7, keepHp / keepMax, ui::GOLD);
  gfx.text(120, 21, "HP", ui::DIM);
  gfx.bar(138, 23, 70, 7, wizHp / wizMax, ui::BAD);
  gfx.text(216, 21, "MP", ui::DIM);
  gfx.bar(234, 23, 80, 7, mana / manaMax, ui::MANA);
  // the boss
  for (int i = 0; i < 64; i++) if (en[i].alive && ENEMIES[en[i].def].boss) {
    gfx.fillA(40, 36, 240, 18, ui::INK, 180);
    gfx.textCenter(160, 36, ENEMIES[en[i].def].name, ui::BAD);
    gfx.bar(60, 48, 200, 4, en[i].hp / en[i].maxHp, ui::BAD);
    break;
  }
  if (nightPhase == 0) {
    snprintf(b, sizeof(b), "Prepare: %d", (int)prepT + 1);
    gfx.textShadow(6, 194, b, ui::GOLD);
    if (placing) {
      snprintf(b, sizeof(b), "Placing %s (%d left)", ITEMS[placing].name, have(placing));
      gfx.fillA(0, 206, 210, 34, ui::INK, 170);
      gfx.textShadow(6, 210, b, ui::TEXT);
      gfx.text(6, 224, "Tap the ground near the path", ui::DIM);
      if (btn(214, 208, 48, 28, "Done")) placing = 0;
    } else {
      if (btn(6, 208, 60, 28, "Build")) { panel = P_BAG; tab = 3; scroll = 0; sel = -1; }
      if (btn(70, 208, 48, 28, "Bag")) { panel = P_BAG; tab = 0; scroll = 0; sel = -1; }
    }
    if (btn(266, 208, 50, 28, "Start", true, true)) { nightPhase = 1; waveT = 0; placing = 0; prepT = 0; }
    // show where they will walk: the first steps from each gate
    Map &m = maps[MAP_GROUNDS];
    for (int g = 0; g < 2; g++) {
      int tx = clampi(NIGHT_SPAWN[g].x / TILE, 0, m.w - 1), ty = clampi(NIGHT_SPAWN[g].y / TILE, 0, m.h - 1);
      for (int step = 0; step < 80; step++) {
        int c = ty * m.w + tx;
        if (flow[c] == 0 || flow[c] == 0xFFFF) break;
        if (step % 2 == 0) gfx.fillA(tx * TILE + 6 - (int)camX, ty * TILE + 6 - (int)camY, 4, 4, 0xF800, 140);
        static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
        int best = c;
        for (int q = 0; q < 4; q++) {
          int nx = tx + DX[q], ny = ty + DY[q];
          if (m.inside(nx, ny) && flow[ny * m.w + nx] < flow[best]) best = ny * m.w + nx;
        }
        if (best == c) break;
        tx = best % m.w; ty = best / m.w;
      }
    }
    return;
  }
  if (nightPhase == 1) {
    snprintf(b, sizeof(b), "Wave %d/%d", wave, waves);
    gfx.textShadow(6, 194, b, ui::TEXT);
  }
  // spells along the bottom
  int x = 4;
  for (int sp = 0; sp < SP_COUNT; sp++) {
    if (!((s.spells >> sp) & 1)) continue;
    bool ready = spellCd[sp] <= 0 && mana >= SPELLS[sp].mana;
    bool armed = spellArmed == sp;
    gfx.fill(x, 206, 40, 32, armed ? ui::PLUM : (ready ? 0x4208 : 0x2945));
    gfx.rect(x, 206, 40, 32, armed ? ui::GOLD : ui::EDGE_D);
    gfx.sprBox(SPELLS[sp].icon, x + 4, 208, 20, 20);
    snprintf(b, sizeof(b), "%d", SPELLS[sp].mana);
    gfx.text(x + 26, 210, b, ui::MANA);
    if (spellCd[sp] > 0) gfx.fillA(x, 206, (int)(40 * spellCd[sp] / SPELLS[sp].cooldown), 32, 0x0000, 140);
    if (hit(x, 206, 40, 32)) {
      if (!ready) plat::sound(SND_FAIL);
      else if (sp == SP_FROST || sp == SP_FAMILIAR) castSpell(sp, wiz.x, wiz.y);
      else spellArmed = armed ? -1 : sp;
    }
    x += 44;
  }
  if (!s.spells) gfx.text(6, 222, "Study spells at the bookcase", ui::DIM);
  // quick potions
  static const uint8_t QUICK[] = {IT_HEAL, IT_MANA, IT_STARFALL};
  int qx = 214;
  for (int k = 0; k < 3; k++) {
    int it = QUICK[k];
    if (!have(it)) continue;
    gfx.fill(qx, 210, 32, 28, 0x4208);
    gfx.rect(qx, 210, 32, 28, ui::EDGE_D);
    itemIcon(it, qx + 4, 214, have(it));
    if (hit(qx, 210, 32, 28)) {
      takeItem(it, 1);
      if (it == IT_HEAL) { wizHp = fminf(wizMax, wizHp + wizMax * 0.6f); keepHp = fminf(keepMax, keepHp + 10); }
      if (it == IT_MANA) mana = manaMax;
      if (it == IT_STARFALL) { for (int i = 0; i < 64; i++) if (en[i].alive) { addFx(FX_BURST, en[i].x, en[i].y - 10, 0xFFE0, nullptr, 0.8f); hurtEnemy(i, 80, false); } say("Starfall!"); }
      plat::sound(SND_SPELL);
    }
    qx += 34;
  }
  if (spellArmed >= 0) gfx.textCenter(160, 180, "Tap where to cast", ui::GOLD);
  if (downT > 0) { snprintf(b, sizeof(b), "Getting up... %d", (int)downT + 1); gfx.textCenter(160, 120, b, ui::BAD, 2); }
}
