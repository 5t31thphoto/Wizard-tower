#pragma once
// The game: one object holding the saved state (what persists between sessions) and everything
// that is only alive while playing (people walking about, creatures, sparks, open panels).
#include "core.h"
#include "data.h"
#include "gfx.h"
#include "world.h"

#define SAVE_MAGIC 0x574B3035   // "WK05" (kept: the version field tells formats apart)
#define MAX_DEFS 40
#define MAX_NODES 64
#define DAY_START (6 * 60)
#define NIGHT_START (19 * 60)

struct PlotState { uint8_t crop, days, watered, pad; };     // crop 255 = empty
struct ShelfState { uint8_t item, count; };
struct DefState { uint8_t type, tx, ty, level; int16_t hp; };   // a placed defence (kept between nights)
struct QuestState { uint8_t state, giver; uint16_t due; };  // 0 none, 1 active, 2 done, 3 failed

// Saved between sessions. Version 7 (0.7) has room for 256 items and 128 recipes; versions 5 and 6
// are converted on load (game.cpp).
#define SAVE_ITEMS 256
#define SAVE_RECIPES 128
#define SAVE_RESEARCH 48
#define SAVE_QUESTS 32
#define SAVE_VISITORS 160
#define SAVE_ENEMIES 64
#define MAX_LOGS 6
struct LogState { uint8_t crop, pad; uint16_t readyDay; };   // crop: LOG_CROPS index, 255 = bare log
// 0.6. Lives in what was the spare room at the end of the 0.5 save, so 0.5 saves load as they are
// (all zero = nothing done yet; init is set the first time it's looked at).
// which build this is: shown on the title screen, so you can tell what's on the device
#define WK_VERSION "0.7.1d"
#define WK_BUILD 71

int summonFor(int def);   // what a summoner calls up (away.cpp)

struct AwayState {
  uint8_t init, realmOpen, opening, deepest;           // opening: the Opening Night is tonight
  uint8_t bossesBeaten, glimDepth, barterUsed, jobState;  // bossesBeaten: one bit per great creature
  uint16_t realmDay, glimGold;                         // realmDay: the day of the last trip (one a day)
  uint16_t barterDay, jobDue;
  uint16_t jobReward; uint8_t jobItem, jobCount;       // jobState: 0 none, 1 working on it, 2 done today
  uint8_t glimItem[6], glimN[6];                       // what the glimmer holds
  uint8_t nodeReady[16];                               // the river's and fen's finds: day (low byte) they're back
  uint8_t fenOpen, jobDay8, ferryDay8, flags;          // flags bit 0 (0.7): the Last Lamp is lit
  uint16_t fetchDay;                                   // 0.7: the day the fetch was last sent (day + 1; 0 = never)
  // 0.7.1: the still and the athanor work alongside the cauldron. Each: what's in it, and when it's done
  // (day, low 8 bits; minute of the day). The count is worked out again when it's taken out.
  uint8_t slotItem[2], slotDay8[2];
  uint16_t slotMin[2];
  uint8_t seenBuild;                                   // 0.7.1: the last build this save was played on (WK_BUILD)
};
static_assert(sizeof(AwayState) <= 64, "away state must fit the old spare room");
struct Save {
  uint32_t magic;
  uint16_t version, day;
  float minute;
  uint8_t level, weather, nPlots, nShelves;
  uint32_t gold, renown;
  uint16_t inv[SAVE_ITEMS];
  uint8_t recipes[SAVE_RECIPES / 8];     // known recipes, one bit each
  uint8_t met[SAVE_VISITORS / 8];
  uint8_t seen[SAVE_ENEMIES / 8];
  uint8_t research[SAVE_RESEARCH];       // 1 = studied; the repeatable studies keep their rank here
  uint8_t spells;
  uint8_t nDefs;
  PlotState plots[MAX_PLOTS];
  ShelfState shelves[6];
  DefState defs[MAX_DEFS];
  QuestState quests[SAVE_QUESTS];
  uint16_t nodeReady[MAX_NODES];
  uint8_t brewItem, brewCount;
  uint16_t brewDay; float brewMin;
  uint16_t nights, kills, served, pad2;
  uint32_t earned;
  uint8_t letterSeen, tutorial;
  uint16_t greenhouseDay;
  uint8_t known[SAVE_ITEMS / 8];   // things the wizard has come across (the grimoire)
  // for each recipe not worked out yet, which of its (up to three) ingredients a failed brew has
  // shown to be right (bit k = RECIPES[r].in[k])
  uint8_t clues[SAVE_RECIPES];
  LogState logs[MAX_LOGS];          // the spawn logs by the garden
  AwayState away;                   // 0.6: the river, the fen, the mid-realm (was spare room in 0.5 saves)
  uint8_t reserved[64 - sizeof(AwayState)];
};
static_assert(IT_COUNT <= SAVE_ITEMS, "more items than the save holds");
static_assert(RS_COUNT <= SAVE_RESEARCH, "more research than the save holds");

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
  // by day (the fen, the mid-realm): they keep to a home spot until the wizard comes close
  float homeX = 0, homeY = 0, goX = 0, goY = 0, wanderT = 0;
  bool aggro = false;
  int8_t slot = -1;            // the fen's spawn list entry
};
struct Proj { bool alive = false; float x, y, vx, vy, dmg, life; uint8_t kind; bool hostile; int16_t target; };
enum FxKind : uint8_t { FX_BURST = 0, FX_TEXT, FX_SPARK, FX_BOLT_LINE, FX_RING, FX_CLOUD, FX_RAIN };
struct Fx { bool alive = false; uint8_t kind; float x, y, x2, y2, t, life; uint16_t color; char txt[12]; };
struct Pickup { bool alive = false; float x, y; uint8_t item, n; int16_t gold; float t; };
struct DefRt { float cool = 0, frozenT = 0, flash = 0, fireT = 0; int16_t target = -1; };
struct WavePlan { uint8_t type[2], n[2], lane[2], left[2]; bool boss; };
struct Toast { char txt[64]; uint16_t icon; float t; };

