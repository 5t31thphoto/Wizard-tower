#include "world.h"
#include "data.h"

// ------------------------------------------------------------------ fixed places
const Spot KEEP_DOOR = {320, 200};           // the tower door on the grounds
const Spot ROAD_IN = {-12, 352};             // visitors walk in along the road from the west
const Spot PATH_TURN = {320, 352};           // where the road meets the tower path
const Spot FOREST_EXIT = {8, 160};           // west edge of the grounds, the trail into the forest
const Spot GROUNDS_FROM_FOREST = {40, 160};
const Spot GROUNDS_FROM_SHOP = {320, 216};
const Spot SHOP_DOOR = {168, 232};
const Spot SHOP_SERVE = {168, 120};          // behind the counter
const Spot SHOP_CUSTOMER = {168, 168};       // in front of it
const Spot SHOP_BED = {40, 200};
const Spot STAIRS_UP_FOOT = {256, 124};     // where you stand at the foot of a room's stairs up
const Spot STAIRS_DOWN_FOOT = {48, 138};    // and at the top of its stairs down
const Spot QUARTERS_BED = {96, 176};
const Spot FOREST_ENTRY = {1000, 248};   // 16 tiles further east since the barrow downs were added west
const Spot SHELF_POS[6] = {{72, 84}, {128, 84}, {40, 176}, {40, 220}, {280, 172}, {280, 214}};
// where the night comes from: in front of the portal (NW), the road from the west, the road from the east
const Spot NIGHT_SPAWN[3] = {{56, 136}, {8, 352}, {632, 352}};
const Spot MARKET_POS = {232, 328};

Spot plotPos(int i) {
  Spot s;
  s.x = (int16_t)((27 + (i % 3) * 3) * TILE);
  s.y = (int16_t)((8 + (i / 3) * 3) * TILE);
  return s;
}

// the spawn logs: a row south of the garden
Spot logPos(int i) {
  Spot s;
  s.x = (int16_t)((26 + i * 2) * TILE + 8);
  s.y = (int16_t)(19 * TILE - 2);
  return s;
}

// ------------------------------------------------------------------ map basics
Obj &Map::add(uint16_t spr, int x, int y, uint8_t kind, int fx0, int fy0, int fx1, int fy1) {
  static Obj dummy;
  if (nObj >= MAX_OBJ) return dummy;
  Obj &o = objs[nObj++];
  memset(&o, 0, sizeof(o));
  o.sprite = spr; o.x = (int16_t)x; o.y = (int16_t)y; o.kind = kind;
  o.fx0 = (int8_t)fx0; o.fy0 = (int8_t)fy0; o.fx1 = (int8_t)fx1; o.fy1 = (int8_t)fy1;
  o.a = o.b = -1;
  return o;
}

void Map::rebuildSolid() {
  // walls, water and the mid-realm's void can't be walked
  for (int i = 0; i < w * h; i++) solid[i] = (ground[i] == G_WALL || ground[i] == G_WATER || ground[i] == G_VOID) ? 1 : 0;
  for (int k = 0; k < nObj; k++) {
    const Obj &o = objs[k];
    if (o.hidden || o.fx0 > o.fx1) continue;
    int tx = o.x / TILE, ty = (o.y - 1) / TILE;
    for (int y = ty + o.fy0; y <= ty + o.fy1; y++)
      for (int x = tx + o.fx0; x <= tx + o.fx1; x++)
        if (inside(x, y)) solid[y * w + x] = 1;
  }
}

int Map::objAt(float wx, float wy, bool interactOnly) const {
  int best = -1, bestY = -100000;
  for (int k = 0; k < nObj; k++) {
    const Obj &o = objs[k];
    if (o.hidden) continue;
    if (interactOnly && o.kind == OK_DECOR) continue;
    int x0, y0, x1, y1;
    if (o.sprite == NO_SPRITE) {
      x0 = o.x - o.hitW / 2; x1 = o.x + o.hitW / 2; y0 = o.y - o.hitH; y1 = o.y;
    } else {
      const SpriteDef &s = SPRITES[o.sprite];
      x0 = o.x - s.w / 2; x1 = x0 + s.w; y0 = o.y - s.h; y1 = o.y;
      int pad = s.w < 20 ? 4 : 0;   // small things are easier to tap
      x0 -= pad; x1 += pad; y0 -= pad; y1 += pad;
    }
    if (wx >= x0 && wx < x1 && wy >= y0 && wy < y1 && o.y > bestY) { best = k; bestY = o.y; }
  }
  return best;
}

