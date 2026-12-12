// The places down the roads and through the portal (0.6):
//   the river (west road): the Hermit of the ford, and the village ferry that never comes over for you
//   the fen (east road): causeways and bog pools, with creatures abroad by day worth fighting
//   the mid-realm (the portal): a new map every depth, night creatures to hunt, a guardian every
//     fifth depth. Portal out any time; fall and you're thrown out, leaving half your finds in a
//     glimmer at that depth for next time.
// All three are built into the one MAP_AWAY slot when you walk in.
#include "game.h"

const Spot GROUNDS_ROAD_W = {24, 352}, GROUNDS_ROAD_E = {616, 352};
const Spot RIVER_ENTRY = {612, 352};
const Spot FEN_ENTRY = {28, 248};
const Spot HERMIT_POS = {456, 232};
const Spot RIVER_JETTY = {232, 312};
const Spot PORTAL_SPOT = {80, 150};

static const int FERRY_TIED_X = 154, FERRY_LANE_X = 180, FERRY_Y = 172;   // tied at the village dock; the lane runs mid-river
static const int AWAY_SLOT0 = 64;   // away finds are numbered from here (their regrowth is in s.away.nodeReady)

// ------------------------------------------------------------------ small helpers
static void fillG(Map &m, int x0, int y0, int x1, int y1, uint8_t g) {
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) if (m.inside(x, y)) m.ground[y * m.w + x] = g;
}
static bool openAround(const Map &m, int tx, int ty) {
  // all eight neighbours walkable: something solid here can't cut the map in two
  for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) if (!m.free(tx + dx, ty + dy)) return false;
  return true;
}
// what a summoner calls up: imps, mostly; the King Under the Hill calls his dead
int summonFor(int def) {
  bool king = ENEMIES[def].sprite == SPR_CH_BARROW_KING;
  int r = -1;
  for (int q = 0; q < ENEMY_COUNT; q++) if (ENEMIES[q].sprite == (king ? SPR_CH_SKELETON : SPR_CH_BAT_IMP) && !ENEMIES[q].boss) { r = q; break; }
  return r;
}
static int bossOrdinal(int def) { int k = 0; for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) { if (i == def) return k; k++; } return -1; }
static int bossByOrdinal(int o) { int k = 0; for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) { if (k == o) return i; k++; } return -1; }
static int enemyNamed(const char *n) { for (int i = 0; i < ENEMY_COUNT; i++) if (!strcmp(ENEMIES[i].name, n)) return i; return -1; }

// breadth-first distances over walkable tiles (for the far end of a map, and spawn spots)
static uint16_t s_dist[MAX_TW * MAX_TH];
static int16_t s_q[MAX_TW * MAX_TH];
static void bfs(const Map &m, int sx, int sy) {
  for (int i = 0; i < m.w * m.h; i++) s_dist[i] = 0xFFFF;
  if (!m.free(sx, sy)) return;
  int qh = 0, qt = 0;
  s_dist[sy * m.w + sx] = 0; s_q[qt++] = (int16_t)(sy * m.w + sx);
  static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
  while (qh < qt) {
    int c = s_q[qh++], cx = c % m.w, cy = c / m.w;
    for (int k = 0; k < 4; k++) {
      int nx = cx + DX[k], ny = cy + DY[k];
      if (!m.free(nx, ny) || s_dist[ny * m.w + nx] != 0xFFFF) continue;
      s_dist[ny * m.w + nx] = (uint16_t)(s_dist[c] + 1);
      s_q[qt++] = (int16_t)(ny * m.w + nx);
    }
  }
}

// a find placed by hand or by the builders below: a = its NODES index, b = AWAY_SLOT0 + its slot
static void addFind(Map &m, int kind, int slot, int tx, int ty) {
  Obj &o = m.add(0, tx * TILE + TILE / 2, (ty + 1) * TILE, OK_NODE, 0, 0, 0, 0);
  o.a = (int16_t)kind; o.b = (int16_t)(AWAY_SLOT0 + slot);
}
static int nodesOfZone(int zone, int *out) { int n = 0; for (int i = 0; i < NODE_COUNT; i++) if (NODES[i].zone == zone) out[n++] = i; return n; }

