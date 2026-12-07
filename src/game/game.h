#pragma once
// The game: one object holding the saved state (what persists between sessions) and everything
// that is only alive while playing (people walking about, creatures, sparks, open panels).
#include "core.h"
#include "data.h"
#include "gfx.h"
#include "world.h"

#define SAVE_MAGIC 0x574B3035   // "WK05"
#define MAX_DEFS 40
#define MAX_NODES 64
#define DAY_START (6 * 60)
#define NIGHT_START (19 * 60)

struct PlotState { uint8_t crop, days, watered, pad; };     // crop 255 = empty
struct ShelfState { uint8_t item, count; };
struct DefState { uint8_t type, tx, ty, level; int16_t hp; };   // a placed defence (kept between nights)
struct QuestState { uint8_t state, giver; uint16_t due; };  // 0 none, 1 active, 2 done, 3 failed

struct Save {
  uint32_t magic;
  uint16_t version, day;
  float minute;
  uint8_t level, weather, nPlots, nShelves;
  uint32_t gold, renown;
  uint16_t inv[IT_COUNT];
  uint32_t recipesKnown;
  uint8_t met[16];
  uint8_t seen[8];
  uint8_t research[RS_COUNT];
  uint8_t spells;
  uint8_t nDefs;
  PlotState plots[MAX_PLOTS];
  ShelfState shelves[6];
  DefState defs[MAX_DEFS];
  QuestState quests[16];
  uint16_t nodeReady[MAX_NODES];
  uint8_t brewItem, brewCount;
  uint16_t brewDay; float brewMin;
  uint16_t nights, kills, served, pad2;
  uint32_t earned;
  uint8_t letterSeen, tutorial;
  uint16_t greenhouseDay;
  uint8_t known[12];   // things the wizard has come across (the grimoire)
};

struct Walker {
  float x = 0, y = 0;
  Path path;
  bool moving = false, flip = false;
  float speed = 60, walkT = 0;
  bool go(const Map &m, float tx, float ty, const Obj *nextTo = nullptr);
  void step(float dt);
};

enum VisitorState : uint8_t { VS_ROAD_IN = 0, VS_TO_DOOR, VS_ENTER, VS_BROWSE, VS_QUEUE, VS_WAIT, VS_LEAVE, VS_OUT, VS_GONE };
struct Visitor {
  bool active = false;
  uint8_t def = 0, map = MAP_GROUNDS, state = VS_ROAD_IN;
  Walker w;
  float timer = 0, patience = 0;
  int8_t shelf = -1;
  uint8_t carry = 0;
  bool happy = false, toldWaiting = false;
};

struct Enemy {
  bool alive = false;
  uint8_t def = 0;
  float stuckT = 0; uint16_t lastFlow = 0xFFFF;   // to notice (and fix) anyone wedged on something
  float x = 0, y = 0, hp = 0, maxHp = 0;
  float slowT = 0, slowK = 1, atkT = 0, flash = 0, abilT = 0, frozenT = 0, poisonT = 0, poisonDps = 4, rangedT = 0;
  bool engaged = false, smashing = false;
  bool fleeing = false, small = false, flip = false;
  int carryGold = 0;
};
struct Proj { bool alive = false; float x, y, vx, vy, dmg, life; uint8_t kind; bool hostile; int16_t target; };
enum FxKind : uint8_t { FX_BURST = 0, FX_TEXT, FX_SPARK, FX_BOLT_LINE, FX_RING, FX_CLOUD, FX_RAIN };
struct Fx { bool alive = false; uint8_t kind; float x, y, x2, y2, t, life; uint16_t color; char txt[12]; };
struct Pickup { bool alive = false; float x, y; uint8_t item, n; int16_t gold; float t; };
struct DefRt { float cool = 0, frozenT = 0, flash = 0, fireT = 0; int16_t target = -1; };
struct WavePlan { uint8_t type[2], n[2], lane[2], left[2]; bool boss; };
struct Toast { char txt[48]; uint16_t icon; float t; };