// ------------------------------------------------------------------ walking
static int16_t s_prev[MAX_TW * MAX_TH];
static int16_t s_queue[MAX_TW * MAX_TH];

static bool adjacentTo(const Map &m, int tx, int ty, const Obj *o) {
  if (o->fx0 > o->fx1) {   // no footprint: be within a tile of the feet
    int ox = o->x / TILE, oy = (o->y - 1) / TILE;
    return abs(tx - ox) <= 1 && abs(ty - oy) <= 1;
  }
  int ox = o->x / TILE, oy = (o->y - 1) / TILE;
  int x0 = ox + o->fx0 - 1, x1 = ox + o->fx1 + 1, y0 = oy + o->fy0 - 1, y1 = oy + o->fy1 + 1;
  (void)m;
  return tx >= x0 && tx <= x1 && ty >= y0 && ty <= y1;
}

bool lineFree(const Map &m, float ax, float ay, float bx, float by) {
  // walk the line in 2 px steps; the body is about 8 px wide, so check both shoulders and the middle
  float d = sqrtf(dist2(ax, ay, bx, by));
  int n = (int)(d / 2) + 1;
  for (int i = 0; i <= n; i++) {
    float t = (float)i / n;
    float x = ax + (bx - ax) * t, y = ay + (by - ay) * t;
    int ty = (int)(y / TILE);
    if (!m.free((int)((x - 4) / TILE), ty) || !m.free((int)(x / TILE), ty) || !m.free((int)((x + 4) / TILE), ty)) return false;
  }
  return true;
}

bool nearestFree(const Map &m, int &tx, int &ty) {
  tx = clampi(tx, 0, m.w - 1); ty = clampi(ty, 0, m.h - 1);
  if (m.free(tx, ty)) return true;
  // rings outward: the closest free tile, whatever is in between
  for (int r = 1; r < 48; r++) {
    int best = -1, bd = 1 << 30;
    for (int y = ty - r; y <= ty + r; y++)
      for (int x = tx - r; x <= tx + r; x++) {
        if (abs(x - tx) != r && abs(y - ty) != r) continue;
        if (!m.free(x, y)) continue;
        int d = (x - tx) * (x - tx) + (y - ty) * (y - ty);
        if (d < bd) { bd = d; best = y * m.w + x; }
      }
    if (best >= 0) { tx = best % m.w; ty = best / m.w; return true; }
  }
  return false;
}