// ------------------------------------------------------------------ the river
// A wide river runs north to south. The village is over on the far bank; the ferry lives there.
// On this side: the road from the keep, the old jetty, and the Hermit's cottage by the ford.
void buildRiver(Map &m) {
  m.id = MAP_AWAY; m.w = 40; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 515;
  fillG(m, 0, 0, 39, 29, G_GRASS);
  fillG(m, 0, 0, 7, 29, G_GRASS_B);              // the far bank
  for (int y = 0; y < 30; y++) {                  // the river, a little wavy
    int w0 = 8 + (y % 7 == 3 ? 1 : 0), w1 = 13 + (y % 9 == 5 ? -1 : 0);
    fillG(m, w0, y, w1, y, G_WATER);
  }
  // a dock on each bank, a tile out into the water. They don't face each other: the ferry
  // ties up at the village's and works the river from there
  fillG(m, 16, 21, 39, 22, G_DIRT);               // the road from the keep
  fillG(m, 14, 19, 15, 20, G_DIRT);               // down to our dock
  fillG(m, 13, 19, 14, 20, G_FLOOR);              // our dock
  fillG(m, 7, 9, 8, 10, G_FLOOR);                 // the village dock on the far bank
  fillG(m, 0, 9, 6, 10, G_DIRT);                  // the far road, to the village
  fillG(m, 24, 14, 29, 20, G_DIRT);               // the Hermit's yard
  // the Hermit's cottage and the Hermit
  m.add(SPR_B_COTTAGE, 432, 212, OK_DECOR, -2, -3, 2, -1);
  Obj &h = m.add(SPR_CH_HERMIT_STAFF, HERMIT_POS.x, HERMIT_POS.y, OK_NPC, 0, 0, 0, 0);
  h.a = 0; h.flip = true;
  m.add(SPR_W_FENCE_SHORT, 392, 300); m.add(SPR_W_FENCE_SHORT, 500, 300);
  m.add(SPR_W_BARREL, 488, 232, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_POTTED_PLANT, 404, 228);
  // the far side: the village's jetty, its lamp and signpost, trees
  m.add(SPR_W_LANTERN_POST, 104, 148, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_SIGN_B, 72, 140, OK_DECOR, 0, 0, 0, 0);
  static const uint16_t FAR[] = {SPR_W_TREE_OAK, SPR_W_TREE_ROUND, SPR_W_PINE, SPR_W_TREE_OAK_B, SPR_W_BUSH_ROUND};
  for (int y = 1; y < 30; y += 3) {
    if (y >= 7 && y <= 12) continue;
    int x = 12 + (int)(r.next() % 80);
    m.add(FAR[r.next() % 5], x, y * TILE + (int)(r.next() % 12), OK_DECOR, 0, -1, 0, 0);
  }
  // reeds along both banks
  for (int y = 0; y < 30; y++) {
    if (y < 18 || y > 21) { if (r.chance(0.55f)) m.add(SPR_W_HERB_REED, 14 * TILE + 4 + (int)(r.next() % 8), (y + 1) * TILE - 2); }
    if (y < 8 || y > 11) { if (r.chance(0.35f)) m.add(SPR_W_HERB_REED, 7 * TILE + 4 + (int)(r.next() % 6), (y + 1) * TILE - 2); }
  }
  // our bank: willows and the river's finds (seven spots, dealt round the four kinds)
  static const int SPOT[7][2] = {{19, 5}, {15, 8}, {15, 25}, {22, 26}, {17, 12}, {15, 3}, {20, 15}};
  int kinds[8]; int nk = nodesOfZone(4, kinds);
  // a fixed hand: willow, mint, mussels, kingfisher bank, then (0.7) the elder and the shingle, and a second willow
  static const int ORDER[7] = {0, 1, 2, 3, 4, 5, 0};
  for (int k = 0; k < 7; k++) addFind(m, kinds[ORDER[k] < nk ? ORDER[k] : k % nk], k, SPOT[k][0], SPOT[k][1]);
  static const uint16_t NEAR[] = {SPR_W_TREE_ROUND, SPR_W_TREE_TEAL, SPR_W_TREE_OAK, SPR_W_BUSH_GREEN, SPR_W_PINE};
  for (int gy = 0; gy < 30; gy += 2)
    for (int gx = 18; gx < 40; gx += 2) {
      int tx = gx + (int)(r.next() % 2), ty = gy + (int)(r.next() % 2);
      bool keep = (ty >= 12 && ty <= 23 && tx >= 18 && tx <= 33) || (ty >= 19 && ty <= 24) || tx >= 38;
      if (keep || !r.chance(tx > 33 || ty < 4 || ty > 25 ? 0.6f : 0.12f)) continue;
      bool near = false;
      for (int o = 0; o < m.nObj; o++) if (abs(m.objs[o].x / TILE - tx) <= 1 && abs((m.objs[o].y - 1) / TILE - ty) <= 1) near = true;
      if (near || m.ground[ty * m.w + tx] != G_GRASS) continue;
      m.add(NEAR[r.next() % 5], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0);
    }
  static const uint16_t SMALL[] = {SPR_W_FLOWER_PATCH, SPR_W_FLOWER_S, SPR_W_FLOWER_BLUE, SPR_W_SPROUT_TINY};
  for (int k = 0; k < 24; k++) {
    int x = 250 + (int)(r.next() % 380), y = 20 + (int)(r.next() % 440);
    if (m.ground[(y / TILE) * m.w + x / TILE] == G_GRASS) m.add(SMALL[r.next() % 4], x, y);
  }
  Obj &ex = m.add(NO_SPRITE, 39 * TILE + 4, RIVER_ENTRY.y + 8, OK_EXIT);
  ex.a = MAP_GROUNDS; ex.b = AW_RIVER; ex.hitW = 20; ex.hitH = 40;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the fen
// Causeways over the bog, black pools between, and at the far end the drowned church: only its
// walls and the stump of the bell tower stand out of the water.
void buildFen(Map &m) {
  m.id = MAP_AWAY; m.w = 48; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 9191;
  fillG(m, 0, 0, 47, 29, G_GRASS_B);
  // pools: a scatter of round ones
  for (int k = 0; k < 26; k++) {
    int cx = 4 + (int)(r.next() % 42), cy = 1 + (int)(r.next() % 28), rad = 2 + (int)(r.next() % 4);
    for (int y = cy - rad; y <= cy + rad; y++) for (int x = cx - rad; x <= cx + rad; x++)
      if (m.inside(x, y) && (x - cx) * (x - cx) + (y - cy) * (y - cy) <= rad * rad + 1) m.ground[y * m.w + x] = G_WATER;
  }
  // the drowned church stands in its own mere at the east end
  for (int y = 6; y <= 23; y++) for (int x = 38; x <= 47; x++) m.ground[y * m.w + x] = G_WATER;
  // the causeway: from the west edge, wandering east to the church island; three spurs off it
  int y = 15;
  for (int x = 0; x <= 40; x++) {
    fillG(m, x, y, x, y + 1, G_DIRT);
    if (x > 2 && x % 4 == 0) y = clampi(y + (int)(r.next() % 3) - 1, 9, 19);
  }
  fillG(m, 40, 13, 44, 17, G_DIRT);                // the island the bell tower stands on
  for (int k = 0; k < 4; k++) {
    int sx = 6 + k * 9, sy = 15, dir = (k & 1) ? 1 : -1;
    for (int st = 0; st < 30; st++) {
      if (!m.inside(sx, sy)) break;
      if (m.ground[sy * m.w + sx] != G_DIRT) fillG(m, sx, sy, sx + 1, sy, G_DIRT);
      if (r.chance(0.6f)) sy += dir; else sx += (int)(r.next() % 3) - 1;
      sx = clampi(sx, 3, 36); if (sy < 4 || sy > 25) break;   // dead ends inside the fen: the only way out is the road west
    }
  }
  // anything you couldn't walk to from the road goes back to the bog
  m.rebuildSolid();
  bfs(m, 0, 15);
  for (int i = 0; i < m.w * m.h; i++) if (s_dist[i] == 0xFFFF && m.ground[i] != G_WATER) m.ground[i] = G_WATER;
  // the church: broken walls standing in the water, and the bell tower's stump on its island
  m.add(SPR_W_WALL_LONG, 41 * TILE, 10 * TILE, OK_DECOR);
  m.add(SPR_W_WALL_BIT, 46 * TILE, 12 * TILE, OK_DECOR);
  m.add(SPR_W_WALL_BIT, 45 * TILE, 21 * TILE, OK_DECOR);
  m.add(SPR_W_WALL_LONG, 40 * TILE, 22 * TILE, OK_DECOR);
  m.add(SPR_W_OBELISK, 43 * TILE + 8, 14 * TILE, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_STATUE_BLUE, 44 * TILE + 8, 17 * TILE, OK_DECOR, 0, 0, 0, 0);
  m.rebuildSolid();
  // reeds at the water's edge, the odd dead tree, bushes
  for (int ty = 0; ty < m.h; ty++)
    for (int tx = 0; tx < m.w; tx++) {
      if (m.ground[ty * m.w + tx] != G_GRASS_B) continue;
      bool edge = false;
      for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++)
        if (m.inside(tx + dx, ty + dy) && m.ground[(ty + dy) * m.w + tx + dx] == G_WATER) edge = true;
      if (edge && r.chance(0.35f)) m.add(SPR_W_HERB_REED, tx * TILE + 8, (ty + 1) * TILE - 2);
    }
  // finds: nine spots, well spread, dealt round the fen's kinds
  int kinds[8]; int nk = nodesOfZone(5, kinds);
  int placed = 0;
  for (int tries = 0; tries < 800 && placed < 9 && nk; tries++) {
    int tx = 5 + (int)(r.next() % 34), ty = 1 + (int)(r.next() % 28);
    if (m.ground[ty * m.w + tx] != G_GRASS_B || !openAround(m, tx, ty)) continue;
    bool near = false;
    for (int o = 0; o < m.nObj; o++) if (m.objs[o].kind == OK_NODE && abs(m.objs[o].x / TILE - tx) <= 4 && abs((m.objs[o].y - 1) / TILE - ty) <= 3) near = true;
    if (near) continue;
    addFind(m, kinds[placed % nk], 7 + placed, tx, ty);
    m.rebuildSolid();
    placed++;
  }
  static const uint16_t TREES[] = {SPR_W_TREE_DEAD, SPR_W_TREE_DEAD_B, SPR_W_BUSH_TEAL, SPR_W_BUSH_C, SPR_W_TREE_DEAD};
  for (int k = 0; k < 60; k++) {
    int tx = 3 + (int)(r.next() % 36), ty = 1 + (int)(r.next() % 28);
    if (m.ground[ty * m.w + tx] != G_GRASS_B || !openAround(m, tx, ty)) continue;
    bool near = false;
    for (int o = 0; o < m.nObj; o++) if (abs(m.objs[o].x / TILE - tx) <= 1 && abs((m.objs[o].y - 1) / TILE - ty) <= 1) near = true;
    if (near) continue;
    m.add(TREES[r.next() % 5], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0);
    m.rebuildSolid();
  }
  Obj &ex = m.add(NO_SPRITE, 4, FEN_ENTRY.y + 8, OK_EXIT);
  ex.a = MAP_GROUNDS; ex.b = AW_FEN; ex.hitW = 20; ex.hitH = 40;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the mid-realm
// A new map each depth: a wandering walk carves two-wide paths through the nothing, with the odd
// chamber. You arrive at the start of the walk; the way down is at the far end.
void buildRealm(Map &m, int depth, uint32_t seed, Spot &entry, Spot &rift) {
  m.id = MAP_AWAY; m.w = 48; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = seed | 1;
  fillG(m, 0, 0, m.w - 1, m.h - 1, G_VOID);
  int band = ((depth - 1) / 5) % 4;
  static const uint8_t FLOOR[4] = {G_DARK, G_COBBLE_B, G_SAND, G_GRASS_B};
  uint8_t fl = FLOOR[band];
  static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
  int x = 22, y = 14, dir = (int)(r.next() % 4), carved = 0, target = m.w * m.h * 36 / 100;
  for (int step = 0; step < 30000 && carved < target; step++) {
    for (int dy = 0; dy < 2; dy++) for (int dx = 0; dx < 2; dx++) {
      int i = (y + dy) * m.w + x + dx;
      if (m.ground[i] == G_VOID) { m.ground[i] = fl; carved++; }
    }
    if (r.next() % 70 == 0) {   // a chamber
      int hw = 2 + (int)(r.next() % 3), hh = 1 + (int)(r.next() % 3);
      for (int cy = y - hh; cy <= y + hh; cy++) for (int cx = x - hw; cx <= x + hw; cx++)
        if (cx >= 1 && cy >= 1 && cx < m.w - 1 && cy < m.h - 1 && m.ground[cy * m.w + cx] == G_VOID) { m.ground[cy * m.w + cx] = fl; carved++; }
    }
    if (r.chance(0.28f)) dir = (int)(r.next() % 4);
    int nx = x + DX[dir], ny = y + DY[dir];
    if (nx < 1 || ny < 1 || nx > m.w - 3 || ny > m.h - 3) { dir = (int)(r.next() % 4); continue; }
    x = nx; y = ny;
  }
  m.rebuildSolid();
  bfs(m, 22, 14);
  int far = 22 + 14 * m.w; uint16_t fd = 0;
  for (int i = 0; i < m.w * m.h; i++) if (s_dist[i] != 0xFFFF && s_dist[i] > fd) { fd = s_dist[i]; far = i; }
  entry = {(int16_t)(22 * TILE + 16), (int16_t)(14 * TILE + 16)};
  rift = {(int16_t)((far % m.w) * TILE + 8), (int16_t)((far / m.w) * TILE + 14)};
  m.add(SPR_W_PORTAL_ARCH, rift.x, rift.y, OK_RIFT);
  if ((depth - 1) % 5 == 0) m.add(SPR_W_OBELISK, entry.x - 26, entry.y, OK_WAYSTONE);
  // caches: far from where you come in
  int caches = 2 + (depth % 3 == 0 ? 1 : 0);
  for (int tries = 0; tries < 2000 && caches; tries++) {
    int i = (int)(r.next() % (m.w * m.h));
    if (s_dist[i] == 0xFFFF || s_dist[i] < 14 || i == far) continue;
    int tx = i % m.w, ty = i / m.w;
    bool near = false;
    for (int o = 0; o < m.nObj; o++) if (abs(m.objs[o].x / TILE - tx) <= 3 && abs((m.objs[o].y - 1) / TILE - ty) <= 3) near = true;
    if (near) continue;
    Obj &c = m.add(SPR_W_CHEST_PURPLE, tx * TILE + 8, (ty + 1) * TILE - 1, OK_CACHE);
    c.a = 0;
    caches--;
  }
  // standing things, only where they can't block a path
  static const uint16_t DEC[4][4] = {
      {SPR_W_TREE_DEAD, SPR_W_TREE_DEAD_B, SPR_W_MUSHROOM_PURPLE, SPR_W_CRYSTAL_TINY},
      {SPR_W_ROCK_C, SPR_W_ROCK_E, SPR_W_OBELISK, SPR_W_STATUE_PURPLE},
      {SPR_W_CRYSTAL_PURPLE, SPR_W_CRYSTAL_BLUE, SPR_W_CRYSTAL_GREEN, SPR_W_SKULL_FLOWERS},
      {SPR_W_TREE_PINK_SMALL, SPR_W_TREE_DEAD_B, SPR_W_CRYSTAL_FLOWER, SPR_W_BUSH_PURPLE}};
  for (int k = 0; k < 90; k++) {
    int i = (int)(r.next() % (m.w * m.h));
    if (s_dist[i] == 0xFFFF || s_dist[i] < 3) continue;
    int tx = i % m.w, ty = i / m.w;
    if (!openAround(m, tx, ty)) continue;
    bool near = false;
    for (int o = 0; o < m.nObj; o++) if (abs(m.objs[o].x / TILE - tx) <= 1 && abs((m.objs[o].y - 1) / TILE - ty) <= 1) near = true;
    if (near) continue;
    m.add(DEC[band][r.next() % 4], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0);
    m.rebuildSolid();
  }
  static const uint16_t SMALL[] = {SPR_W_SPROUT_TINY, SPR_W_ROCK_S, SPR_W_FLOWER_S2, SPR_W_CRYSTAL_TINY};
  for (int k = 0; k < 40; k++) {
    int i = (int)(r.next() % (m.w * m.h));
    if (s_dist[i] == 0xFFFF) continue;
    m.add(SMALL[r.next() % 4], (i % m.w) * TILE + 4 + (int)(r.next() % 8), (i / m.w + 1) * TILE - 2);
  }
  m.rebuildSolid();
}

// ------------------------------------------------------------------ finds by the river and in the fen
int Game::objNode(const Obj &o) const { return o.b >= AWAY_SLOT0 ? o.a : nodeKind(o.b, o.a); }
bool Game::nodeReadyNow(const Obj &o) const {
  if (o.b >= AWAY_SLOT0) return s.away.nodeReady[(o.b - AWAY_SLOT0) & 15] == 0;
  return s.nodeReady[o.b] <= s.day;
}
int Game::nodeDaysLeft(const Obj &o) const {
  if (o.b >= AWAY_SLOT0) return s.away.nodeReady[(o.b - AWAY_SLOT0) & 15];
  return s.nodeReady[o.b] > s.day ? s.nodeReady[o.b] - s.day : 0;
}
void Game::nodeUsed(const Obj &o, int days) {
  if (o.b >= AWAY_SLOT0) s.away.nodeReady[(o.b - AWAY_SLOT0) & 15] = (uint8_t)days;
  else s.nodeReady[o.b] = (uint16_t)(s.day + days);
}

// ------------------------------------------------------------------ going and coming back
void Game::awayInit() {
  AwayState &a = s.away;
  if (a.init) return;
  a.init = 1;
  // an older save: credit the great creatures for the boss nights already behind it
  for (int k = 0; k < 6 && k < s.nights / 5; k++) a.bossesBeaten |= (uint8_t)(1 << k);
}

static void combatStats(Game &g) {
  g.wizMax = 40 + g.s.level * 6 + (g.s.research[RS_NIGHTHEART] ? 50 : 0);
  g.manaMax = 50 + (g.s.research[RS_MANA] ? 40 : 0) + (g.s.research[RS_STARGLASS] ? 60 : 0) + g.s.level * 3 +
              (g.s.research[RS_NIGHTHEART] ? 40 : 0);
}

// creatures of the fen: what lives in wet places, getting nastier as you grow
static const char *const FEN_FOLK[] = {"Ooze", "Wraith", "Walking Briar", "Wild Snapjaw", "Tall Wraith", "Eye Spider",
                                       "Violet Ghost", "Will-o'-the-Wisp", "Barrow Wight", "Redcap",
                                       "Bog Oak", "Winding-Sheet", "Jenny Greenteeth"};

static void placeWild(Game &g, int i, float x, float y, float hpK) {
  Enemy &e = g.en[i];
  e.x = x; e.y = y;
  e.maxHp = e.hp = ENEMIES[e.def].hp * hpK;
  e.homeX = e.goX = x; e.homeY = e.goY = y;
  e.aggro = false; e.wanderT = g.rng.f01() * 3;
}

void Game::enterAway(uint8_t kind, int depth) {
  awayInit();
  Map &m = maps[MAP_AWAY];
  bool deeper = kind == AW_REALM && awayKind == AW_REALM && cur == MAP_AWAY;
  for (auto &e : en) e.alive = false;
  for (auto &p : pr) p.alive = false;
  if (!deeper) for (auto &p : pk) p.alive = false;
  targetEnemy = -1; spellArmed = -1; realmBoss = -1;
  if (!deeper) { familiarT = 0; downT = 0; unseenT = 0; wayLit = false; }
  awayKind = kind;
  wild = kind == AW_FEN || kind == AW_REALM;
  Spot at = RIVER_ENTRY;
  if (kind == AW_RIVER) {
    buildRiver(m);
    ferryPhase = 0; ferryT = 3; ferryX = FERRY_TIED_X; ferryY = FERRY_Y; ferryOut = false;
  } else if (kind == AW_FEN) {
    buildFen(m);
    at = FEN_ENTRY;
    // the day's creatures: the same ones all day; the beaten ones stay beaten until tomorrow
    if (fenSpawnDay != s.day) {
      fenSpawnDay = s.day; nFenSpawn = 0;
      Rng r; r.s = s.day * 977u + 13;
      int tier = clampi(s.level / 2 - 3, 2, 5);   // level 12: up to tier 3; the barrow creatures from 16
      int roster[12], nr = 0;
      for (auto *nm : FEN_FOLK) { int d = enemyNamed(nm); if (d >= 0 && ENEMIES[d].tier <= tier && ENEMIES[d].tier >= tier - 3) roster[nr++] = d; }
      bfs(m, FEN_ENTRY.x / TILE, FEN_ENTRY.y / TILE);
      for (int tries = 0; tries < 3000 && nFenSpawn < 12 && nr; tries++) {
        int i = (int)(r.next() % (m.w * m.h));
        if (s_dist[i] == 0xFFFF || s_dist[i] < 10) continue;
        bool near = false;
        for (int k = 0; k < nFenSpawn; k++) if (abs(fenSpawn[k].x / TILE - i % m.w) + abs(fenSpawn[k].y / TILE - i / m.w) < 5) near = true;
        if (near) continue;
        FenSpawn &f = fenSpawn[nFenSpawn++];
        f.def = (uint8_t)roster[r.next() % nr]; f.x = (int16_t)((i % m.w) * TILE + 8); f.y = (int16_t)((i / m.w) * TILE + 12); f.dead = false;
      }
    }
    for (int k = 0; k < nFenSpawn; k++) {
      if (fenSpawn[k].dead) continue;
      int i = spawnEnemy(fenSpawn[k].def, fenSpawn[k].x, fenSpawn[k].y);
      if (i < 0) continue;
      placeWild(*this, i, fenSpawn[k].x, fenSpawn[k].y, 0.8f + s.level * 0.03f);
      en[i].slot = (int8_t)k;
    }
  } else {
    if (!deeper) {
      // a fresh trip
      memset(nightLoot, 0, sizeof(nightLoot)); memset(tripLost, 0, sizeof(tripLost));
      nightKills = nightGold = 0; tripGoldLost = 0;
      s.away.realmDay = s.day;
    }
    realmDepth = depth;
    if (realmDepth > s.away.deepest) s.away.deepest = (uint8_t)clampi(realmDepth, 0, 250);
    realmSeed = rng.next() ^ (uint32_t)(depth * 2654435761u);
    Spot rift;
    buildRealm(m, depth, realmSeed, at, rift);
    // what lives here: deeper is older and worse
    int band = clampi(depth / 4, 0, 5);
    float hpK = 1.0f + depth * 0.08f;
    bfs(m, at.x / TILE, at.y / TILE);
    int n = clampi(6 + depth, 6, 24);
    Rng r; r.s = realmSeed * 31 + 7;
    for (int tries = 0; tries < 4000 && n; tries++) {
      int i = (int)(r.next() % (m.w * m.h));
      if (s_dist[i] == 0xFFFF || s_dist[i] < 9) continue;
      int def = -1;
      for (int t = 0; t < 60 && def < 0; t++) {
        int e = (int)(r.next() % ENEMY_COUNT);
        if (ENEMIES[e].boss || ENEMIES[e].ability == EA_THIEF) continue;
        // the realm's own (tier 6) live at every depth past the first few; the rest come in bands
        if (ENEMIES[e].tier == 6 ? depth < 6 : (ENEMIES[e].tier > band || ENEMIES[e].tier < band - 2)) continue;
        def = e;
      }
      if (def < 0) continue;
      float x = (i % m.w) * TILE + 8, y = (i / m.w) * TILE + 12;
      int k = spawnEnemy(def, x, y);
      if (k < 0) break;
      placeWild(*this, k, x, y, hpK);
      n--;
    }
    // every fifth depth a guardian holds the way down
    if (depth % 5 == 0) {
      // the first three, then (0.7) the King Under the Hill and the Warden of the Ways, then the rest
      static const int GORD[8] = {0, 1, 2, 6, 7, 3, 4, 5};
      int nb = 0; for (int q = 0; q < ENEMY_COUNT; q++) if (ENEMIES[q].boss) nb++;
      int o = GORD[(depth / 5 - 1) % 8];
      int b = bossByOrdinal(o < nb ? o : (depth / 5 - 1) % 6);
      // it stands on the way down itself (18px below could be over the void)
      int k = b >= 0 ? spawnEnemy(b, rift.x, rift.y) : -1;
      if (k >= 0) { placeWild(*this, k, rift.x, rift.y, 0.5f + depth * 0.06f); realmBoss = (int8_t)k; }
    }
    // the glimmer, if you fell here last time
    if (s.away.glimDepth == depth) {
      for (int tries = 0; tries < 2000; tries++) {
        int i = (int)(r.next() % (m.w * m.h));
        if (s_dist[i] == 0xFFFF || s_dist[i] < 12) continue;
        Obj &g = m.add(NO_SPRITE, (i % m.w) * TILE + 8, (i / m.w) * TILE + 14, OK_GLIMMER);
        g.hitW = 20; g.hitH = 24;
        break;
      }
    }
  }
  if (wild && !deeper) { combatStats(*this); wizHp = wizMax; mana = manaMax; for (int i = 0; i < SP_COUNT; i++) spellCd[i] = 0; }
  enterMap(MAP_AWAY, at.x, at.y);
  if (kind == AW_REALM) {
    char b[48]; snprintf(b, sizeof(b), "The Mid-Realm - depth %d", depth);
    say(b);
    if (depth > 1 && (depth - 1) % 5 == 0) toast("A waystone. You can begin here next time.");
    if (s.away.glimDepth == depth) toast("Something of yours glimmers here.");
  }
}

void Game::leaveAway(bool died) {
  bool realm = awayKind == AW_REALM;
  if (realm) {
    if (died) {
      // half of everything found this trip is left behind, in a glimmer at this depth
      memset(tripLost, 0, sizeof(tripLost));
      int keepIdx[6], nk = 0;
      for (int i = 1; i < IT_COUNT; i++) {
        if (!nightLoot[i]) continue;
        int l = (nightLoot[i] + 1) / 2;
        if (l > s.inv[i]) l = s.inv[i];
        tripLost[i] = (uint16_t)l;
        s.inv[i] -= l;
      }
      tripGoldLost = nightGold / 2;
      addGold(-tripGoldLost);
      // the six most valuable kinds go into the glimmer (the rest are simply gone)
      for (int k = 0; k < 6; k++) {
        int best = -1, bv = 0;
        for (int i = 1; i < IT_COUNT; i++) {
          if (!tripLost[i]) continue;
          bool used = false; for (int q = 0; q < nk; q++) if (keepIdx[q] == i) used = true;
          if (used) continue;
          int v = (ITEMS[i].value + 1) * tripLost[i];
          if (v > bv) { bv = v; best = i; }
        }
        if (best < 0) break;
        keepIdx[nk++] = best;
      }
      memset(s.away.glimItem, 0, sizeof(s.away.glimItem)); memset(s.away.glimN, 0, sizeof(s.away.glimN));
      for (int k = 0; k < nk; k++) { s.away.glimItem[k] = (uint8_t)keepIdx[k]; s.away.glimN[k] = (uint8_t)clampi(tripLost[keepIdx[k]], 0, 255); }
      s.away.glimGold = (uint16_t)clampi(tripGoldLost, 0, 65535);
      s.away.glimDepth = (nk || tripGoldLost) ? (uint8_t)realmDepth : 0;
      summaryKind = 2;
    } else summaryKind = 1;
    // anything still lying about comes with you if you walked out; it's lost if you fell
    for (auto &p : pk) if (p.alive) {
      p.alive = false;
      if (died) continue;
      if (p.gold) { addGold(p.gold); nightGold += p.gold; }
      if (p.item) { s.inv[p.item] += p.n; nightLoot[p.item] += p.n; learn(p.item); }
    }
  }
  for (auto &e : en) e.alive = false;
  for (auto &p : pr) p.alive = false;
  for (auto &p : pk) p.alive = false;
  familiarT = 0; downT = 0; spellArmed = -1; targetEnemy = -1;
  wild = false;
  uint8_t was = awayKind;
  awayKind = AW_NONE;
  if (was == AW_RIVER) enterMap(MAP_GROUNDS, GROUNDS_ROAD_W.x + 16, GROUNDS_ROAD_W.y);
  else if (was == AW_FEN) enterMap(MAP_GROUNDS, GROUNDS_ROAD_E.x - 16, GROUNDS_ROAD_E.y);
  else {
    enterMap(MAP_GROUNDS, PORTAL_SPOT.x, PORTAL_SPOT.y);
    panel = P_SUMMARY;
    plat::sound(died ? SND_FAIL : SND_DOOR);
  }
  saveGame();
}

bool Game::roadEnd(int which) {
  awayInit();
  if (night) return false;
  if (which == AW_RIVER) {
    if (s.level < 4) { toast("The road runs on to the river. No call to go yet. (Level 4)"); return false; }
    enterAway(AW_RIVER);
    return true;
  }
  if (which == AW_FEN) {
    if (!s.away.fenOpen) {
      toast(s.level < 12 ? "The east road sinks into the fen. Nobody goes that way now." : "The fen road's unlit. The hermit at the ford may know a way.");
      return false;
    }
    enterAway(AW_FEN);
    return true;
  }
  return false;
}

bool Game::realmUnlockedFor(const char **why) const {
  static char b[96];
  if (s.away.realmOpen) { *why = nullptr; return true; }
  if (s.level < 20) { *why = "The arch hums. Something waits beyond it. (Level 20)"; return false; }
  int beaten = 0; for (int k = 0; k < 6; k++) beaten += (s.away.bossesBeaten >> k) & 1;
  if (beaten < 6) { snprintf(b, sizeof(b), "Beat each of the six great creatures first. (%d of 6)", beaten); *why = b; return false; }
  if (!have(IT_MIRROR)) { *why = "You'd need a Black Mirror to see the way through."; return false; }
  *why = nullptr;
  return false;   // ready for the Opening Night, not open yet
}

// ------------------------------------------------------------------ fighting by day
void Game::woundWizard(float dmg) {
  if (downT > 0) return;
  wizHp -= dmg;
  plat::sound(SND_HURT);
  if (wizHp <= 0 && wild && awayKind == AW_REALM && have(IT_ELIXIRVITAE)) {
    takeItem(IT_ELIXIRVITAE, 1);
    wizHp = wizMax;
    addFx(FX_RING, wiz.x, wiz.y - 10, 0xFFE0, nullptr, 0.8f);
    say("The elixir picks you up again");
    plat::sound(SND_LEVEL);
    return;
  }
  if (wizHp <= 0) { wizHp = 0; downT = 6; wiz.moving = false; say("The wizard is down!"); }
}

void Game::updateWild(float dt) {
  Map &m = maps[cur];
  bool realm = awayKind == AW_REALM;
  float dmgK = realm ? 1.0f + realmDepth * 0.025f : 0.8f + s.level * 0.01f;
  mana = clampf(mana + dt * manaRegen(), 0, manaMax);
  if (unseenT > 0) unseenT -= dt;
  bool gone = hiddenFromFoes();   // down, or hidden by fern seed: either way they can't see him
  if (downT <= 0 && nearestEnemy(wiz.x, wiz.y, 70) < 0) wizHp = fminf(wizMax, wizHp + dt * 4);
  for (int i = 0; i < SP_COUNT; i++) if (spellCd[i] > 0) spellCd[i] -= dt;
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
    float spd = d.speed * 0.9f * (e.small ? 1.2f : 1.0f);
    if (e.slowT > 0) { e.slowT -= dt; spd *= e.slowK; }
    e.atkT -= dt; e.abilT -= dt; e.rangedT -= dt; e.wanderT -= dt;
    float dw2 = dist2(e.x, e.y, wiz.x, wiz.y);
    // noticing the wizard, and giving up on him
    if (!e.aggro && !gone && dw2 < (d.boss ? 130 * 130 : 86 * 86)) {
      e.aggro = true;
      for (auto &o : en) if (o.alive && !o.aggro && dist2(o.x, o.y, e.x, e.y) < 50 * 50) o.aggro = true;   // they call to each other
    }
    if (e.aggro && (gone || dist2(e.x, e.y, e.homeX, e.homeY) > 260 * 260 || dw2 > 200 * 200)) {
      e.aggro = false; e.engaged = false; e.goX = e.homeX; e.goY = e.homeY;
      e.hp = fminf(e.maxHp, e.hp + e.maxHp * 0.3f);
    }
    // abilities on a timer, only once roused
    if (e.aggro && e.abilT <= 0) {
      e.abilT = 4 + rng.f01() * 2;
      if (d.ability == EA_HEAL) {
        for (auto &o : en) if (o.alive && dist2(o.x, o.y, e.x, e.y) < 60 * 60) o.hp = fminf(o.maxHp, o.hp + 10 * dmgK);
        addFx(FX_RING, e.x, e.y - 8, 0x87F0, nullptr, 0.5f);
      } else if (d.ability == EA_SUMMON) {
        int bat = summonFor(e.def);
        for (int k = 0; k < 2 && bat >= 0; k++) { int b = spawnEnemy(bat, e.x - 10 + k * 20, e.y, true); if (b >= 0) { en[b].aggro = true; en[b].homeX = e.homeX; en[b].homeY = e.homeY; } }
      } else if (d.ability == EA_BEAM && dw2 < 160 * 160) {
        addFx(FX_BOLT_LINE, e.x, e.y - 30, 0xF800, nullptr, 0.5f, wiz.x, wiz.y - 10); woundWizard(10 * dmgK);
      } else if (d.ability == EA_FREEZE && dw2 < 70 * 70) {
        addFx(FX_RING, e.x, e.y - 8, 0xBFFF, nullptr, 0.6f); woundWizard(6 * dmgK);
      }
    }
    // ranged ones keep their distance and shoot
    if (e.aggro && d.ability == EA_RANGED && !gone && e.rangedT <= 0 && dw2 < 100 * 100) {
      shoot(e.x, e.y - 12, wiz.x, wiz.y - 10, 110, d.dmg * dmgK, 1, true);
      e.rangedT = 1.6f;
    }
    // close in and fight
    bool melee = d.ability != EA_RANGED && d.ability != EA_THIEF;
    if (e.engaged && (gone || dw2 > 22 * 22)) e.engaged = false;
    if (!e.engaged && e.aggro && melee && !gone && dw2 < 14 * 14 && engagedN < 3) { e.engaged = true; engagedN++; }
    if (e.engaged) {
      if (e.atkT <= 0) {
        e.atkT = 1.1f;
        if (d.ability == EA_EXPLODE) { woundWizard(d.dmg * dmgK); addFx(FX_BURST, e.x, e.y, 0xFD20, nullptr, 0.6f); plat::sound(SND_BOOM); e.hp = 0.5f; hurtEnemy(i, 1, false); }
        else woundWizard(d.dmg * 0.6f * dmgK);
      }
      e.flip = wiz.x < e.x;
      continue;
    }
    // where to go: the wizard, a spot near home, or (ranged) a little way off him
    float tx, ty;
    if (e.aggro && !gone) {
      tx = wiz.x; ty = wiz.y;
      if (d.ability == EA_RANGED && dw2 < 60 * 60) { tx = e.x + (e.x - wiz.x); ty = e.y + (e.y - wiz.y); }
    } else {
      if (e.wanderT <= 0) {
        e.wanderT = 2.5f + rng.f01() * 4;
        e.goX = e.homeX + rng.range(-40, 40); e.goY = e.homeY + rng.range(-30, 30);
      }
      tx = e.goX; ty = e.goY; spd *= 0.45f;
    }
    float mx = tx - e.x, my = ty - e.y, ml = sqrtf(mx * mx + my * my);
    if (ml < 3) continue;
    float sx = mx / ml * spd * dt, sy = my / ml * spd * dt;
    bool fly = d.ability == EA_FLY || d.ability == EA_GHOST;
    auto okAt = [&](float x, float y) { return fly || m.free((int)x / TILE, (int)(y - 2) / TILE); };
    if (okAt(e.x + sx, e.y + sy)) { e.x += sx; e.y += sy; }
    else if (okAt(e.x + sx, e.y)) e.x += sx;
    else if (okAt(e.x, e.y + sy)) e.y += sy;
    else if (!e.aggro) e.wanderT = 0;   // bumped into something: pick somewhere else
    e.x = clampf(e.x, 4, m.w * TILE - 4); e.y = clampf(e.y, 8, m.h * TILE - 2);
    if (fabsf(mx) > 1) e.flip = mx < 0;
  }
  fightStep(dt);
  for (auto &f : fx) if (f.alive) { f.t += dt; if (f.t >= f.life) f.alive = false; }
  // down: in the fen you come round at the edge, a little the worse for wear; in the mid-realm
  // you're thrown out through the portal
  if (downT > 0) {
    if (realm) { leaveAway(true); return; }
    for (auto &e : en) if (e.alive) { e.aggro = false; e.engaged = false; e.x = e.homeX; e.y = e.homeY; }
    downT = 0; wizHp = wizMax * 0.6f;
    enterMap(MAP_AWAY, FEN_ENTRY.x, FEN_ENTRY.y);
    toast("You come round at the fen's edge, soaked.");
    advanceClock(60);
  }
}