enum PanelId : uint8_t { P_NONE = 0, P_TITLE, P_BAG, P_BREW, P_SHELF, P_PLANT, P_RESEARCH, P_JOURNAL, P_DIALOG,
                         P_SUMMARY, P_CONFIRM, P_ITEM, P_PICK, P_TOWER, P_MARKET };
enum DlgAct : uint8_t { DA_CLOSE = 0, DA_SELL, DA_REFUSE, DA_GIVE, DA_SORRY, DA_ACCEPT, DA_DECLINE, DA_HANDOVER,
                        DA_NOTYET, DA_BUY_SEEDS, DA_BUY_LANTERNS, DA_LETTER, DA_SLEEP, DA_NEXT };
struct Dialog {
  uint16_t portrait;
  char name[40], text[240];
  uint8_t nOpt;
  char opt[3][28];
  uint8_t act[3];
  bool optOk[3];
  int8_t visitor;
  uint8_t showItem, showN;
};

class Game {
 public:
  Save s;
  // ---- live ----
  Map maps[MAP_COUNT];
  uint8_t cur = MAP_SHOP;
  Walker wiz;
  int pendingObj = -1;      // walk there, then use it
  int pendingVisitor = -1;
  float camX = 0, camY = 0;
  Visitor vis[6];
  float visitorTimer = 30;
  Enemy en[64];
  Proj pr[48];
  Fx fx[64];
  Pickup pk[40];
  DefRt defRt[MAX_DEFS];
  Toast toasts[4];
  int nToasts = 0;
  Rng rng;
  float tsec = 0;            // seconds of play (animation)
  float actT = 0;            // busy doing something (gathering): seconds left
  int actObj = -1;
  float markerT = 0, markerX = 0, markerY = 0;
  bool night = false;
  int nightPhase = 0;        // 0 prepare, 1 waves, 2 done
  float waveT = 0, prepT = 0;
  int wave = 0, waves = 0, spawnLeft = 0, bossPending = -1;
  float spawnT = 0;
  float keepHp = 0, keepMax = 0, wizHp = 0, wizMax = 0, mana = 0, manaMax = 0;
  float boltT = 0, downT = 0;
  float spellCd[SP_COUNT];
  int8_t spellArmed = -1;
  int targetEnemy = -1;
  float familiarT = 0, famX = 0, famY = 0, famAtk = 0;
  uint16_t flow[MAX_TW * MAX_TH], flowGhost[MAX_TW * MAX_TH];
  uint8_t barricadeCost[MAX_TW * MAX_TH];
  int nightKills = 0, nightGold = 0, nightStolen = 0;
  uint16_t nightLoot[IT_COUNT];
  bool breached = false;
  uint8_t placing = 0;       // defence type + 1 being placed (0 = not placing)
  int essence = 0;           // the night's building currency: from the moon, and from every creature beaten
  WavePlan plan[8];
  int nightSpeed = 1;        // 1 or 2
  int barMode = 0;           // night bottom bar: 0 spells, 1 build
  int selDef = -1;           // the defence whose panel is open
  float buildT = 0;          // seconds until the next wave comes on its own
  uint8_t routeMask[MAX_TW * MAX_TH];   // tiles on the creatures' way to the keep
  bool raining = false;
  // ---- interface ----
  uint8_t panel = P_TITLE;
  uint8_t panelArg = 0;
  int scroll = 0;
  int sel = -1;
  uint8_t pickFor = 0;       // what the item picker is choosing for (shelf slot / experiment)
  uint8_t mix[3];
  int nMix = 0;
  int tab = 0;
  Dialog dlg;
  Input in;
  bool tapUsed = false;
  bool hasSave = false;
  char confirmText[96];
  uint8_t confirmAct = 0;
  float fadeT = 0;
  char bigMsg[48];
  float bigMsgT = 0;
  bool levelUpPending = false;
  bool skipWorldDraw = false;
  const char *bootError = nullptr;   // set when the pictures could not be unpacked   // test harnesses: run without painting the world