// Breadth-first over free tiles only. If the goal tile is blocked (a tree, a building), the walk
// ends at the reachable free tile closest to it, so a tap anywhere is safe: nobody ever steps into
// something solid.
bool findPath(const Map &m, float sx, float sy, int gx, int gy, Path &out, const Obj *nextTo) {
  out.n = out.i = 0;
  int W = m.w, H = m.h;
  int sx_t = clampi((int)sx / TILE, 0, W - 1), sy_t = clampi((int)sy / TILE, 0, H - 1);
  if (!m.free(sx_t, sy_t) && !nearestFree(m, sx_t, sy_t)) return false;
  int st = sy_t * W + sx_t;
  gx = clampi(gx, 0, W - 1); gy = clampi(gy, 0, H - 1);
  for (int i = 0; i < W * H; i++) s_prev[i] = -1;
  int qh = 0, qt = 0;
  s_queue[qt++] = (int16_t)st;
  s_prev[st] = (int16_t)st;
  int goal = -1;
  int closest = st, closeD = 1 << 30;
  while (qh < qt) {
    int c = s_queue[qh++];
    int cx = c % W, cy = c / W;
    if (nextTo ? adjacentTo(m, cx, cy, nextTo) : (cx == gx && cy == gy)) { goal = c; break; }
    int d = (cx - gx) * (cx - gx) + (cy - gy) * (cy - gy);
    if (d < closeD) { closeD = d; closest = c; }
    static const int DX[8] = {1, -1, 0, 0, 1, 1, -1, -1}, DY[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    for (int k = 0; k < 8; k++) {
      int nx = cx + DX[k], ny = cy + DY[k];
      if (!m.free(nx, ny)) continue;
      int n = ny * W + nx;
      if (s_prev[n] >= 0) continue;
      if (k >= 4 && (!m.free(cx + DX[k], cy) || !m.free(cx, cy + DY[k]))) continue;   // no corner cutting
      s_prev[n] = (int16_t)c;
      s_queue[qt++] = (int16_t)n;
    }
  }
  if (goal < 0) {
    if (nextTo) return false;          // can't get next to it at all
    goal = closest;                    // as near as the ground allows
  }
  int tmp[256], n = 0;
  for (int c = goal; c != st && n < 256; c = s_prev[c]) tmp[n++] = c;
  float cx = sx, cy = sy;
  // starting inside something solid (shouldn't happen, but never stay stuck): step out first
  if (!m.free((int)sx / TILE, (int)sy / TILE)) { cx = sx_t * TILE + TILE / 2; cy = sy_t * TILE + TILE / 2; out.x[out.n] = (int16_t)cx; out.y[out.n] = (int16_t)cy; out.n++; }
  int i = n - 1;
  while (i >= 0 && out.n < 256) {
    int j = i;
    for (int k = 0; k <= i; k++) {
      int c = tmp[k];
      float tx = (c % W) * TILE + TILE / 2, ty = (c / W) * TILE + TILE / 2;
      if (lineFree(m, cx, cy, tx, ty)) { j = k; break; }
    }
    int c = tmp[j];
    out.x[out.n] = (int16_t)((c % W) * TILE + TILE / 2);
    out.y[out.n] = (int16_t)((c / W) * TILE + TILE / 2);
    cx = out.x[out.n]; cy = out.y[out.n];
    out.n++;
    i = j - 1;
  }
  return true;
}

void buildFlow(const Map &m, int gx, int gy, const uint8_t *extra, uint16_t *dist) {
  // shortest steps with a few costly tiles: relax until nothing improves (a small SPFA)
  int W = m.w, H = m.h, N = W * H;
  static uint8_t inQ[MAX_TW * MAX_TH];
  for (int i = 0; i < N; i++) { dist[i] = 0xFFFF; inQ[i] = 0; }
  int g = gy * W + gx;
  dist[g] = 0;
  int qh = 0, qn = 0;
  s_queue[0] = (int16_t)g; qn = 1; inQ[g] = 1;
  static const int DX[4] = {1, -1, 0, 0}, DY[4] = {0, 0, 1, -1};
  while (qn > 0) {
    int c = s_queue[qh]; qh = (qh + 1) % N; qn--;
    inQ[c] = 0;
    int cx = c % W, cy = c / W;
    for (int k = 0; k < 4; k++) {
      int nx = cx + DX[k], ny = cy + DY[k];
      if (!m.inside(nx, ny)) continue;
      int n = ny * W + nx;
      if (m.solid[n] && !(extra && extra[n])) continue;
      uint16_t nd = (uint16_t)(dist[c] + 1 + (extra ? extra[n] : 0));
      if (nd < dist[n]) {
        dist[n] = nd;
        if (!inQ[n] && qn < N) { s_queue[(qh + qn) % N] = (int16_t)n; qn++; inQ[n] = 1; }
      }
    }
  }
}

// ------------------------------------------------------------------ the grounds
static void fillG(Map &m, int x0, int y0, int x1, int y1, uint8_t g) {
  for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) if (m.inside(x, y)) m.ground[y * m.w + x] = g;
}

// The keep stands in a clearing at the edge of the forest. Trees close in on every side; three
// ways in: the village road (west to east along the bottom), the forest trail (west, past the
// old portal), and the tower path down to the road.
bool inClearing(int tx, int ty) {
  float dx = (tx - 21) / 13.5f, dy = (ty - 15.5f) / 10.0f;
  float wob = 0.10f * sinf(tx * 0.9f) + 0.08f * cosf(ty * 1.3f);
  if (dx * dx + dy * dy < 1.0f + wob) return true;
  if (tx >= 24 && tx <= 36 && ty >= 6 && ty <= 20) return true;   // the garden's corner
  return false;
}

static bool isTrail(const Map &m, int tx, int ty) { return m.inside(tx, ty) && m.ground[ty * m.w + tx] == G_DIRT; }