// loot from a creature beaten by day
void Game::wildKill(int i) {
  Enemy &e = en[i];
  const EnemyDef &d = ENEMIES[e.def];
  bool realm = awayKind == AW_REALM;
  if (e.slot >= 0 && awayKind == AW_FEN && e.slot < nFenSpawn) fenSpawn[e.slot].dead = true;
  if (realm && i == realmBoss) realmBoss = -1;
  auto drop = [&](int item, int n, float dx) {
    for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x + dx; p.y = e.y - 2; p.item = (uint8_t)item; p.n = (uint8_t)n; p.t = 0; return; }
  };
  float lens = realm && s.research[RS_NIGHTLENS] ? 1.25f : 1.0f;
  int gold = e.small ? 0 : (realm ? 2 + realmDepth + d.tier * 2 : 1 + d.tier * 2) + (d.boss ? 40 + realmDepth * 8 : 0);
  if (gold) for (auto &p : pk) if (!p.alive) { p = Pickup(); p.alive = true; p.x = e.x; p.y = e.y; p.gold = (int16_t)gold; p.t = 0; break; }
  if (d.drop && rng.chance(fminf(1.0f, (e.small ? d.dropChance * 0.3f : d.dropChance) * 1.5f * lens))) drop(d.drop, 1, 8);
  if (!e.small) {
    if (realm) {
      if (rng.chance(fminf(0.9f, (0.25f + realmDepth * 0.01f) * lens))) drop(IT_NIGHTGLASS, 1, -8);
    } else {
      float r = rng.f01();
      bool wisp = d.sprite == SPR_CH_JELLY_GHOST;
      if (r < 0.10f) drop(IT_BELLBRONZE, 1, -8);
      else if (r < (wisp ? 0.8f : 0.4f)) drop(IT_WISPLIGHT, 1, -8);
    }
  }
  if (d.boss) {
    s.away.bossesBeaten |= (uint8_t)(1 << clampi(bossOrdinal(e.def), 0, 7));
    drop(IT_NIGHTHEART, 1, 0);
    if (d.drop) drop(d.drop, 1, 14);
    char b[48]; snprintf(b, sizeof(b), "%s is defeated!", d.name);
    say(b);
    plat::sound(SND_LEVEL);
    addRenown(20 + d.tier * 10);
    toast("The way down is open.");
  } else if (!e.small) addRenown(1 + (d.tier >= 3 ? 1 : 0));
}