enum PanelId : uint8_t { P_NONE = 0, P_TITLE, P_BAG, P_BREW, P_SHELF, P_PLANT, P_RESEARCH, P_JOURNAL, P_DIALOG,
                         P_SUMMARY, P_CONFIRM, P_ITEM, P_PICK, P_TOWER, P_MARKET, P_LOG, P_BARTER, P_REALM, P_SPIRE };
enum DlgAct : uint8_t { DA_CLOSE = 0, DA_SELL, DA_REFUSE, DA_GIVE, DA_SORRY, DA_ACCEPT, DA_DECLINE, DA_HANDOVER,
                        DA_NOTYET, DA_BUY_SEEDS, DA_BUY_LANTERNS, DA_LETTER, DA_SLEEP, DA_NEXT,
                        DA_BARTER, DA_RUMOUR, DA_WORK, DA_JOB_TAKE, DA_JOB_GIVE, DA_NPC_BACK };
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
  Map *maps = nullptr;       // MAP_COUNT of them, in PSRAM (game.cpp boot)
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
  float unseenT = 0;           // 0.7: fern seed: the creatures have lost sight of the wizard
  bool wayLit = false;         // 0.7: a carbuncle lamp is lit for this trip into the realm
  float fetchUntil = 0; uint16_t fetchOn = 0; bool fetchWarned = false;   // 0.7: the fetch at the counter (fetchOn: day + 1)
  bool fetchActive() const { return !night && fetchOn == s.day + 1 && s.minute < fetchUntil; }
  void sendFetch();
  int portalFeats() const;     // 0.7: of the eight things the portal asks for, how many are done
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
  // ---- away (away.cpp) ----
  uint8_t awayKind = AW_NONE;  // what MAP_AWAY holds now
  int realmDepth = 0;
  uint32_t realmSeed = 0;
  int8_t realmBoss = -1;       // en[] index of the depth's guardian (the rift is sealed while it lives)
  bool wild = false;           // fighting by day: the fen or the mid-realm
  uint8_t summaryKind = 0;     // the summary panel: 0 dawn, 1 back from the mid-realm, 2 thrown out of it
  uint16_t tripLost[IT_COUNT]; int tripGoldLost = 0;
  struct FenSpawn { uint8_t def; int16_t x, y; bool dead; } fenSpawn[16];
  int nFenSpawn = 0; uint16_t fenSpawnDay = 0xFFFF;
  float ferryX = 0, ferryY = 0, ferryT = 0; uint8_t ferryPhase = 0, ferryFolk[2] = {0, 0}; bool ferryOut = false;
  char rumour[200]; uint16_t rumourDay = 0xFFFF;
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
  int questOf(int v) const;    // a quest giver's current quest (0.7: givers can have a chain)
  bool canUse(int it) const;   // a brew or charm used from the bag at night or out in the wild
  bool useItem(int it);
  int quickItem(int k) const;
  bool hiddenFromFoes() const { return downT > 0 || unseenT > 0; }
  int enemyTier() const;
  bool knowsRecipe(int r) const { return r >= 0 && r < SAVE_RECIPES && ((s.recipes[r >> 3] >> (r & 7)) & 1); }
  void learnRecipe(int r) { if (r >= 0 && r < SAVE_RECIPES) s.recipes[r >> 3] |= 1 << (r & 7); }
  bool metVisitor(int v) const { return (s.met[v >> 3] >> (v & 7)) & 1; }
  bool knows(int it) const { return it > 0 && it < IT_COUNT && ((s.known[it >> 3] >> (it & 7)) & 1); }
  bool hasClue(int r, int k) const { return (s.clues[r] >> k) & 1; }
  bool inGrimoire(int it) const;   // come across it, or read of it in a known recipe
  void learn(int it) { if (it > 0 && it < IT_COUNT) s.known[it >> 3] |= 1 << (it & 7); }
  int nodeKind(int slot, int zone) const;
  int defMaxLevel() const { return s.research[RS_WARDWRIGHT] ? 4 : 3; }
  int researchGold(int r) const;      // what studying it costs now (the repeatable ones rise with rank)
  int researchItemN(int r) const;
  bool researchOpen(int r) const;     // level and prerequisite met, and not finished
  float priceMul() const;             // what the shop's renown adds to every sale
  int spellCost(int sp) const {
    int c = s.research[RS_STARGLASS] ? (SPELLS[sp].mana * 2 + 2) / 3 : SPELLS[sp].mana;
    return s.research[RS_ORRERY] ? (c * 3 + 3) / 4 : c;
  }
  float manaRegen() const { return (3 + (s.research[RS_MANA] ? 2 : 0)) * (s.research[RS_ORRERY] ? 1.4f : 1.0f); }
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
  // 0.7.1: the lab's stations (ST_*). The cauldron uses the old brew fields; the still and athanor their own
  bool stationOpen(int st) const;
  int stationItem(int st) const;
  bool stationReady(int st) const;
  int stationMinutesLeft(int st) const;
  void stationTake(int st);
  void useStation(int st);
  void mutter(const char *text);
  void catchUp();
  void panelSpire();        // the wizard talking to himself, in the dialog box
  int notesToSelf(char out[][150], int max);   // the journal's first page: what to do next, in his own words
  bool readyTold[ST_COUNT] = {};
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
  int mergePartners(int d, int out[2]) const;
  void mergeDefence(int d);
  void updateSpire(float dt);
  float spireT = 2, spireFlash = 0; int spireLast = -1;
  bool upgradeDefence(int d, bool withGold);
  void removeDefence(int d);
  float defRange(const DefState &d) const;
  void startWave();
  void updateNight(float dt);
  void endNight();
  int spawnEnemy(int def, float x, float y, bool small = false);   // en[] index, or -1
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
  void panelLog();
  // ---- away.cpp ----
  void enterAway(uint8_t kind, int depth = 1);
  bool roadEnd(int which);           // walking off the grounds down a road: false if it's not open to you yet
  void leaveAway(bool died);
  void updateWild(float dt);
  void fightStep(float dt);          // the wizard's bolts, the familiar, loot coming to him, shots in flight
  void wildKill(int i);              // loot from a creature beaten by day
  void woundWizard(float dmg);
  void wildHud();
  void updateFerry(float dt);
  void drawAway();                   // water, the ferry, the rift's swirl, the glimmer
  void talkHermit();
  void talkFerryman();
  bool tapFerry(float wx, float wy);   // the river: a shout across to the ferry
  void npcAction(int act);
  void panelBarter();
  void panelRealmStart();
  void makeRumour();
  bool nodeReadyNow(const Obj &o) const;
  int nodeDaysLeft(const Obj &o) const;
  void nodeUsed(const Obj &o, int days);
  int objNode(const Obj &o) const;   // the NODES index of a find (forest or away)
  bool realmUnlockedFor(const char **why) const;
  void awayInit();                   // first look at the 0.6 state in an older save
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