void buildGrounds(Map &m, int plots, int logs) {
  m.id = MAP_GROUNDS; m.w = 40; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 777;
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) m.ground[y * m.w + x] = inClearing(x, y) ? G_GRASS : G_DARK;
  fillG(m, 0, 21, 39, 22, G_DIRT);        // the village road
  fillG(m, 19, 13, 20, 20, G_DIRT);       // the tower path
  fillG(m, 16, 12, 23, 13, G_COBBLE);     // the yard
  fillG(m, 0, 9, 15, 10, G_DIRT);         // the forest trail
  fillG(m, 15, 10, 16, 12, G_DIRT);
  fillG(m, 3, 7, 4, 8, G_DIRT);           // the spur to the portal
  fillG(m, 21, 10, 26, 11, G_DIRT);       // to the garden
  // the tower (door at its feet)
  m.add(SPR_B_TOWER, 320, 216, OK_DECOR, -4, -9, 3, -2);
  Obj &door = m.add(NO_SPRITE, KEEP_DOOR.x, KEEP_DOOR.y + 4, OK_DOOR);
  door.hitW = 28; door.hitH = 34;
  // the garden
  for (int i = 0; i < plots && i < MAX_PLOTS; i++) {
    Spot p = plotPos(i);
    Obj &o = m.add(NO_SPRITE, p.x + TILE, p.y + 2 * TILE, OK_PLOT, -1, -2, 0, -1);
    o.a = (int16_t)i; o.hitW = 32; o.hitH = 32;
    fillG(m, p.x / TILE, p.y / TILE, p.x / TILE + 1, p.y / TILE + 1, G_SOIL);
  }
  for (int i = 0; i < logs && i < 6; i++) {
    Spot p = logPos(i);
    Obj &o = m.add(SPR_W_STUMP_B, p.x, p.y, OK_LOG);   // no footprint: walk-through, and the night's flow ignores it
    o.a = (int16_t)i;
  }
  m.add(SPR_W_FENCE_LONG, 460, 122);
  m.add(SPR_W_FENCE_LONG_B, 524, 122);
  m.add(SPR_W_WELL, 410, 168, OK_WELL, 0, -1, 0, 0);
  m.add(SPR_W_SCRYING_CAULDRON, 392, 184, OK_DECOR, 0, 0, 0, 0);
  Obj &gh = m.add(SPR_B_GREENHOUSE, 168, 296, OK_GREENHOUSE, -2, -3, 2, -1);
  (void)gh;
  // the portal, deep in the trees, where the night comes from
  m.add(SPR_W_PORTAL_ARCH, 56, 112, OK_PORTAL, -1, -1, 1, 0);
  // by the road: the market stall, lanterns, the sign
  m.add(SPR_W_MARKET_STALL, MARKET_POS.x, MARKET_POS.y, OK_MARKET, -1, -1, 1, 0);
  m.add(SPR_W_LANTERN_POST, 296, 260, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_LANTERN_POST, 344, 260, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_LANTERN_POST_C, 344, 330, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_SIGN_A, 280, 332, OK_SIGN, 0, 0, 0, 0);
  m.add(SPR_W_BANNER_PURPLE, 250, 200, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_BANNER_BLUE, 392, 220, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_POND, 104, 456, OK_DECOR, -2, -2, 2, -1);
  // the forest: trees on a jittered grid everywhere outside the clearing, kept off the trails
  static const uint16_t TREES[] = {SPR_W_TREE_OAK, SPR_W_PINE, SPR_W_TREE_TEAL, SPR_W_TREE_OAK_B, SPR_W_PINE_B,
                                   SPR_W_TREE_TEAL_B, SPR_W_TREE_ROUND, SPR_W_PINE, SPR_W_TREE_OAK};
  static const uint16_t UNDER[] = {SPR_W_BUSH_GREEN, SPR_W_BUSH_ROUND, SPR_W_BUSH_PINE, SPR_W_BUSH_TEAL, SPR_W_BUSH_C,
                                   SPR_W_BUSH_ROUND2, SPR_W_MUSHROOM_RED_S, SPR_W_ROCK_MOSS, SPR_W_BUSH_BERRY};
  for (int gy = 0; gy < m.h + 1; gy += 2)
    for (int gx = 0; gx < m.w; gx += 2) {
      int tx = gx + (int)(r.next() % 2), ty = gy + (int)(r.next() % 2);
      if (!m.inside(tx, ty)) continue;
      bool clear = inClearing(tx, ty);
      // keep a tile of room either side of every trail, and the portal's ground
      bool nearTrail = false;
      for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) if (isTrail(m, tx + dx, ty + dy)) nearTrail = true;
      if (nearTrail || (tx <= 6 && ty >= 4 && ty <= 8) || (tx >= 4 && tx <= 9 && ty >= 26)) continue;
      if (clear) {
        // the clearing's rim gets the odd young tree or bush
        bool rim = !inClearing(tx - 2, ty) || !inClearing(tx + 2, ty) || !inClearing(tx, ty - 2) || !inClearing(tx, ty + 2);
        if (rim && r.chance(0.35f)) m.add(UNDER[r.next() % 9], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0);
        continue;
      }
      if (r.chance(0.12f)) { m.add(UNDER[r.next() % 9], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0); continue; }
      Obj &t = m.add(TREES[r.next() % 9], tx * TILE + 8, (ty + 1) * TILE - 1, OK_DECOR, 0, 0, 0, 0);
      t.flip = r.chance(0.5f);
    }
  // flowers and tufts in the clearing (no footprint: just pretty)
  static const uint16_t SMALL[] = {SPR_W_FLOWER_PATCH, SPR_W_FLOWER_S, SPR_W_FLOWER_S2, SPR_W_SPROUT_TINY, SPR_W_FLOWER_BLUE, SPR_W_BUSH_FLOWERS};
  for (int k = 0; k < 34; k++) {
    int x = 120 + (int)(r.next() % 440), y = 90 + (int)(r.next() % 330);
    int tx = x / TILE, ty = y / TILE;
    if (m.ground[ty * m.w + tx] != G_GRASS) continue;
    if (tx >= 15 && tx <= 24 && ty <= 14) continue;
    if (tx >= 26 && ty <= 20 && tx <= 36) continue;
    m.add(SMALL[r.next() % 6], x, y);
  }
  // the road ends: west to the river, east to the fen (0.6)
  Obj &rw = m.add(NO_SPRITE, 8, 360, OK_EXIT); rw.a = MAP_AWAY; rw.b = AW_RIVER; rw.hitW = 20; rw.hitH = 36;
  Obj &re = m.add(NO_SPRITE, m.w * TILE - 8, 360, OK_EXIT); re.a = MAP_AWAY; re.b = AW_FEN; re.hitW = 20; re.hitH = 36;
  Obj &ex = m.add(NO_SPRITE, FOREST_EXIT.x, FOREST_EXIT.y + 8, OK_EXIT);
  ex.a = MAP_FOREST; ex.hitW = 24; ex.hitH = 40;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the shop