// ------------------------------------------------------------------ the river's ferry
// The ferryman works most days. He ties up on the village side, takes a villager or two aboard,
// poles out into the stream and off down (or up) the river, and comes back a while later. He
// never lands this side: running water and wizards, he says, and the village likes it that way.
static bool ferrymanWorking(const Game &g) {
  uint32_t h = (uint32_t)g.s.day * 2654435761u;
  return ((h >> 16) % 10) < 7 && g.s.minute >= 8 * 60 && g.s.minute < 17.5f * 60;
}
void Game::updateFerry(float dt) {
  bool working = ferrymanWorking(*this);
  ferryT -= dt;
  float sp = 26 * dt;
  auto toward = [&](float x, float y) {
    float dx = x - ferryX, dy = y - ferryY, d = sqrtf(dx * dx + dy * dy);
    if (d <= sp) { ferryX = x; ferryY = y; return true; }
    ferryX += dx / d * sp; ferryY += dy / d * sp; return false;
  };
  static int8_t dirY = 1;
  switch (ferryPhase) {
    case 0:   // tied up at the village jetty
      ferryOut = false;
      if (!working) { ferryFolk[0] = ferryFolk[1] = 0; ferryT = 5; break; }
      if (ferryT <= 0) {
        // a passenger or two from the village
        static const uint16_t FOLK[] = {SPR_CH_NELL, SPR_CH_MARA, SPR_CH_FARMER, SPR_CH_BAKER, SPR_CH_GRANNY, SPR_CH_BOY,
                                        SPR_CH_FARMWIFE, SPR_CH_VILLAGE_WIFE, SPR_CH_HOOD_VILLAGER, SPR_CH_ROSA};
        int n = rng.range(1, 2);
        ferryFolk[0] = (uint8_t)rng.range(1, 10); ferryFolk[1] = n > 1 ? (uint8_t)rng.range(1, 10) : 0;
        (void)FOLK;
        ferryPhase = 1; dirY = rng.chance(0.5f) ? 1 : -1;
      }
      break;
    case 1: ferryOut = true; if (toward(FERRY_LANE_X, FERRY_Y)) ferryPhase = 2; break;   // out into the stream
    case 2: if (toward(FERRY_LANE_X, dirY > 0 ? 30 * TILE + 40 : -40)) { ferryPhase = 3; ferryT = 8 + rng.f01() * 14; } break;
    case 3: ferryOut = false; if (ferryT <= 0) { ferryPhase = 4; ferryFolk[0] = (uint8_t)(rng.chance(0.6f) ? rng.range(1, 10) : 0); ferryFolk[1] = 0; } break;
    case 4: ferryOut = true; if (toward(FERRY_LANE_X, FERRY_Y)) ferryPhase = 5; break;
    case 5: if (toward(FERRY_TIED_X, FERRY_Y)) { ferryPhase = 0; ferryT = 10 + rng.f01() * 20; ferryFolk[0] = ferryFolk[1] = 0; } break;
  }
}