  void boot(uint16_t *frame);
  void frame(float dt, const Input &input);

  // ---- game.cpp ----
  void newGame();
  bool loadGame();
  void saveGame();
  void startDay(bool first);
  void enterMap(uint8_t map, float x, float y);
  void rebuildMaps();
  void worldTap(float wx, float wy);
  void update(float dt);
  void updateWizard(float dt);
  void advanceClock(float minutes);
  void toast(const char *t, uint16_t icon = 0xFFFF);
  void say(const char *big);
  void addItem(int item, int n, bool quiet = false);
  bool takeItem(int item, int n);
  int have(int item) const { return item > 0 && item < IT_COUNT ? s.inv[item] : 0; }
  void addGold(int g);
  void addRenown(int r);
  int visitorTier() const;
  int enemyTier() const;
  bool knowsRecipe(int r) const { return (s.recipesKnown >> r) & 1; }
  bool metVisitor(int v) const { return (s.met[v >> 3] >> (v & 7)) & 1; }
  bool knows(int it) const { return it > 0 && it < IT_COUNT && ((s.known[it >> 3] >> (it & 7)) & 1); }
  bool inGrimoire(int it) const;   // come across it, or read of it in a known recipe
  void learn(int it) { if (it > 0 && it < IT_COUNT) s.known[it >> 3] |= 1 << (it & 7); }
  int nodeKind(int slot, int zone) const;
  // ---- day.cpp ----
  void interact(int objIndex);
  void gatherDone();
  void updateVisitors(float dt);
  void spawnVisitor();
  void talkTo(int v);
  void dialogAction(int act);
  void openDialog(int v);
  void growGarden();
  void startBrew(int recipe);
  void collectBrew();
  bool brewReady() const;
  int experiment();
  void stockShelf(int shelf, int item);
  void study(int r);
  void questCheckDue();
  int waitingCount() const;
  // ---- night.cpp ----
  void startNight();
  void planWaves();
  void markRoutes();
  bool canPlace(int type, int tx, int ty, const char **why = nullptr) const;
  int defAt(int tx, int ty) const;
  int upgradeCost(int d) const;
  bool upgradeDefence(int d, bool withGold);
  void removeDefence(int d);
  float defRange(const DefState &d) const;
  void startWave();
  void updateNight(float dt);
  void endNight();
  void spawnEnemy(int def, float x, float y, bool small = false);
  void hurtEnemy(int i, float dmg, bool trap);
  void castSpell(int sp, float wx, float wy);
  void placeDefence(int tx, int ty);
  void rebuildFlow();
  int nearestEnemy(float x, float y, float range, int except = -1) const;
  void addFx(uint8_t kind, float x, float y, uint16_t color, const char *txt = nullptr, float life = 0.6f, float x2 = 0, float y2 = 0);
  void shoot(float x, float y, float tx, float ty, float speed, float dmg, uint8_t kind, bool hostile, int target = -1);
  // ---- draw.cpp ----
  void draw();
  void drawWorld();
  void setLighting();
  // ---- ui.cpp ----
  void drawUi();
  bool btn(int x, int y, int w, int h, const char *label, bool enabled = true, bool lit = false);
  bool hit(int x, int y, int w, int h);
  void hud();
  void panelBag();
  void panelBrew();
  void panelShelf();
  void panelPlant();
  void panelResearch();
  void panelJournal();
  void panelDialog();
  void panelSummary();
  void panelConfirm();
  void panelItem();
  void panelPick();
  void panelTitle();
  void titleArt();                 // the title over the keep at dusk (also baked into the splash)
  void showSplash(const char *msg);  // the boot splash, which lives in flash: shown while the SD card loads
  void nightHud();
  void panelTower();
  void panelMarket();
  void openConfirm(const char *text, uint8_t act);
  void itemIcon(int item, int x, int y, int n = -1);
};

extern Game game;
