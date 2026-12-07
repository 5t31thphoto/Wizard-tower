#include "world.h"
#include "data.h"

// ------------------------------------------------------------------ fixed places
const Spot KEEP_DOOR = {320, 200};           // the tower door on the grounds
const Spot ROAD_IN = {-12, 368};             // visitors walk in along the road from the west
const Spot PATH_TURN = {320, 368};           // where the road meets the tower path
const Spot FOREST_EXIT = {8, 152};           // west edge of the grounds, toward the forest
const Spot GROUNDS_FROM_FOREST = {40, 152};
const Spot GROUNDS_FROM_SHOP = {320, 216};
const Spot SHOP_DOOR = {168, 232};
const Spot SHOP_SERVE = {168, 120};          // behind the counter
const Spot SHOP_CUSTOMER = {168, 168};       // in front of it
const Spot SHOP_BED = {40, 200};
const Spot FOREST_ENTRY = {744, 248};
const Spot SHELF_POS[6] = {{72, 84}, {128, 84}, {40, 150}, {40, 200}, {280, 172}, {280, 214}};
const Spot NIGHT_SPAWN[3] = {{64, 120}, {-10, 368}, {650, 260}};   // the portal, the road, the east meadow

Spot plotPos(int i) {
  Spot s;
  s.x = (int16_t)((27 + (i % 3) * 3) * TILE);
  s.y = (int16_t)((8 + (i / 3) * 3) * TILE);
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
  for (int i = 0; i < w * h; i++) solid[i] = ground[i] == G_WALL ? 1 : 0;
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
  float d = sqrtf(dist2(ax, ay, bx, by));
  int n = (int)(d / 4) + 1;
  for (int i = 0; i <= n; i++) {
    float t = (float)i / n;
    float x = ax + (bx - ax) * t, y = ay + (by - ay) * t;
    // check the body's width too
    for (int k = -1; k <= 1; k += 2) {
      int tx = (int)((x + k * 4) / TILE), ty = (int)(y / TILE);
      if (!m.free(tx, ty)) return false;
    }
  }
  return true;
}