// stairs: up at the back right, down at the back left. a = the floor they go to
static void addStairs(Map &m, bool up, uint8_t to) {
  if (up) {
    m.add(SPR_W_STAIRS_UP, 274, 100, OK_DECOR, -1, -2, 1, -1);
    Obj &e = m.add(NO_SPRITE, 272, 98, OK_EXIT); e.a = to; e.b = 1; e.hitW = 48; e.hitH = 64;
  } else {
    m.add(SPR_W_STAIRS_DOWN, 30, 124);
    Obj &e = m.add(NO_SPRITE, 30, 124, OK_EXIT); e.a = to; e.b = 0; e.hitW = 46; e.hitH = 34;
  }
}
static void roomWalls(Map &m, uint8_t id) {
  m.id = id; m.w = 20; m.h = 15; m.nObj = 0; m.indoor = true;
  for (int i = 0; i < m.w * m.h; i++) m.ground[i] = G_FLOOR;
  fillG(m, 0, 0, 19, 4, G_WALL);
  fillG(m, 0, 0, 0, 14, G_WALL);
  fillG(m, 19, 0, 19, 14, G_WALL);
}

// the study, first floor: the books, the journal on the desk, the scrying crystal, the armillary
void buildStudy(Map &m) {
  roomWalls(m, MAP_STUDY);
  addStairs(m, true, MAP_LAB);
  addStairs(m, false, MAP_SHOP);
  m.add(SPR_W_RUG_ROUND, 164, 206);
  m.add(SPR_W_BOOKCASE, 92, 92, OK_BOOKCASE, 0, -1, 0, -1);
  m.add(SPR_W_SHELF_POTIONS_B, 134, 92, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_BANNER_MOON, 222, 60);
  { Obj &o = m.add(SPR_W_ARMILLARY, 214, 112, OK_PROP, -1, -1, 0, -1); o.a = PA_ORRERY; }
  { Obj &o = m.add(SPR_W_DESK_BOOK, 160, 160, OK_PROP, -1, -1, 1, -1); o.a = PA_JOURNAL; }
  { Obj &o = m.add(SPR_W_SCRYING, 262, 176, OK_PROP, 0, -1, 0, -1); o.a = PA_NIGHT; }
  m.add(SPR_W_ARMCHAIR, 70, 184, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_LAMP_PEDESTAL, 112, 150, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_POTTED_PLANT, 300, 232);
  m.add(SPR_W_CANDELABRA, 30, 232, OK_DECOR, 0, -1, 0, -1);
  m.rebuildSolid();
}