bool Game::tapFerry(float wx, float wy) {
  if (cur != MAP_AWAY || awayKind != AW_RIVER || ferryPhase == 3) return false;
  if (fabsf(wx - ferryX) > 24 || wy < ferryY - 46 || wy > ferryY + 8) return false;
  if (ferrymanWorking(*this)) talkFerryman();
  else toast("The ferry's tied up on the far bank. Nobody's poling it today.");
  return true;
}

// ------------------------------------------------------------------ drawing the away places
static const uint16_t FERRY_FOLK_SPR[] = {0, SPR_CH_NELL, SPR_CH_MARA, SPR_CH_FARMER, SPR_CH_BAKER, SPR_CH_GRANNY, SPR_CH_BOY,
                                          SPR_CH_FARMWIFE, SPR_CH_VILLAGE_WIFE, SPR_CH_HOOD_VILLAGER, SPR_CH_ROSA};
void Game::drawAway() {
  if (cur != MAP_AWAY) return;
  int cx = (int)floorf(camX), cy = (int)floorf(camY);
  if (awayKind == AW_RIVER && ferryPhase != 3) {
    int x = (int)ferryX - cx, y = (int)ferryY - cy;
    bool working = ferrymanWorking(*this);
    // passengers and the ferryman stand in the boat; the hull hides their legs
    for (int k = 0; k < 2; k++) if (ferryFolk[k]) gfx.sprFeet(FERRY_FOLK_SPR[ferryFolk[k]], x - 6 + k * 10, y + 2, k == 1, gfx.lutWorld);
    if (working) {
      gfx.sprFeet(SPR_CH_CUTTHROAT, x + 12, y + 2, true, gfx.lutWorld);
      int bob = (int)(sinf(tsec * 2) * 3);
      gfx.line(x + 18, y - 34 + bob, x + 22, y + 8, rgb565(120, 90, 60));
    }
    uint16_t hull = rgb565(96, 64, 40), rim = rgb565(60, 38, 24);
    gfx.fill(x - 18, y - 3, 36, 7, hull);
    gfx.fill(x - 18, y - 4, 36, 2, rim);
    gfx.fill(x - 21, y - 2, 3, 4, hull); gfx.fill(x + 18, y - 2, 3, 4, hull);
    gfx.fill(x - 16, y + 4, 32, 1, rgb565(150, 190, 210));   // the wake
  }
  if (awayKind == AW_REALM) {
    Map &m = maps[cur];
    for (int k = 0; k < m.nObj; k++) {
      Obj &o = m.objs[k];
      if (o.kind != OK_GLIMMER) continue;
      int x = o.x - cx, y = o.y - cy - 10 + (int)(sinf(tsec * 3) * 2);
      gfx.glow(x, y, 16, 255, 220, 120, 160);
      uint16_t c = ((int)(tsec * 5) & 1) ? 0xFFE0 : 0xFFFF;
      gfx.fill(x - 1, y - 5, 2, 11, c); gfx.fill(x - 5, y - 1, 11, 2, c);
    }
  }
}