bool findPath(const Map &m, float sx, float sy, int gx, int gy, Path &out, const Obj *nextTo) {
  out.n = out.i = 0;
  int W = m.w, H = m.h;
  int st = (int)sy / TILE * W + (int)sx / TILE;
  if (st < 0 || st >= W * H) return false;
  for (int i = 0; i < W * H; i++) s_prev[i] = -1;
  int qh = 0, qt = 0;
  s_queue[qt++] = (int16_t)st;
  s_prev[st] = (int16_t)st;
  int goal = -1;
  bool goalFree = m.free(gx, gy);
  while (qh < qt) {
    int c = s_queue[qh++];
    int cx = c % W, cy = c / W;
    if (nextTo ? adjacentTo(m, cx, cy, nextTo) : (cx == gx && cy == gy)) { goal = c; break; }
    static const int DX[8] = {1, -1, 0, 0, 1, 1, -1, -1}, DY[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    for (int k = 0; k < 8; k++) {
      int nx = cx + DX[k], ny = cy + DY[k];
      if (!m.inside(nx, ny)) continue;
      int n = ny * W + nx;
      if (s_prev[n] >= 0) continue;
      bool ok = m.free(nx, ny) || (!nextTo && !goalFree && nx == gx && ny == gy);
      if (!ok) continue;
      if (k >= 4 && (!m.free(cx + DX[k], cy) || !m.free(cx, cy + DY[k]))) continue;   // no corner cutting
      s_prev[n] = (int16_t)c;
      s_queue[qt++] = (int16_t)n;
    }
  }
  if (goal < 0) return false;
  // walk back
  int tmp[256], n = 0;
  for (int c = goal; c != st && n < 256; c = s_prev[c]) tmp[n++] = c;
  // smooth: from where we stand, skip to the farthest tile we can walk to in a straight line
  float cx = sx, cy = sy;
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

void buildGrounds(Map &m, int plots) {
  m.id = MAP_GROUNDS; m.w = 40; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 777;
  // grass with a few lighter patches (smooth blobs, not a checkerboard)
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) {
      float v = sinf(x * 0.37f + 1.3f) * sinf(y * 0.41f + 0.4f) + 0.6f * sinf((x + y) * 0.23f) * cosf((x - y) * 0.19f + 2.0f);
      (void)v; m.ground[y * m.w + x] = G_GRASS;
    }
  fillG(m, 0, 22, 39, 23, G_DIRT);        // the road
  fillG(m, 19, 13, 20, 21, G_DIRT);       // the tower path
  fillG(m, 16, 12, 23, 13, G_COBBLE);     // the yard
  fillG(m, 0, 9, 15, 9, G_DIRT);          // to the forest
  fillG(m, 1, 10, 14, 10, G_DIRT);
  fillG(m, 15, 9, 16, 12, G_DIRT);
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
  m.add(SPR_W_FENCE_LONG, 460, 122);
  m.add(SPR_W_FENCE_LONG_B, 524, 122);
  m.add(SPR_W_FENCE_POST, 576, 122);
  Obj &well = m.add(SPR_W_WELL, 410, 168, OK_WELL, 0, -1, 0, 0);
  (void)well;
  m.add(SPR_W_SCRYING_CAULDRON, 392, 184, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_B_GREENHOUSE, 600, 112, OK_DECOR, -2, -3, 2, -1);
  // the portal, where the night comes from
  Obj &portal = m.add(SPR_W_PORTAL_ARCH, 64, 120, OK_PORTAL, -1, -1, 1, 0);
  (void)portal;
  // the road: stall, lanterns, sign, a cottage on the far side
  m.add(SPR_W_MARKET_STALL, 400, 340, OK_DECOR, -1, -1, 1, 0);
  m.add(SPR_W_LANTERN_POST, 296, 260, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_LANTERN_POST, 344, 260, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_LANTERN_POST_C, 296, 340, OK_DECOR, 0, 0, 0, 0);
  Obj &sign = m.add(SPR_W_SIGN_A, 280, 360, OK_SIGN, 0, 0, 0, 0);
  (void)sign;
  m.add(SPR_B_COTTAGE, 600, 476, OK_DECOR, -2, -3, 2, -1);
  m.add(SPR_W_POND, 150, 470, OK_DECOR, -2, -2, 2, -1);
  m.add(SPR_W_BANNER_PURPLE, 250, 200, OK_DECOR, 0, 0, 0, 0);
  m.add(SPR_W_BANNER_BLUE, 392, 220, OK_DECOR, 0, 0, 0, 0);
  // the forest edge: trees along the north and west (a gap for the forest path)
  static const uint16_t TREES[] = {SPR_W_TREE_OAK, SPR_W_PINE, SPR_W_TREE_TEAL, SPR_W_TREE_OAK_B, SPR_W_PINE_B, SPR_W_TREE_TEAL_B, SPR_W_TREE_PINK, SPR_W_TREE_ROUND};
  for (int x = 8; x < 640; x += 30 + (int)(r.next() % 14)) {
    if (x > 240 && x < 400) continue;   // behind the tower
    m.add(TREES[r.next() % 8], x, 44 + (int)(r.next() % 14), OK_DECOR, 0, -1, 0, 0);
  }
  for (int y = 180; y < 340; y += 34 + (int)(r.next() % 12))
    m.add(TREES[r.next() % 8], 14 + (int)(r.next() % 10), y, OK_DECOR, 0, -1, 0, 0);
  for (int y = 410; y < 480; y += 36)
    m.add(TREES[r.next() % 8], 30 + (int)(r.next() % 20), y, OK_DECOR, 0, -1, 0, 0);
  // the east meadow
  m.add(SPR_W_TREE_PLUM, 620, 220, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_PINE, 630, 330, OK_DECOR, 0, -1, 0, 0);
  // flowers and bushes (no footprint: just pretty)
  static const uint16_t SMALL[] = {SPR_W_FLOWER_PATCH, SPR_W_FLOWER_S, SPR_W_FLOWER_S2, SPR_W_BUSH_SMALL, SPR_W_FLOWER_BLUE, SPR_W_BUSH_FLOWERS, SPR_W_SPROUT_TINY};
  for (int k = 0; k < 40; k++) {
    int x = 60 + (int)(r.next() % 560), y = 70 + (int)(r.next() % 400);
    int tx = x / TILE, ty = y / TILE;
    if (m.ground[ty * m.w + tx] != G_GRASS && m.ground[ty * m.w + tx] != G_GRASS_B) continue;
    if (x > 250 && x < 390 && y < 230) continue;
    if (x > 420 && x < 590 && y > 110 && y < 330) continue;
    m.add(SMALL[r.next() % 7], x, y);
  }
  Obj &ex = m.add(NO_SPRITE, FOREST_EXIT.x, FOREST_EXIT.y + 8, OK_EXIT);
  ex.a = MAP_FOREST; ex.hitW = 24; ex.hitH = 40;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the shop
void buildShop(Map &m, int shelves) {
  m.id = MAP_SHOP; m.w = 20; m.h = 15; m.nObj = 0; m.indoor = true;
  for (int i = 0; i < m.w * m.h; i++) m.ground[i] = G_FLOOR;
  fillG(m, 0, 0, 19, 4, G_WALL);
  fillG(m, 0, 0, 0, 14, G_WALL);
  fillG(m, 19, 0, 19, 14, G_WALL);
  m.add(SPR_W_RUG_PURPLE, 168, 214);
  m.add(SPR_W_RUG_GREEN, 96, 150);
  m.add(SPR_W_FRAMES, 176, 56);
  m.add(SPR_W_BANNER_PURPLE_B, 216, 64);
  Obj &bk = m.add(SPR_W_BOOKCASE, 26, 84, OK_BOOKCASE, 0, -1, 0, -1);
  (void)bk;
  for (int i = 0; i < shelves && i < 6; i++) {
    uint16_t spr = i < 2 ? SPR_W_SHELF_POTIONS : SPR_W_SHELF_LADDER;
    Obj &o = m.add(spr, SHELF_POS[i].x, SHELF_POS[i].y, OK_SHELF, i < 2 ? -1 : 0, -1, i < 2 ? 1 : 0, -1);
    o.a = (int16_t)i;
  }
  m.add(SPR_W_ALCHEMY_STATION, 262, 104, OK_CAULDRON, -2, -2, 2, -1);
  // the counter: three tables in a row
  for (int k = 0; k < 3; k++) m.add(SPR_W_TABLE_WOOD, 140 + k * 28, 152, OK_COUNTER, 0, -1, 0, -1);
  m.add(SPR_W_HOURGLASS, 196, 128);
  m.add(SPR_W_BED_PURPLE, SHOP_BED.x, SHOP_BED.y + 30, OK_BED, 0, -1, 0, -1);
  m.add(SPR_W_CANDELABRA, 300, 100, OK_DECOR, 0, -1, 0, -1);
  m.add(SPR_W_LANTERN_POTION, 120, 236);
  m.add(SPR_W_POTTED_PLANT, 220, 236);
  m.add(SPR_W_CHEST_BIG, 300, 236, OK_DECOR, -1, -1, 0, -1);
  Obj &d = m.add(NO_SPRITE, SHOP_DOOR.x, SHOP_DOOR.y + 8, OK_EXIT);
  d.a = MAP_GROUNDS; d.hitW = 32; d.hitH = 20;
  m.rebuildSolid();
}

// ------------------------------------------------------------------ the forest
void buildForest(Map &m, int zonesOpen) {
  m.id = MAP_FOREST; m.w = 48; m.h = 30; m.nObj = 0; m.indoor = false;
  Rng r; r.s = 4242;
  for (int y = 0; y < m.h; y++)
    for (int x = 0; x < m.w; x++) {
      int zone = x >= 30 ? 0 : (x >= 14 ? 1 : 2);
      float v = sinf(x * 0.33f) * sinf(y * 0.47f + 1.0f);
      (void)v; uint8_t g = zone == 0 ? G_GRASS : G_DARK;
      m.ground[y * m.w + x] = g;
    }
  // a winding trail east to west
  int ty = 15;
  for (int x = 47; x >= 0; x--) {
    fillG(m, x, ty, x, ty + 1, G_DIRT);
    if ((x % 5) == 0) ty = clampi(ty + (int)(r.next() % 3) - 1, 6, 22);
  }
  static const uint16_t T0[] = {SPR_W_TREE_OAK, SPR_W_PINE, SPR_W_TREE_OAK_B, SPR_W_TREE_YOUNG, SPR_W_PINE_B, SPR_W_TREE_ROUND};
  static const uint16_t T1[] = {SPR_W_TREE_TEAL, SPR_W_TREE_TEAL_B, SPR_W_PINE, SPR_W_TREE_DEAD, SPR_W_TREE_TEAL_SMALL};
  static const uint16_t T2[] = {SPR_W_TREE_PINK, SPR_W_TREE_PINK_SMALL, SPR_W_TREE_DEAD_B, SPR_W_PINE_SMALL};
  // trees on a jittered grid, kept off the trail
  for (int gy = 2; gy < 30; gy += 3)
    for (int gx = 1; gx < 48; gx += 3) {
      int x = gx * TILE + (int)(r.next() % 24), y = gy * TILE + (int)(r.next() % 20);
      int tx = x / TILE, tyy = (y - 1) / TILE;
      bool nearTrail = false;
      for (int dy = -2; dy <= 2; dy++)
        if (m.inside(tx, tyy + dy) && m.ground[(tyy + dy) * m.w + tx] == G_DIRT) nearTrail = true;
      if (nearTrail || r.chance(0.35f)) continue;
      int zone = tx >= 30 ? 0 : (tx >= 14 ? 1 : 2);
      uint16_t spr = zone == 0 ? T0[r.next() % 6] : zone == 1 ? T1[r.next() % 5] : T2[r.next() % 4];
      m.add(spr, x, y, OK_DECOR, 0, -1, 0, 0);
    }
  // the finds: each zone gets its own kinds, at seeded spots near the trail
  int slot = 0;
  for (int zone = 0; zone < 3; zone++) {
    int x0 = zone == 0 ? 31 : (zone == 1 ? 15 : 1), x1 = zone == 0 ? 45 : (zone == 1 ? 28 : 12);
    for (int k = 0; k < 14 && slot < 64; k++) {
      int tries = 0;
      while (tries++ < 40) {
        int tx = x0 + (int)(r.next() % (x1 - x0 + 1)), tyy = 3 + (int)(r.next() % 24);
        if (!m.inside(tx, tyy) || m.ground[tyy * m.w + tx] == G_DIRT) continue;
        bool clash = false;
        for (int o = 0; o < m.nObj; o++)
          if (abs(m.objs[o].x / TILE - tx) <= 1 && abs((m.objs[o].y - 1) / TILE - tyy) <= 1) clash = true;
        if (clash) continue;
        Obj &o = m.add(0, tx * TILE + TILE / 2, (tyy + 1) * TILE, OK_NODE, 0, 0, 0, 0);
        o.b = (int16_t)slot++;
        o.a = (int16_t)zone;   // the game picks the kind from the zone's list
        break;
      }
    }
  }
  // the barriers between zones
  for (int y = 0; y < 30; y++) {
    if (!(zonesOpen & 1)) { Obj &b = m.add(SPR_W_BUSH_SPIKY, 30 * TILE + 8, (y + 1) * TILE, OK_BRAMBLE, 0, 0, 0, 0); b.a = 1; }
    if (!(zonesOpen & 2)) { Obj &b = m.add(y % 2 ? SPR_W_CRYSTAL_PURPLE : SPR_W_ROCK_A, 14 * TILE + 8, (y + 1) * TILE, OK_BRAMBLE, 0, 0, 0, 0); b.a = 2; }
  }
  // critters and decoration
  static const uint16_t SMALL[] = {SPR_W_FLOWER_PATCH, SPR_W_BUSH_SMALL, SPR_W_FLOWER_S, SPR_W_SPROUT_TINY, SPR_W_BUSH_S, SPR_W_ROCK_S, SPR_W_MUSHROOM_RED_T};
  for (int k = 0; k < 50; k++) m.add(SMALL[r.next() % 7], 20 + (int)(r.next() % 740), 30 + (int)(r.next() % 440));
  m.add(SPR_W_STATUE_PURPLE, 7 * TILE, 12 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_OBELISK, 4 * TILE, 20 * TILE, OK_DECOR, 0, -1, 0, 0);
  m.add(SPR_W_SKULL_FLOWERS, 20 * TILE, 8 * TILE);
  Obj &ex = m.add(NO_SPRITE, 47 * TILE + 4, FOREST_ENTRY.y + 16, OK_EXIT);
  ex.a = MAP_GROUNDS; ex.hitW = 20; ex.hitH = 48;
  m.rebuildSolid();
}