// the laboratory, the top of the tower: the cauldron, the bench, the still, the athanor, and the spire's focus
void buildLab(Map &m) {
  roomWalls(m, MAP_LAB);
  addStairs(m, false, MAP_STUDY);
  m.add(SPR_W_RUG_LONG, 160, 150);
  m.add(SPR_W_SHELF_JARS, 86, 92, OK_DECOR, 0, -1, 0, -1);
  { Obj &o = m.add(SPR_W_CAULDRON_BENCH, 156, 108, OK_CAULDRON, -2, -2, 1, -1); o.a = ST_CAULDRON; }
  { Obj &o = m.add(SPR_W_ATHANOR, 236, 104, OK_STATION, 0, -2, 0, -1); o.a = ST_ATHANOR; }
  m.add(SPR_W_SHELF_POTIONS_B, 284, 92, OK_DECOR, 0, -1, 0, -1);
  { Obj &o = m.add(SPR_W_WORKBENCH, 84, 176, OK_STATION, -1, -1, 1, -1); o.a = ST_BENCH; }
  { Obj &o = m.add(SPR_W_STILL_BENCH, 236, 176, OK_STATION, -1, -1, 1, -1); o.a = ST_STILL; }
  { Obj &o = m.add(SPR_W_SPIRE_FOCUS, 160, 226, OK_PROP, 0, -1, 0, -1); o.a = PA_SPIRE; }
  m.add(SPR_W_CRYSTAL_PILLAR, 300, 214, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_BLUE_FIRE, 24, 214, OK_DECOR, 0, -1, 0, -1);
  m.rebuildSolid();
}

// the quarters, under the shop: the bed, the hearth, the chair, the keepsakes on their shelf
void buildQuarters(Map &m) {
  roomWalls(m, MAP_QUARTERS);
  addStairs(m, true, MAP_SHOP);
  m.add(SPR_W_RUG_ROUND, 176, 188);
  m.add(SPR_W_RUG_SQUARE, 70, 214);
  { Obj &o = m.add(SPR_W_HEARTH, 170, 108, OK_PROP, -1, -2, 1, -1); o.a = PA_HEARTH; }
  { Obj &o = m.add(SPR_W_SHELF_JARS, 92, 92, OK_PROP, 0, -1, 0, -1); o.a = PA_KEEPSAKES; }
  m.add(SPR_W_BANNER_MOON, 232, 60);
  m.add(SPR_W_BED_BIG, 56, 186, OK_BED, 0, -1, 0, -1);
  m.add(SPR_W_ARMCHAIR, 222, 146, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_CHEST_IRON, 296, 232, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_PLANTER, 300, 150, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_CANDELABRA, 128, 100, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_LANTERN_POTION, 140, 236);
  m.rebuildSolid();
}