// ------------------------------------------------------------------ the hermit and the ferryman
static const char *const HERMIT_HELLO[] = {
    "Ah. The keeper. Sit, if you like. The river won't mind.",
    "You walk like a man who's been up all night. Fighting, I expect.",
    "The kingfisher's been by twice today. That's luck for somebody.",
    "Mind the jetty boards. The third one bites.",
    "I was a scholar once. Now I'm mostly a heron with opinions."};
static const char *const GOSSIP[] = {
    "The miller says the river ran warm on Tuesday. The miller says a lot of things.",
    "Mara's had her cart mended. Third time this year. Something keeps chewing the wheels.",
    "There's a new bell for the chapel coming up from the coast. They're nervous about bells, after the fen.",
    "The Ashby children have a song about you. It's mostly about your hat.",
    "The baker's courting the blacksmith. Everyone knows but the blacksmith.",
    "Lights on the far road again last night. Nobody went to look. Very sensible.",
    "Somebody's been leaving milk out for the river. The river's been drinking it.",
    "The squire's gone to town for a lawsuit about a goose. The goose is winning."};
static const char *const FERRY_SHOUT[] = {
    "Morning, wizard! No, I'm not coming over. You know why.",
    "Fares are up a penny! Not for you. You'd have to get in the boat first.",
    "Got Granny Bell aboard yesterday. She asked after you. Then she asked after your hat.",
    "River's high. Something big went under the boat at dawn. Polite about it, mind.",
    "Hoy! The village says thanks for the lanterns. Well. Some of the village.",
    "Mind yourself out east. The fen eats boots."};

void Game::makeRumour() {
  if (rumourDay == s.day) return;
  rumourDay = s.day;
  uint32_t h = (uint32_t)s.day * 2246822519u + 77;
  int pick = (int)((h >> 8) % 6);
  for (int tries = 0; tries < 6; tries++, pick = (pick + 1) % 6) {
    if (pick == 0) {   // the next great creature
      int n = s.nights, next = n; while ((next + 1) % 5) next++;
      int nb = 0; for (int i = 0; i < ENEMY_COUNT; i++) if (ENEMIES[i].boss) nb++;
      int b = bossByOrdinal(((next + 1) / 5 - 1) % (nb ? nb : 1));
      if (b < 0) continue;
      int in = next - n + 1;
      const char *note = ENEMIES[b].note; if (!strncmp(note, "BOSS. ", 6)) note += 6;
      snprintf(rumour, sizeof(rumour), "The crows say something big comes %s: %s. %s",
               in <= 1 ? "tonight" : (in == 2 ? "tomorrow night" : "in a few nights"), ENEMIES[b].name, note);
      return;
    }
    if (pick == 1) {   // something growing you're short of
      int zones = 1 | (s.research[RS_DEEPWOOD] ? 2 : 0) | (s.research[RS_HOLLOW] ? 4 : 0) | (s.research[RS_BARROW] ? 8 : 0);
      static const char *const WHERE[] = {"at the forest edge", "in the deep wood", "in the crystal hollow", "out on the barrow downs"};
      int best = -1, bh = 9999;
      for (int i = 0; i < NODE_COUNT; i++) if (NODES[i].zone < 4 && ((zones >> NODES[i].zone) & 1) && have(NODES[i].item) < bh) { bh = have(NODES[i].item); best = i; }
      if (best < 0) continue;
      char nm[32]; snprintf(nm, sizeof(nm), "%s", NODES[best].name);
      if (strncmp(nm, "St ", 3)) nm[0] = (char)(nm[0] >= 'A' && nm[0] <= 'Z' ? nm[0] + 32 : nm[0]);
      snprintf(rumour, sizeof(rumour), "There's %s to be had %s just now, and you looked short of %s.", nm,
               WHERE[NODES[best].zone], ITEMS[NODES[best].item].name);
      return;
    }
    if (pick == 2) {   // someone on the road who hasn't been in yet
      int t = visitorTier(), best = -1;
      for (int v = 0; v < VISITOR_COUNT; v++) if (VISITORS[v].kind == VK_REQUEST && VISITORS[v].tier <= t && !metVisitor(v)) { best = v; if (rng.chance(0.4f)) break; }
      if (best < 0) continue;
      learn(VISITORS[best].want);
      snprintf(rumour, sizeof(rumour), "%s was asking the way to your tower. After %s, if I'm any judge.",
               VISITORS[best].name, ITEMS[VISITORS[best].want].name);
      return;
    }
    if (pick == 3 && s.away.fenOpen) {
      static const char *const FOLK[] = {"Will-o'-the-Wisp", "Barrow Wight", "Violet Ghost", "Redcap", "Tall Wraith"};
      snprintf(rumour, sizeof(rumour), "Out by the drowned church they've seen a %s. They carry bits of the old bell, the fen folk say.",
               FOLK[(h >> 3) % 5]);
      return;
    }
    if (pick == 4 && s.level >= 17 && !s.away.realmOpen) {
      int beaten = 0; for (int k = 0; k < 6; k++) beaten += (s.away.bossesBeaten >> k) & 1;
      snprintf(rumour, sizeof(rumour), "That arch on your grounds goes somewhere. Beat the six great ones (you've had %d), "
               "bring a black mirror, and hold it open one night. Then it's yours.", beaten);
      return;
    }
    if (pick == 5) { snprintf(rumour, sizeof(rumour), "%s", GOSSIP[(h >> 5) % 8]); return; }
  }
  snprintf(rumour, sizeof(rumour), "%s", GOSSIP[(h >> 5) % 8]);
}

static void npcOpt(Dialog &d, const char *t, uint8_t act, bool ok = true) {
  if (d.nOpt >= 3) return;
  strncpy(d.opt[d.nOpt], t, 27); d.opt[d.nOpt][27] = 0;
  d.act[d.nOpt] = act; d.optOk[d.nOpt] = ok; d.nOpt++;
}

void Game::talkHermit() {
  awayInit();
  memset(&dlg, 0, sizeof(dlg));
  dlg.visitor = -2;
  dlg.portrait = SPR_PT_HERMIT_STAFF;
  snprintf(dlg.name, sizeof(dlg.name), "Ambrose, hermit of the ford");
  snprintf(dlg.text, sizeof(dlg.text), "%s", HERMIT_HELLO[s.day % 5]);
  npcOpt(dlg, "Barter", DA_BARTER);
  npcOpt(dlg, "Any news?", DA_RUMOUR);
  npcOpt(dlg, "Any work?", DA_WORK);
  panel = P_DIALOG;
  wiz.flip = wiz.x > HERMIT_POS.x;
}

