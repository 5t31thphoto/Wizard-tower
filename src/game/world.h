#pragma once
// The three places (the forest has four zones): the keep's grounds, the shop inside the tower, and the forest.
// Each is a tile grid (16 px) of ground plus objects standing on it. Walking uses a breadth-first
// path over the free tiles; the night's creatures follow a flow field toward the keep door.
#include "core.h"

// MAP_AWAY is one slot shared by the places down the roads (the river, the fen) and through the portal
// (the mid-realm): whichever you walk into is built there, so they cost no more memory however many there are.
// 0.7.1: the tower has floors. The shop is the ground floor; the study above it, the laboratory at the top,
// the wizard's quarters below. Stairs up are always at the back right of a room, stairs down at the back left.
enum MapId : uint8_t { MAP_GROUNDS = 0, MAP_SHOP, MAP_FOREST, MAP_AWAY, MAP_STUDY, MAP_LAB, MAP_QUARTERS, MAP_COUNT };
inline bool inTower(int m) { return m == MAP_SHOP || m >= MAP_STUDY; }
inline int towerFloor(int m) { return m == MAP_QUARTERS ? -1 : m == MAP_STUDY ? 1 : m == MAP_LAB ? 2 : 0; }
enum AwayId : uint8_t { AW_NONE = 0, AW_RIVER, AW_FEN, AW_REALM };
enum Ground : uint8_t { G_GRASS = 0, G_GRASS_B, G_DIRT, G_SAND, G_COBBLE, G_COBBLE_B, G_FLOOR, G_WALL, G_SOIL, G_DARK,
                       G_WATER,   // river and fen pools: solid
                       G_VOID };  // the mid-realm's nothing between the paths: solid
enum ObjKind : uint8_t {
  OK_DECOR = 0,   // just stands there (may be solid)
  OK_NODE,        // forest find: a = NODES index, b = node slot (regrowth)
  OK_PLOT,        // garden plot: a = plot index
  OK_DOOR,        // into the tower
  OK_EXIT,        // to another map: a = map, b = arrival spot
  OK_SHELF,       // shop shelf: a = shelf index
  OK_CAULDRON, OK_COUNTER, OK_BED, OK_BOOKCASE, OK_WELL, OK_PORTAL, OK_BRAMBLE, OK_SIGN, OK_MARKET, OK_GREENHOUSE,
  OK_LOG,         // spawn log by the garden: a = log index
  OK_NPC,         // the Hermit: a = which
  OK_RIFT,        // the mid-realm: the way down
  OK_CACHE,       // the mid-realm: something left behind. a = opened
  OK_GLIMMER,     // the mid-realm: what you lost when you fell
  OK_WAYSTONE,    // the mid-realm: decoration at depths you can start from
  OK_STATION,     // 0.7.1: a piece of lab equipment: a = Station
  OK_PROP         // 0.7.1: something in the tower that does a thing: a = PropAction
};
enum PropAction : uint8_t { PA_JOURNAL = 0, PA_NIGHT, PA_QUESTS, PA_KEEPSAKES, PA_ORRERY, PA_SPIRE, PA_HEARTH };

#define MAX_TW 64
#define MAX_TH 30
#define MAX_OBJ 320

struct Obj {
  uint16_t sprite;
  int16_t x, y;          // feet (bottom centre) in map pixels
  uint8_t kind;
  int8_t fx0, fy0, fx1, fy1;   // solid footprint in tiles relative to the feet tile (inclusive); fx0 > fx1 = none
  int16_t a, b;
  bool flip;
  bool hidden;
  uint8_t hitW, hitH;    // for objects without a picture (doors, exits, plots): tap area around the feet
};
#define NO_SPRITE 0xFFFF

struct Map {
  uint8_t id;
  int w = 0, h = 0;      // tiles
  uint8_t ground[MAX_TW * MAX_TH];
  uint8_t solid[MAX_TW * MAX_TH];
  Obj objs[MAX_OBJ];
  int nObj = 0;
  bool indoor = false;

  bool inside(int tx, int ty) const { return tx >= 0 && ty >= 0 && tx < w && ty < h; }
  bool free(int tx, int ty) const { return inside(tx, ty) && !solid[ty * w + tx]; }
  Obj &add(uint16_t spr, int x, int y, uint8_t kind = OK_DECOR, int fx0 = 0, int fy0 = 0, int fx1 = -1, int fy1 = -1);
  void rebuildSolid();
  int objAt(float wx, float wy, bool interactOnly) const;   // the topmost object whose picture covers this point
};

// paths: tiles from start to goal (or next to an object), written into out (map pixels, tile centres)
struct Path { int n = 0, i = 0; int16_t x[256], y[256]; };
bool findPath(const Map &m, float sx, float sy, int gx, int gy, Path &out, const Obj *nextTo = nullptr);
bool lineFree(const Map &m, float ax, float ay, float bx, float by);
// the free tile nearest to (tx, ty) (by steps through any tiles); false if the map has none
bool nearestFree(const Map &m, int &tx, int &ty);
// true where a creature walking toward the keep would tread (filled by the game from the flow field)
bool inClearing(int tx, int ty);

// the night: distance (in steps) from every tile to the keep door; 0xFFFF = unreachable.
// blocked tiles (barricades) cost extra instead of being walls, so creatures go round when they can
// and break through when they can't
void buildFlow(const Map &m, int gx, int gy, const uint8_t *extraCost, uint16_t *dist);

// fixed places on the maps (map pixels)
struct Spot { int16_t x, y; };
extern const Spot KEEP_DOOR, ROAD_IN, PATH_TURN, FOREST_EXIT, GROUNDS_FROM_FOREST, GROUNDS_FROM_SHOP;
extern const Spot SHOP_DOOR, SHOP_SERVE, SHOP_CUSTOMER, SHOP_BED, FOREST_ENTRY;
extern const Spot GROUNDS_ROAD_W, GROUNDS_ROAD_E, RIVER_ENTRY, FEN_ENTRY, HERMIT_POS, RIVER_JETTY, PORTAL_SPOT;
extern const Spot SHELF_POS[6];
extern const Spot NIGHT_SPAWN[3];
extern const Spot MARKET_POS;
Spot plotPos(int i);   // top-left of a 2x2-tile garden plot
#define MAX_PLOTS 12

void buildGrounds(Map &m, int plots, int logs);
Spot logPos(int i);   // feet of spawn log i
void buildShop(Map &m, int shelves);
void buildStudy(Map &m);
void buildLab(Map &m);
void buildQuarters(Map &m);
extern const Spot STAIRS_UP_FOOT, STAIRS_DOWN_FOOT, QUARTERS_BED;
void buildForest(Map &m, int zonesOpen);
// the away places (away.cpp)
void buildRiver(Map &m);
void buildFen(Map &m);
void buildRealm(Map &m, int depth, uint32_t seed, Spot &entry, Spot &rift);
int forestZone(int tx);   // which forest zone a column is in (0 the edge .. 3 the barrow downs)