void buildShop(Map &m, int shelves) {
  m.id = MAP_SHOP; m.w = 20; m.h = 15; m.nObj = 0; m.indoor = true;
  for (int i = 0; i < m.w * m.h; i++) m.ground[i] = G_FLOOR;
  fillG(m, 0, 0, 19, 4, G_WALL);
  fillG(m, 0, 0, 0, 14, G_WALL);
  fillG(m, 19, 0, 19, 14, G_WALL);
  m.add(SPR_W_RUG_PURPLE, 168, 214);
  m.add(SPR_W_RUG_GREEN, 96, 150);
  // the notice board by the stairs: one note pinned up for each errand you've taken on (drawn in draw.cpp)
  { Obj &nb = m.add(NO_SPRITE, 200, 62, OK_PROP); nb.a = PA_QUESTS; nb.hitW = 40; nb.hitH = 30; }
  m.add(SPR_W_BANNER_PURPLE_B, 216, 64);
  for (int i = 0; i < shelves && i < 6; i++) {
    uint16_t spr = i < 2 ? SPR_W_SHELF_POTIONS : SPR_W_SHELF_LADDER;
    Obj &o = m.add(spr, SHELF_POS[i].x, SHELF_POS[i].y, OK_SHELF, i < 2 ? -1 : 0, -1, i < 2 ? 1 : 0, -1);
    o.a = (int16_t)i;
  }
  addStairs(m, true, MAP_STUDY);
  addStairs(m, false, MAP_QUARTERS);
  // the counter: three tables in a row
  for (int k = 0; k < 3; k++) m.add(SPR_W_TABLE_WOOD, 140 + k * 28, 152, OK_COUNTER, 0, -1, 0, -1);
  m.add(SPR_W_HOURGLASS, 196, 128);
  m.add(SPR_W_CURIO_CABINET, 300, 120, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_CANDELABRA, 230, 96, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_LANTERN_POTION, 120, 236);
  m.add(SPR_W_POTTED_PLANT, 220, 236);
  m.add(SPR_W_CHEST_BIG, 300, 236, OK_DECOR, -1, -1, 0, -1);
  Obj &d = m.add(NO_SPRITE, SHOP_DOOR.x, SHOP_DOOR.y + 8, OK_EXIT);
  d.a = MAP_GROUNDS; d.hitW = 32; d.hitH = 20;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the forest
// Four zones from east (where you come in) to west: the forest edge, the deep wood (RS_DEEPWOOD),
// the crystal hollow (RS_HOLLOW) and the barrow downs (RS_BARROW).
static const int ZONE_X0[FOREST_ZONES] = {46, 30, 16, 0};    // westmost column of each zone
int forestZone(int tx) { for (int z = 0; z < FOREST_ZONES - 1; z++) if (tx >= ZONE_X0[z]) return z; return FOREST_ZONES - 1; }

void buildForest(Map &m, int zonesOpen) {
  m.id = MAP_FOREST; m.w = 64; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 4242;
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) m.ground[y * m.w + x] = forestZone(x) == 0 ? G_GRASS : G_DARK;
  // a winding trail east to west
  int ty = 15;
  for (int x = m.w - 1; x >= 0; x--) {
    fillG(m, x, ty, x, ty + 1, G_DIRT);
    if ((x % 5) == 0) ty = clampi(ty + (int)(r.next() % 3) - 1, 6, 22);
  }
  static const uint16_t T0[] = {SPR_W_TREE_OAK, SPR_W_PINE, SPR_W_TREE_OAK_B, SPR_W_TREE_YOUNG, SPR_W_PINE_B, SPR_W_TREE_ROUND};
  static const uint16_t T1[] = {SPR_W_TREE_TEAL, SPR_W_TREE_TEAL_B, SPR_W_PINE, SPR_W_TREE_DEAD, SPR_W_TREE_TEAL_SMALL};
  static const uint16_t T2[] = {SPR_W_TREE_PINK, SPR_W_TREE_PINK_SMALL, SPR_W_TREE_DEAD_B, SPR_W_PINE_SMALL};
  static const uint16_t T3[] = {SPR_W_TREE_DEAD, SPR_W_TREE_DEAD_B, SPR_W_PINE_SMALL, SPR_W_BUSH_PURPLE, SPR_W_TREE_DEAD};
  // trees on a jittered grid, kept off the trail
  for (int gy = 2; gy < 30; gy += 3)
    for (int gx = 1; gx < m.w; gx += 3) {
      int x = gx * TILE + (int)(r.next() % 24), y = gy * TILE + (int)(r.next() % 20);
      int tx = x / TILE, tyy = (y - 1) / TILE;
      bool nearTrail = false;
      for (int dy = -2; dy <= 2; dy++)
        if (m.inside(tx, tyy + dy) && m.ground[(tyy + dy) * m.w + tx] == G_DIRT) nearTrail = true;
      if (nearTrail || r.chance(0.35f) || tx >= m.w) continue;
      int zone = forestZone(tx);
      uint16_t spr = zone == 0 ? T0[r.next() % 6] : zone == 1 ? T1[r.next() % 5] : zone == 2 ? T2[r.next() % 4] : T3[r.next() % 5];
      m.add(spr, x, y, OK_DECOR, 0, -1, 0, 0);
    }
  // the barrow downs: the old mounds and their standing stones
  m.add(SPR_W_OBELISK, 3 * TILE, 9 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_OBELISK, 11 * TILE, 25 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_SKULL_FLOWERS, 6 * TILE, 27 * TILE);
  m.add(SPR_W_STATUE_PURPLE, 13 * TILE, 5 * TILE, OK_DECOR, 0, -1, 0, 0);
  // the finds: each zone has its own kinds. They're dealt out round the zone's spots like cards,
  // so every kind gets its share (at least two spots each), in a shuffled but fixed order
  for (int zone = 0; zone < FOREST_ZONES; zone++) {
    int x0 = ZONE_X0[zone] + 1, x1 = (zone == 0 ? m.w - 3 : ZONE_X0[zone - 1] - 2);
    for (int k = 0; k < FOREST_SLOTS[zone]; k++) {
      int slot = FOREST_SLOT0[zone] + k;
      int tries = 0;
      while (tries++ < 60) {
        int tx = x0 + (int)(r.next() % (x1 - x0 + 1)), tyy = 3 + (int)(r.next() % 24);
        if (!m.inside(tx, tyy) || m.ground[tyy * m.w + tx] == G_DIRT) continue;
        bool clash = false;
        for (int o = 0; o < m.nObj; o++)
          if (abs(m.objs[o].x / TILE - tx) <= 1 && abs((m.objs[o].y - 1) / TILE - tyy) <= 1) clash = true;
        if (clash) continue;
        Obj &o = m.add(0, tx * TILE + TILE / 2, (tyy + 1) * TILE, OK_NODE, 0, 0, 0, 0);
        o.b = (int16_t)slot;
        o.a = (int16_t)zone;   // the game picks the kind from the zone's list
        break;
      }
    }
  }
  // the barriers between zones
  for (int y = 0; y < 30; y++) {
    if (!(zonesOpen & 1)) { Obj &b = m.add(SPR_W_BUSH_SPIKY, ZONE_X0[0] * TILE + 8, (y + 1) * TILE, OK_BRAMBLE, 0, 0, 0, 0); b.a = 1; }
    if (!(zonesOpen & 2)) { Obj &b = m.add(y % 2 ? SPR_W_CRYSTAL_PURPLE : SPR_W_ROCK_A, ZONE_X0[1] * TILE + 8, (y + 1) * TILE, OK_BRAMBLE, 0, 0, 0, 0); b.a = 2; }
    if (!(zonesOpen & 4)) { Obj &b = m.add(y % 3 ? SPR_W_TREE_DEAD_B : SPR_W_ROCK_C, ZONE_X0[2] * TILE + 8, (y + 1) * TILE, OK_BRAMBLE, 0, 0, 0, 0); b.a = 3; }
  }
  // critters and decoration
  static const uint16_t SMALL[] = {SPR_W_FLOWER_PATCH, SPR_W_BUSH_SMALL, SPR_W_FLOWER_S, SPR_W_SPROUT_TINY, SPR_W_BUSH_S, SPR_W_ROCK_S, SPR_W_MUSHROOM_RED_T};
  for (int k = 0; k < 66; k++) m.add(SMALL[r.next() % 7], 20 + (int)(r.next() % (m.w * TILE - 40)), 30 + (int)(r.next() % 440));
  m.add(SPR_W_STATUE_PURPLE, 23 * TILE, 12 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_OBELISK, 20 * TILE, 20 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_SKULL_FLOWERS, 36 * TILE, 8 * TILE);
  Obj &ex = m.add(NO_SPRITE, (m.w - 1) * TILE + 4, FOREST_ENTRY.y + 16, OK_EXIT);
  ex.a = MAP_GROUNDS; ex.hitW = 20; ex.hitH = 48;
  m.rebuildSolid();
}