void Game::talkFerryman() {
  awayInit();
  memset(&dlg, 0, sizeof(dlg));
  dlg.visitor = -3;
  dlg.portrait = SPR_PT_CUTTHROAT;
  snprintf(dlg.name, sizeof(dlg.name), "Wat, the ferryman (shouting)");
  uint32_t h = (uint32_t)s.day * 40503u + (uint32_t)s.minute;
  if (s.away.ferryDay8 != (s.day & 255) && (h % 10) < 5) {
    // now and then something from the village, thrown across
    static const uint8_t PARCEL[] = {IT_APPLE, IT_PUMPKIN, IT_REDBERRY, IT_GRAPES, IT_SEED_PUMPKIN, IT_SEED_SAGE, IT_AMBER};
    // past the opening of the door, the river gives up the odd lost thing, and Wat throws it over
    static const uint8_t FISHED[] = {IT_CORNDOLLY, IT_BRASSKEY, IT_HAZELROD, IT_COLOURS, IT_SPYGLASS};
    if (s.level >= 20 && portalFeats() >= 4 && (h / 10) % 4 == 0) {
      int it = FISHED[(h / 40) % 5];
      addItem(it, 1); learn(it);
      snprintf(dlg.text, sizeof(dlg.text), "Catch! Fished this out by the weir. Somebody'll be missing it. (A %s.)", ITEMS[it].name);
    } else {
    int it = PARCEL[h % 7], n = it == IT_AMBER ? 1 : 2;
    addItem(it, n);
    snprintf(dlg.text, sizeof(dlg.text), "Catch! From Mara, she says you'll know what for. (%d %s.)", n, ITEMS[it].name);
    }
    s.away.ferryDay8 = (uint8_t)(s.day & 255);
  } else {
    snprintf(dlg.text, sizeof(dlg.text), "%s", (h & 1) ? FERRY_SHOUT[(h >> 1) % 6] : GOSSIP[(h >> 3) % 8]);
  }
  npcOpt(dlg, "Wave", DA_CLOSE);
  panel = P_DIALOG;
}

// the hermit's errands: something you can lay hands on at your level, a few days to do it
static void makeJob(Game &g) {
  AwayState &a = g.s.away;
  static const uint8_t POOL[] = {IT_SAGE, IT_REDBERRY, IT_TANCAP, IT_REDCAP, IT_APPLE, IT_MINT, IT_WILLOW, IT_PUMPKIN,
                                 IT_BONE, IT_NIGHTBERRY, IT_MOONFLOWER, IT_GLOWCAP, IT_VIOLETCAP, IT_AMBER, IT_QUARTZ,
                                 IT_FEATHER, IT_PEARL, IT_KINGFISHER, IT_SKULL, IT_ECTO, IT_EMBER, IT_SUNBLOOM, IT_FIREBLOOM,
                                 IT_EARTHSTAR, IT_ELFCUP, IT_WOLFSBANE, IT_YEW, IT_SUNDEW, IT_BOGMYRTLE,
                                 IT_MUGWORT, IT_ELDERBERRY, IT_HAGSTONE, IT_WORMWOOD, IT_WOLFTOOTH, IT_POPPY, IT_DECEIVER,
                                 IT_HENBANE, IT_BOGOAK, IT_GRAVELINEN, IT_FERNSEED, IT_DRAGONBLOOD, IT_PELT};
  static const uint8_t MINL[] = {1, 1, 1, 1, 1, 4, 4, 1, 1, 2, 2, 3, 3, 1, 3, 1, 4, 4, 1, 1, 1, 4, 4, 10, 10, 10, 10, 12, 12,
                                 2, 4, 5, 6, 8, 8, 8, 9, 13, 14, 12, 15, 16};
  static_assert(sizeof(POOL) == sizeof(MINL), "one level per errand");
  uint32_t h = (uint32_t)g.s.day * 2654435761u + 99;
  int item = IT_SAGE;
  for (int t = 0; t < 40; t++) {
    int k = (int)((h >> 5) % sizeof(POOL)); h = h * 1103515245u + 12345;
    if (MINL[k] <= g.s.level && (MINL[k] < 4 || MINL[k] > 4 || g.s.level >= 4)) { item = POOL[k]; break; }
  }
  // sometimes a brew you know instead
  if ((h >> 9) % 3 == 0) {
    for (int t = 0; t < 30; t++) {
      int r = (int)((h >> 3) % RECIPE_COUNT); h = h * 1103515245u + 12345;
      if (g.knowsRecipe(r) && ITEMS[RECIPES[r].out].cat == CAT_BREW) { item = RECIPES[r].out; break; }
    }
  }
  bool brew = ITEMS[item].cat == CAT_BREW;
  a.jobItem = (uint8_t)item;
  a.jobCount = (uint8_t)(brew ? 1 + (h >> 4) % 2 : 2 + (h >> 4) % 4);
  a.jobDue = (uint16_t)(g.s.day + 3 + (h >> 7) % 3);
  a.jobReward = (uint16_t)(ITEMS[item].value * a.jobCount * 8 / 5 + 10 + g.s.level * 2);
  a.jobState = 0;
}
static bool fenJob(const Game &g) { return g.s.level >= 12 && !g.s.away.fenOpen; }

void Game::npcAction(int act) {
  AwayState &a = s.away;
  char *t = dlg.text;
  const int T = sizeof(dlg.text);
  dlg.nOpt = 0; dlg.showItem = 0;
  if (act == DA_CLOSE) { panel = P_NONE; dlg.visitor = -1; return; }
  if (act == DA_NPC_BACK) { talkHermit(); return; }
  if (act == DA_BARTER) { panel = P_BARTER; scroll = 0; return; }
  if (act == DA_RUMOUR) {
    makeRumour();
    snprintf(t, T, "%s", rumour);
    npcOpt(dlg, "Back", DA_NPC_BACK); npcOpt(dlg, "Goodbye", DA_CLOSE);
    return;
  }
  if (act == DA_WORK) {
    if (a.jobState == 1) {
      int left = a.jobDue - s.day;
      dlg.showItem = a.jobItem; dlg.showN = a.jobCount;
      if (have(a.jobItem) >= a.jobCount) {
        snprintf(t, T, "Have you brought them? %d %s, as we said.", a.jobCount, ITEMS[a.jobItem].name);
        npcOpt(dlg, "Hand over", DA_JOB_GIVE); npcOpt(dlg, "Not yet", DA_NPC_BACK);
      } else {
        snprintf(t, T, "Still waiting on %d %s. %d day%s yet.", a.jobCount, ITEMS[a.jobItem].name, left, left == 1 ? "" : "s");
        npcOpt(dlg, "Back", DA_NPC_BACK); npcOpt(dlg, "Goodbye", DA_CLOSE);
      }
      return;
    }
    if (fenJob(*this)) {
      a.jobItem = IT_LYCH; a.jobCount = 2; a.jobDue = (uint16_t)(s.day + 8); a.jobReward = 150;
      learn(IT_LYCH);
      dlg.showItem = IT_LYCH; dlg.showN = 2;
      snprintf(t, T, "The fen road's shut since the church went under. Nobody walks the causeway in the dark. "
               "Bring two lych lanterns to light it.");
      npcOpt(dlg, "I'll do it", DA_JOB_TAKE); npcOpt(dlg, "Not now", DA_NPC_BACK);
      return;
    }
    if (a.jobState == 2 && a.jobDay8 == (s.day & 255)) {
      snprintf(t, T, "Nothing more today. Come back tomorrow, I'll have thought of something.");
      npcOpt(dlg, "Back", DA_NPC_BACK); npcOpt(dlg, "Goodbye", DA_CLOSE);
      return;
    }
    makeJob(*this);
    learn(a.jobItem);
    dlg.showItem = a.jobItem; dlg.showN = a.jobCount;
    snprintf(t, T, "I could use %d %s, by %s. There's %d gold in it, and my thanks, which are rarer.",
             a.jobCount, ITEMS[a.jobItem].name, a.jobDue - s.day <= 3 ? "three days from now" : "the end of the week", a.jobReward);
    npcOpt(dlg, "I'll do it", DA_JOB_TAKE); npcOpt(dlg, "Not now", DA_NPC_BACK);
    return;
  }
  if (act == DA_JOB_TAKE) {
    a.jobState = 1;
    snprintf(t, T, "Good. I'll be here. I'm always here, that's rather the point of me.");
    npcOpt(dlg, "Back", DA_NPC_BACK); npcOpt(dlg, "Goodbye", DA_CLOSE);
    return;
  }
  if (act == DA_JOB_GIVE) {
    if (a.jobState != 1 || !takeItem(a.jobItem, a.jobCount)) { talkHermit(); return; }
    addGold(a.jobReward);
    if (a.jobItem == IT_LYCH && !a.fenOpen) {
      a.fenOpen = 1;
      addRenown(40);
      snprintf(t, T, "There. The causeway's lit, end to end. Mind the water, and mind what's in it. "
               "The fen's generous to people who can hold their own.");
      say("The fen road is open");
    } else {
      addRenown(5 + s.level / 2);
      snprintf(t, T, "Just what I needed. %d gold, as promised. The river thanks you too, in its way.", a.jobReward);
    }
    a.jobState = 2; a.jobDay8 = (uint8_t)(s.day & 255);
    plat::sound(SND_COIN);
    npcOpt(dlg, "Back", DA_NPC_BACK); npcOpt(dlg, "Goodbye", DA_CLOSE);
    saveGame();
    return;
  }
  talkHermit();
}

// ------------------------------------------------------------------ bartering
struct Offer { uint8_t give, giveN, get, getN; };
static int makeOffers(const Game &g, Offer *o) {
  static const uint8_t GIVE[] = {IT_TWIGS, IT_LOG, IT_SAGE, IT_REDBERRY, IT_APPLE, IT_TANCAP, IT_REDCAP, IT_PUMPKIN, IT_BONE,
                                 IT_SKULL, IT_ECTO, IT_EMBER, IT_MINT, IT_WILLOW, IT_GRAPES, IT_NIGHTBERRY, IT_MOONFLOWER,
                                 IT_GLOWCAP, IT_AMBER, IT_BOGMYRTLE, IT_SUNDEW, IT_ELFCUP, IT_EARTHSTAR,
                                 IT_MUGWORT, IT_ELDERBERRY, IT_WORMWOOD, IT_POPPY};
  static const uint8_t GIVEL[] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 1, 2, 2, 3, 3, 12, 12, 10, 10, 2, 4, 6, 8};
  static_assert(sizeof(GIVE) == sizeof(GIVEL), "one level per thing given");
  static const uint8_t GET[] = {IT_MANDRAKE, IT_MOONSTONE, IT_AMETHYST, IT_FROST, IT_SUNBLOOM, IT_FEATHER, IT_PEARL,
                                IT_KINGFISHER, IT_SEED_FIRE, IT_SEED_GLOW, IT_EYE, IT_WING, IT_HORN, IT_ELFSHOT, IT_YEW,
                                IT_SEED_WOLF, IT_SEED_HELL, IT_STARSTONE, IT_RUBY, IT_BOGIRON, IT_WISPLIGHT, IT_BELLBRONZE,
                                IT_NIGHTGLASS,
                                // 0.7: what the river brings down, including other people's lost things
                                IT_MISTLETOE, IT_FERNSEED, IT_HAGSTONE, IT_DRAGONBLOOD, IT_PELT, IT_EMERALD, IT_STARCAP,
                                IT_CORNDOLLY, IT_BRASSKEY, IT_HAZELROD, IT_COLOURS};
  static const uint8_t GETL[] = {3, 4, 6, 5, 4, 1, 4, 4, 4, 3, 6, 6, 6, 10, 10, 10, 10, 14, 16, 12, 13, 14, 21,
                                 8, 10, 5, 14, 15, 24, 22, 20, 20, 20, 20};
  static_assert(sizeof(GET) == sizeof(GETL), "one level per thing got");
  uint32_t h = (uint32_t)g.s.day * 3266489917u + 5;
  int n = 0;
  for (int k = 0; k < 40 && n < 3; k++) {
    h = h * 1103515245u + 12345;
    int gi = (int)((h >> 8) % sizeof(GET)); if (GETL[gi] > g.s.level) continue;
    if (GET[gi] >= IT_CORNDOLLY && GET[gi] <= IT_ARMILLARY && g.portalFeats() < 4) continue;   // lost things wait for the portal
    h = h * 1103515245u + 12345;
    int gv = (int)((h >> 8) % sizeof(GIVE)); if (GIVEL[gv] > g.s.level || GIVE[gv] == GET[gi]) continue;
    bool dup = false; for (int q = 0; q < n; q++) if (o[q].get == GET[gi]) dup = true;
    if (dup) continue;
    Offer &f = o[n++];
    f.get = GET[gi]; f.getN = ITEMS[f.get].value < 10 ? 2 : 1;
    f.give = GIVE[gv];
    int want = ITEMS[f.get].value * f.getN * 13 / 10;
    f.giveN = (uint8_t)clampi((want + ITEMS[f.give].value - 1) / (ITEMS[f.give].value ? ITEMS[f.give].value : 1), 1, 12);
  }
  return n;
}

void Game::panelBarter() {
  gfx.panel(6, 20, 308, 216);
  gfx.fill(6, 20, 308, 20, ui::PLUM);
  gfx.textShadow(14, 25, "Bartering with Ambrose", ui::GOLD);
  if (btn(290, 22, 22, 16, "x")) { talkHermit(); return; }
  if (s.away.barterDay != s.day) { s.away.barterDay = s.day; s.away.barterUsed = 0; }
  Offer o[3]; int n = makeOffers(*this, o);
  gfx.wrap(16, 46, 288, "No coin by the ford, only fair swaps. Each one once a day; new ones tomorrow.", ui::DIM, 11, 2);
  char b[48];
  for (int k = 0; k < n; k++) {
    int y = 74 + k * 46;
    bool used = (s.away.barterUsed >> k) & 1;
    gfx.fill(14, y, 292, 40, used ? 0x2104 : ui::PANEL2);
    gfx.sprBox(ITEMS[o[k].give].sprite, 18, y + 6, 22, 22);
    snprintf(b, sizeof(b), "%d", o[k].giveN);
    gfx.textShadow(34, y + 22, b, 0xFFFF);
    gfx.wrap(44, y + 4, 92, ITEMS[o[k].give].name, have(o[k].give) >= o[k].giveN ? ui::GOOD : ui::BAD, 11, 2);
    snprintf(b, sizeof(b), "have %d", have(o[k].give));
    gfx.text(44, y + 27, b, ui::DIM);
    gfx.text(138, y + 13, "for", ui::DIM);
    gfx.sprBox(ITEMS[o[k].get].sprite, 160, y + 6, 22, 22);
    snprintf(b, sizeof(b), "%d", o[k].getN);
    gfx.textShadow(176, y + 22, b, 0xFFFF);
    gfx.wrap(186, y + 6, 66, ITEMS[o[k].get].name, ui::GOLD, 11, 2);
    bool can = !used && have(o[k].give) >= o[k].giveN;
    if (btn(254, y + 7, 48, 26, used ? "Done" : "Swap", can)) {
      takeItem(o[k].give, o[k].giveN);
      addItem(o[k].get, o[k].getN);
      s.away.barterUsed |= (uint8_t)(1 << k);
      plat::sound(SND_COIN);
    }
  }
  if (!n) gfx.text(16, 90, "Nothing to swap today.", ui::DIM);
}

// ------------------------------------------------------------------ the portal
void Game::panelRealmStart() {
  gfx.panel(20, 30, 280, 190);
  gfx.fill(20, 30, 280, 20, ui::PLUM);
  gfx.textShadow(28, 35, "The Mid-Realm", ui::GOLD);
  if (btn(276, 32, 22, 16, "x")) { panel = P_NONE; return; }
  char b[160];
  snprintf(b, sizeof(b), "Deepest so far: %d. Begin at a waystone you've reached. One trip a day; time stands still inside.", s.away.deepest);
  gfx.wrap(30, 56, 260, b, ui::TEXT, 11, 3);
  if (s.away.glimDepth) {
    snprintf(b, sizeof(b), "Your glimmer waits at depth %d.", s.away.glimDepth);
    gfx.text(30, 92, b, ui::GOLD);
  }
  int stones = 1 + clampi((s.away.deepest - 1) / 5, 0, 11);
  for (int k = 0; k < stones; k++) {
    int depth = 1 + k * 5, x = 30 + (k % 4) * 66, y = 110 + (k / 4) * 34;
    snprintf(b, sizeof(b), "Depth %d", depth);
    if (btn(x, y, 62, 28, b, true, k == stones - 1)) { panel = P_NONE; enterAway(AW_REALM, depth); return; }
  }
}

// ------------------------------------------------------------------ the bar along the bottom when fighting by day
void Game::wildHud() {
  char b[48];
  // health and mana
  gfx.fillA(0, 19, 170, 14, ui::INK, 170);
  gfx.fill(4, 22, 76, 7, 0x2104); gfx.fill(4, 22, (int)(76 * clampf(wizHp / (wizMax > 0 ? wizMax : 1), 0, 1)), 7, ui::BAD);
  gfx.fill(88, 22, 76, 7, 0x2104); gfx.fill(88, 22, (int)(76 * clampf(mana / (manaMax > 0 ? manaMax : 1), 0, 1)), 7, ui::MANA);
  if (awayKind == AW_FEN) gfx.textShadow(178, 22, "The fen", 0xC69F);
  if (awayKind == AW_REALM) {
    snprintf(b, sizeof(b), "Depth %d", realmDepth);
    gfx.textShadow(178, 22, b, 0xC69F);
    if (btn(248, 20, 68, 20, "Portal out")) { leaveAway(false); return; }
    if (realmBoss >= 0 && en[realmBoss].alive) {
      const EnemyDef &d = ENEMIES[en[realmBoss].def];
      gfx.fillA(60, 44, 200, 16, ui::INK, 170);
      gfx.textCenter(160, 45, d.name, ui::BAD);
      gfx.fill(64, 56, 192, 3, 0x2104); gfx.fill(64, 56, (int)(192 * clampf(en[realmBoss].hp / en[realmBoss].maxHp, 0, 1)), 3, ui::BAD);
    }
  }
  if (spellArmed >= 0) gfx.textCenter(160, 186, "Tap where to cast", ui::GOLD);
  // spells, quick potions, the bag
  gfx.fillA(0, 203, SCR_W, 37, ui::INK, 170);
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
      else spellArmed = armed ? -1 : sp;
    }
    x += 42;
  }
  if (!s.spells) gfx.wrap(4, 208, 150, "The staff only. Study spells at the bookcase.", ui::DIM, 11, 2);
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
  if (btn(274, 205, 44, 33, "Bag")) { panel = P_BAG; scroll = 0; sel = -1; tab = 0; }
}
