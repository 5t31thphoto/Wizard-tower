// Drawing the world: ground, then everything standing on it sorted by where its feet are,
// then light (dusk tint through the palette, glowing lamps at night) and effects.
#include "game.h"

static uint16_t lutDark[256];       // the deep forest floor
static float L_R = 1, L_G = 1, L_B = 1, L_BRIGHT = 1;
static bool darkOutside = false;    // night-ish: lamps glow

static uint16_t lit(uint16_t c) {   // tint a plain colour the way the palette is tinted
  int r = ((c >> 11) & 31) << 3, g = ((c >> 5) & 63) << 2, b = (c & 31) << 3;
  return rgb565(clampi((int)(r * L_R * L_BRIGHT), 0, 255), clampi((int)(g * L_G * L_BRIGHT), 0, 255), clampi((int)(b * L_B * L_BRIGHT), 0, 255));
}

static void light(float r, float g, float b, float br, float sat) {
  L_R = r; L_G = g; L_B = b; L_BRIGHT = br;
  gfx.setLight(r, g, b, br, sat);
  for (int i = 0; i < 256; i++) {
    float pr = PALETTE_RGB[i * 3], pg = PALETTE_RGB[i * 3 + 1], pb = PALETTE_RGB[i * 3 + 2];
    lutDark[i] = rgb565(clampi((int)(pr * r * br * 0.62f), 0, 255), clampi((int)(pg * g * br * 0.72f), 0, 255), clampi((int)(pb * b * br * 0.80f), 0, 255));
  }
}

// the blackthorn snare, drawn flat on the ground: a loop of thorny stems (and red when it bites)
void snareMark(int cx, int cy, int r, bool hot) {
  uint16_t stem = hot ? 0xF9A6 : rgb565(86, 58, 40), thorn = hot ? 0xFFE0 : rgb565(170, 150, 120);
  gfx.ring(cx, cy, r, stem); gfx.ring(cx, cy, r - 1, stem);
  for (int k = 0; k < 8; k++) {
    float a = k * 0.785f + 0.3f;
    int tx = cx + (int)(cosf(a) * r), ty = cy + (int)(sinf(a) * r * 0.7f);
    gfx.fill(tx, ty - 1, 1, 3, thorn); gfx.fill(tx - 1, ty, 3, 1, thorn);
  }
}

static int lastKey = -1;
void Game::setLighting() {
  int key;
  if (inTower(cur) && !night) key = 1000 + cur;
  else if (night) key = 2000 + (cur == MAP_FOREST ? 1 : 0);
  else if (cur == MAP_AWAY && awayKind == AW_REALM) key = 3000 + ((realmDepth - 1) / 5) % 4;
  else key = (int)(s.minute / 6) + (cur == MAP_FOREST ? 500 : 0) + (cur == MAP_AWAY && awayKind == AW_FEN ? 700 : 0) + (raining ? 300 : 0);
  if (key == lastKey) return;
  lastKey = key;
  darkOutside = false;
  if (cur == MAP_QUARTERS && !night) { light(1.06f, 0.92f, 0.78f, 0.92f, 0.95f); return; }   // firelight, no windows
  if (cur == MAP_LAB && !night) { light(0.98f, 0.98f, 1.02f, 0.95f, 1.0f); return; }
  if (inTower(cur) && !night) { light(1.04f, 0.97f, 0.88f, 0.97f, 1.0f); return; }
  if (night) { light(0.66f, 0.76f, 1.0f, 0.76f, 0.7f); darkOutside = true; return; }
  if (cur == MAP_AWAY && awayKind == AW_REALM) {
    // the mid-realm: always dusk, a different cast to each band of depths
    static const float T[4][3] = {{0.80f, 0.70f, 1.00f}, {0.95f, 0.70f, 0.80f}, {0.70f, 0.85f, 1.00f}, {0.90f, 0.75f, 0.95f}};
    int b = ((realmDepth - 1) / 5) % 4;
    light(T[b][0], T[b][1], T[b][2], 0.78f, 0.8f); darkOutside = true; return;
  }
  float m = s.minute, r = 1, g = 1, b = 1, br = 1, sat = 1;
  if (m < 7.5f * 60) { float t = (m - 360) / 90.0f; r = 1.0f; g = 0.85f + 0.15f * t; b = 0.85f + 0.15f * t; br = 0.82f + 0.18f * t; }
  else if (m > 16.5f * 60) {
    float t = clampf((m - 990) / 150.0f, 0, 1);
    r = 1.0f; g = 1.0f - 0.22f * t; b = 1.0f - 0.40f * t; br = 1.0f - 0.25f * t; sat = 1.0f + 0.1f * t;
    if (t > 0.6f) darkOutside = true;
  }
  if (raining) { br *= 0.86f; sat *= 0.8f; b *= 1.05f; }
  if (cur == MAP_FOREST) { g *= 1.02f; br *= 0.93f; }
  if (cur == MAP_AWAY && awayKind == AW_FEN) { r *= 0.94f; g *= 1.0f; b *= 0.96f; br *= 0.86f; sat *= 0.75f; }   // mist
  light(r, g, b, br, sat);
}

// ------------------------------------------------------------------ ground
static void soilTile(int x, int y, bool wet) {
  uint16_t a = lit(wet ? rgb565(74, 50, 38) : rgb565(108, 74, 52)), b = lit(wet ? rgb565(58, 38, 30) : rgb565(86, 58, 42));
  gfx.fill(x, y, 16, 16, a);
  for (int k = 2; k < 16; k += 5) gfx.fill(x + 1, y + k, 14, 2, b);
}

static void floorTile(int x, int y, int tx, int ty) {
  uint16_t a = lit(rgb565(122, 84, 58)), b = lit(rgb565(104, 70, 48)), line = lit(rgb565(70, 46, 34));
  gfx.fill(x, y, 16, 16, ((tx + ty) & 1) ? a : b);
  gfx.fill(x, y + 7, 16, 1, line);
  gfx.fill(x, y + 15, 16, 1, line);
  gfx.fill(x + ((ty * 7) & 15), y, 1, 7, line);
  gfx.fill(x + ((ty * 7 + 8) & 15), y + 8, 1, 7, line);
}

static void wallTile(int x, int y, int tx, int ty, int mapH) {
  (void)mapH;
  uint16_t stone = lit(rgb565(74, 62, 92)), stone2 = lit(rgb565(64, 52, 82)), mortar = lit(rgb565(40, 32, 52));
  if (ty == 4) {   // the skirting along the back wall
    gfx.fill(x, y, 16, 16, lit(rgb565(92, 60, 44)));
    gfx.fill(x, y, 16, 2, lit(rgb565(140, 98, 66)));
    gfx.fill(x, y + 14, 16, 2, lit(rgb565(54, 36, 28)));
    return;
  }
  gfx.fill(x, y, 16, 16, ((tx * 3 + ty) % 4 == 0) ? stone2 : stone);
  gfx.fill(x, y + 7, 16, 1, mortar);
  gfx.fill(x, y + 15, 16, 1, mortar);
  gfx.fill(x + ((ty & 1) ? 4 : 12), y, 1, 7, mortar);
  gfx.fill(x + ((ty & 1) ? 12 : 4), y + 8, 1, 7, mortar);
}

static bool isFlat(uint16_t spr) {
  return spr == SPR_W_RUG_PURPLE || spr == SPR_W_RUG_GREEN || spr == SPR_W_POND || spr == SPR_W_STAIRS_DOWN ||
         spr == SPR_W_RUG_ROUND || spr == SPR_W_RUG_LONG || spr == SPR_W_RUG_SQUARE;
}

static bool glows(uint16_t spr) {
  return spr == SPR_W_LANTERN_POST || spr == SPR_W_LANTERN_POST_C || spr == SPR_W_LAMP_POST_B || spr == SPR_W_POST_LAMP ||
         spr == SPR_W_CANDELABRA || spr == SPR_W_LANTERN_POTION || spr == SPR_W_PUMPKIN_LANTERN || spr == SPR_W_SIGN_LAMP;
}

// ------------------------------------------------------------------ everything standing up
enum DrawKind : uint8_t { D_OBJ = 0, D_VIS, D_WIZ, D_EN, D_DEF, D_PICK, D_FAM, D_CROP };
struct DItem { int16_t y; uint8_t kind; int16_t i; };
static DItem items[420];

static int cmpItems(const void *a, const void *b) { return ((const DItem *)a)->y - ((const DItem *)b)->y; }

static void bubble(int cx, int by, uint16_t icon, const char *txt) {
  int w = icon != 0xFFFF ? 20 : gfx.textW(txt) + 8, h = icon != 0xFFFF ? 20 : 14;
  int x = cx - w / 2, y = by - h - 4;
  gfx.fill(x, y, w, h, 0xFFDF);
  gfx.rect(x, y, w, h, ui::INK);
  gfx.fill(cx - 2, y + h, 5, 2, 0xFFDF);
  gfx.fill(cx - 1, y + h + 2, 3, 2, 0xFFDF);
  if (icon != 0xFFFF) gfx.sprBox(icon, x + 2, y + 2, 16, 16);
  else gfx.text(x + 4, y + 2, txt, ui::INK);
}

static void coin(int x, int y) {
  gfx.circle(x, y, 4, ui::GOLD);
  gfx.circle(x - 1, y - 1, 2, 0xFFF0);
}

void Game::drawWorld() {
  Map &m = maps[cur];
  int cx = (int)floorf(camX), cy = (int)floorf(camY);
  // ---- ground ----
  int tx0 = cx / TILE - (cx < 0 ? 1 : 0), ty0 = cy / TILE - (cy < 0 ? 1 : 0);
  for (int ty = ty0; ty <= ty0 + SCR_H / TILE + 1; ty++)
    for (int tx = tx0; tx <= tx0 + SCR_W / TILE + 1; tx++) {
      int x = tx * TILE - cx, y = ty * TILE - cy;
      if (!m.inside(tx, ty)) {
        if (m.indoor) gfx.fill(x, y, 16, 16, 0x0841);
        else gfx.tile(SPR_T_GRASS, x, y, cur == MAP_FOREST ? lutDark : gfx.lutWorld);
        continue;
      }
      uint8_t g = m.ground[ty * m.w + tx];
      switch (g) {
        case G_GRASS: gfx.tile(SPR_T_GRASS, x, y, gfx.lutWorld); break;
        case G_GRASS_B: gfx.tile(SPR_T_GRASS_B, x, y, gfx.lutWorld); break;
        case G_DIRT: gfx.tile(SPR_T_DIRT, x, y, cur == MAP_FOREST && forestZone(tx) > 0 ? lutDark : gfx.lutWorld); break;
        case G_SAND: gfx.tile(SPR_T_SAND, x, y, gfx.lutWorld); break;
        case G_COBBLE: gfx.tile(SPR_T_COBBLE, x, y, gfx.lutWorld); break;
        case G_COBBLE_B: gfx.tile(SPR_T_COBBLE_B, x, y, gfx.lutWorld); break;
        case G_FLOOR: floorTile(x, y, tx, ty); break;
        case G_WALL: wallTile(x, y, tx, ty, m.h); break;
        case G_SOIL: {
          bool wet = false;
          for (int i = 0; i < s.nPlots; i++) {
            Spot p = plotPos(i);
            if (tx >= p.x / TILE && tx <= p.x / TILE + 1 && ty >= p.y / TILE && ty <= p.y / TILE + 1) wet = s.plots[i].watered || raining;
          }
          soilTile(x, y, wet);
          break;
        }
        case G_DARK: gfx.tile(((tx * 7 + ty * 3) % 5) ? SPR_T_GRASS : SPR_T_GRASS_B, x, y, lutDark); break;
        case G_WATER: {
          // dark water with slow ripples, a paler lip where it meets the bank
          gfx.fill(x, y, 16, 16, lit(rgb565(46, 84, 112)));
          for (int k = 0; k < 3; k++) {
            int rx = (tx * 13 + ty * 7 + k * 5 + (int)(tsec * 3 + k)) & 15, ry = (k * 5 + ty * 3 + tx) % 15;
            gfx.fill(x + (rx > 11 ? 11 : rx), y + ry, 5, 1, lit(rgb565(96, 146, 176)));
          }
          if (m.inside(tx, ty - 1) && m.ground[(ty - 1) * m.w + tx] != G_WATER) gfx.fill(x, y, 16, 2, lit(rgb565(132, 170, 150)));
          break;
        }
        case G_VOID: {
          // the nothing between the mid-realm's paths, and its far stars
          gfx.fill(x, y, 16, 16, rgb565(8, 4, 16));
          uint32_t h = ((uint32_t)tx * 73856093u) ^ ((uint32_t)ty * 19349663u);
          if ((h & 7) == 0) { int tw = (int)(tsec * 2 + (h >> 4)) % 5; gfx.fill(x + ((h >> 8) & 15), y + ((h >> 12) & 15), 1, 1, tw ? rgb565(110, 90, 160) : 0xFFFF); }
          // the ground breaks off here: a rock face below any path above, and a pale lip on the other sides
          auto edgeOf = [&](int ex, int ey) { return m.inside(ex, ey) && m.ground[ey * m.w + ex] != G_VOID; };
          if (edgeOf(tx, ty - 1)) {
            gfx.fill(x, y, 16, 6, lit(rgb565(70, 52, 78)));
            gfx.fill(x, y + 6, 16, 2, lit(rgb565(40, 28, 48)));
            for (int k = 0; k < 4; k++) gfx.fill(x + ((h >> (k * 3)) & 15), y + 1 + (k & 1) * 2, 2, 1, lit(rgb565(100, 80, 110)));
          }
          uint16_t lip = lit(rgb565(150, 120, 170));
          if (edgeOf(tx - 1, ty)) gfx.fill(x, y, 1, 16, lip);
          if (edgeOf(tx + 1, ty)) gfx.fill(x + 15, y, 1, 16, lip);
          if (edgeOf(tx, ty + 1)) gfx.fill(x, y + 15, 16, 1, lip);
          break;
        }
      }
    }
  // the shop's back wall gets a few windows; the study one, the lab a skylight's worth
  if (cur == MAP_SHOP || cur == MAP_STUDY || cur == MAP_LAB) {
    static const int WX[3][2] = {{88, 248}, {164, -1}, {104, 196}};
    int row = cur == MAP_SHOP ? 0 : cur == MAP_STUDY ? 1 : 2;
    for (int k = 0; k < 2; k++) {
      if (WX[row][k] < 0) continue;
      int wx = WX[row][k] - cx, wy = 14 - cy;
      gfx.fill(wx, wy, 28, 34, lit(rgb565(40, 30, 50)));
      uint16_t sky = night ? rgb565(30, 40, 90) : (s.minute > 17 * 60 ? rgb565(250, 150, 90) : rgb565(150, 200, 240));
      gfx.fill(wx + 3, wy + 3, 22, 28, sky);
      gfx.fill(wx + 13, wy + 3, 2, 28, lit(rgb565(40, 30, 50)));
      gfx.fill(wx + 3, wy + 16, 22, 2, lit(rgb565(40, 30, 50)));
    }
  }
  drawAway();   // the river's ferry, the realm's glimmer
  // flat things (rugs, ponds) lie on the ground
  for (int k = 0; k < m.nObj; k++) {
    Obj &o = m.objs[k];
    if (o.hidden || o.sprite == NO_SPRITE || !isFlat(o.sprite)) continue;
    bool scenery = inTower(cur) && o.sprite != SPR_W_STAIRS_DOWN;   // rugs are floor; the stairs are a way out
    gfx.sprFeet(o.sprite, o.x - cx, o.y - cy, o.flip, scenery ? gfx.lutBack : gfx.lutWorld);
  }
  // the tap marker
  if (markerT > 0) {
    int r = (int)(3 + (0.6f - markerT) * 14);
    gfx.ring((int)markerX - cx, (int)markerY - cy, r, ui::GOLD);
  }
  // the defences' ground: fire runes, the creatures' route while building, placement hints, reach rings
  if (cur == MAP_GROUNDS) {
    for (int k = 0; k < s.nDefs; k++) {
      DefState &d = s.defs[k];
      if (d.type == DF_SNARE) {
        // the snare: a loop of blackthorn laid flat on the path
        int r = d.level >= GREATER_LEVEL ? 11 : 6;
        snareMark(d.tx * TILE + 8 - cx, d.ty * TILE + 10 - cy, r, defRt[k].fireT > 0);
        if (d.level >= GREATER_LEVEL && night) gfx.glow(d.tx * TILE + 8 - cx, d.ty * TILE + 10 - cy, 16, 255, 210, 90, 40);
        else for (int l = 1; l < d.level; l++) gfx.fill(d.tx * TILE - cx + 3 + l * 4, d.ty * TILE - cy + 15, 3, 2, ui::GOLD);
        continue;
      }
      if (d.type != DF_FIRERUNE) continue;
      int x = d.tx * TILE - cx, y = d.ty * TILE - cy;
      bool off = defRt[k].frozenT > 0;
      uint16_t c = off ? 0x6182 : (defRt[k].fireT > 0 ? 0xFFE0 : 0xFC60);
      gfx.ring(x + 8, y + 10, 6, c); gfx.ring(x + 8, y + 10, 4, c);
      if (d.level >= GREATER_LEVEL) { gfx.ring(x + 8, y + 10, 11, c); gfx.ring(x + 8, y + 10, 9, c); }
      gfx.line(x + 4, y + 10, x + 12, y + 10, c); gfx.line(x + 8, y + 6, x + 8, y + 14, c);
      if (!off && night) gfx.glow(x + 8, y + 10, 10, 255, 120, 30, 60);
      for (int l = 1; l < d.level; l++) gfx.fill(x + 3 + l * 4, y + 15, 3, 2, ui::GOLD);
    }
    if (night && (nightPhase == 0 || placing)) {
      // where they'll walk: red dots on the route
      int ty0 = clampi(cy / TILE, 0, m.h - 1), ty1 = clampi((cy + SCR_H) / TILE + 1, 0, m.h - 1);
      int tx0 = clampi(cx / TILE, 0, m.w - 1), tx1 = clampi((cx + SCR_W) / TILE + 1, 0, m.w - 1);
      for (int ty = ty0; ty <= ty1; ty++)
        for (int tx = tx0; tx <= tx1; tx++) {
          if (routeMask[ty * m.w + tx] != 1) continue;
          int phase = ((tx + ty) + (int)(tsec * 6)) % 4;
          gfx.fillA(tx * TILE + 6 - cx, ty * TILE + 6 - cy, 4, 4, 0xF800, phase == 0 ? 230 : 130);
        }
      if (placing) {
        // green where it can go
        for (int ty = ty0; ty <= ty1; ty++)
          for (int tx = tx0; tx <= tx1; tx++)
            if (canPlace(placing - 1, tx, ty)) gfx.fillA(tx * TILE + 1 - cx, ty * TILE + 1 - cy, 14, 14, 0x07E0, 60);
      }
    }
    if (panel == P_TOWER && selDef >= 0 && selDef < s.nDefs) {
      DefState &d = s.defs[selDef];
      int x = d.tx * TILE + 8 - cx, y = d.ty * TILE + 14 - cy;
      int r = (int)defRange(d);
      if (DEFENCES[d.type].kind == DK_TOWER) { gfx.ring(x, y - 8, r, ui::GOLD); gfx.ring(x, y - 8, r - 1, ui::GOLD); }
      gfx.rect(d.tx * TILE - cx, d.ty * TILE - cy, 16, 16, ui::GOLD);
    }
  }
  // ---- sort everything with feet ----
  int n = 0;
  for (int k = 0; k < m.nObj && n < 400; k++) {
    Obj &o = m.objs[k];
    if (o.hidden || isFlat(o.sprite)) continue;
    if (o.sprite == NO_SPRITE && o.kind != OK_PLOT && o.kind != OK_EXIT) continue;
    if (o.x - cx < -80 || o.x - cx > SCR_W + 80 || o.y - cy < -10 || o.y - cy > SCR_H + 200) continue;
    items[n++] = {o.y, (uint8_t)(o.kind == OK_PLOT ? D_CROP : D_OBJ), (int16_t)k};
  }
  for (int i = 0; i < 6; i++) if (vis[i].active && vis[i].map == cur) items[n++] = {(int16_t)vis[i].w.y, D_VIS, (int16_t)i};
  items[n++] = {(int16_t)wiz.y, D_WIZ, 0};
  if (cur == MAP_SHOP && fetchActive()) items[n++] = {(int16_t)SHOP_SERVE.y, D_WIZ, 1};   // the fetch behind the counter
  if (cur == MAP_GROUNDS || wild) {
    for (int i = 0; i < 64; i++) if (en[i].alive) items[n++] = {(int16_t)en[i].y, D_EN, (int16_t)i};
    if (cur == MAP_GROUNDS) for (int i = 0; i < s.nDefs; i++) if (s.defs[i].type != DF_FIRERUNE && s.defs[i].type != DF_SNARE) items[n++] = {(int16_t)(s.defs[i].ty * TILE + 14), D_DEF, (int16_t)i};
    for (int i = 0; i < 40; i++) if (pk[i].alive) items[n++] = {(int16_t)pk[i].y, D_PICK, (int16_t)i};
    if (familiarT > 0) items[n++] = {(int16_t)famY, D_FAM, 0};
  }
  qsort(items, n, sizeof(DItem), cmpItems);
  for (int k = 0; k < n; k++) {
    DItem &it = items[k];
    switch (it.kind) {
      case D_OBJ: {
        Obj &o = m.objs[it.i];
        int x = o.x - cx, y = o.y - cy;
        if (o.kind == OK_EXIT && inTower(cur) && inTower(o.a) && o.a != MAP_GROUNDS) {
          // the stairs: a small chevron saying which way they go
          bool up = towerFloor(o.a) > towerFloor(cur);
          int bob = (int)(sinf(tsec * 4) * 2), ax = up ? x - 18 : x, ay = up ? y - 70 : y - 40;
          for (int r = 0; r < 4; r++) gfx.fill(ax - r, ay + (up ? r : -r) + bob, r * 2 + 1, 1, 0xFFE0);
          break;
        }
        if (o.kind == OK_PROP && o.a == PA_QUESTS) {
          // the notice board: a note pinned up for every errand on the go
          gfx.fill(x - 18, y - 26, 36, 24, lit(rgb565(96, 64, 40)));
          gfx.rect(x - 18, y - 26, 36, 24, lit(rgb565(60, 38, 24)));
          int k = 0;
          for (int q = 1; q < QUEST_COUNT && k < 4; q++) if (s.quests[q].state == 1) { gfx.fill(x - 15 + k * 8, y - 23 + (k & 1) * 4, 7, 9, lit(rgb565(236, 226, 196))); gfx.fill(x - 12 + k * 8, y - 23 + (k & 1) * 4, 2, 2, 0xF800); k++; }
          if (s.away.jobState == 1 && k < 4) { gfx.fill(x - 15 + k * 8, y - 23, 7, 9, lit(rgb565(220, 230, 200))); k++; }
          if (!k) gfx.fill(x - 6, y - 20, 12, 8, lit(rgb565(200, 190, 160)));
          break;
        }
        if (o.kind == OK_EXIT) {
          // a little bobbing arrow where you can leave
          int bob = (int)(sinf(tsec * 4) * 2);
          bool left = o.x < m.w * TILE / 2, down = cur == MAP_SHOP;
          if (o.a == MAP_AWAY && o.b == AW_RIVER && s.level < 4) break;          // not until the river's open to you
          if (o.a == MAP_AWAY && o.b == AW_FEN && !s.away.fenOpen) break;
          uint16_t c = 0xFFE0;
          if (down) { for (int r = 0; r < 5; r++) gfx.fill(x - r, y - 14 + bob + r, r * 2 + 1, 1, c); }
          else if (left) { for (int r = 0; r < 5; r++) gfx.fill(x + 4 + r + bob, y - 20 - r, 1, r * 2 + 1, c); }
          else { for (int r = 0; r < 5; r++) gfx.fill(x - 4 - r + bob, y - 20 - r, 1, r * 2 + 1, c); }
          break;
        }
        uint16_t spr = o.sprite;
        if (o.kind == OK_NODE) {
          int kind = objNode(o);
          spr = NODES[kind].sprite;
          if (!nodeReadyNow(o)) {
            if (!NODES[kind].chop) { gfx.sprFeet(SPR_W_SPROUT_TINY, x, y, false, gfx.lutWorld); break; }
            spr = SPR_W_STUMP;
          } else {
            // a little sparkle says "you can pick this"
            int sy = y - SPRITES[spr].h - 5 + (int)(sinf(tsec * 3 + o.b) * 2);
            uint16_t sc = ((int)(tsec * 4 + o.b) & 1) ? 0xFFE0 : 0xFFFF;
            gfx.fill(x - 1, sy - 3, 2, 7, sc); gfx.fill(x - 4, sy, 8, 1, sc);
          }
        }
        const SpriteDef &sd = SPRITES[spr];
        if (sd.w > 24 && !m.indoor) gfx.shadow(x, y - 1, sd.w / 3, 3, 70);
        // in the tower, anything you can't use is drawn as scenery: dimmer and greyer than the things you can
        gfx.sprFeet(spr, x, y, o.flip, inTower(cur) && o.kind == OK_DECOR && spr != SPR_W_STAIRS_UP ? gfx.lutBack : gfx.lutWorld);
        if (o.kind == OK_STATION) {
          int st = o.a, h = SPRITES[spr].h;
          if (!stationOpen(st)) {
            // under a dust sheet: grey, with a few folds
            gfx.sprSilhouette(spr, x - SPRITES[spr].w / 2, y - h, o.flip, rgb565(150, 146, 140), 215);
            for (int f = 0; f < 3; f++) gfx.fill(x - SPRITES[spr].w / 2 + 6 + f * (SPRITES[spr].w / 3), y - h + 6, 1, h - 10, rgb565(110, 106, 100));
          } else if (stationItem(st)) {
            bool rdy = stationReady(st);
            for (int b = 0; b < 3; b++) {
              float t = fmodf(tsec * (st == ST_ATHANOR ? 0.5f : 0.9f) + b * 0.33f, 1.0f);
              uint16_t c = rdy ? 0xFFE0 : st == ST_ATHANOR ? 0xFC60 : 0x87FF;
              gfx.circle(x - 6 + b * 6, y - h - 2 - (int)(t * 14), st == ST_ATHANOR ? 1 : 2, c, 200);
            }
            if (rdy) bubble(x, y - h - 18, ITEMS[stationItem(st)].sprite, nullptr);
          }
          break;
        }
        if (o.kind == OK_PROP && o.a == PA_SPIRE) {
          // the spire's focus: dark until it's woken, then it crackles, more with every rank
          int rank = s.research[RS_SPIRE];
          if (!rank) { gfx.sprSilhouette(spr, x - SPRITES[spr].w / 2, y - SPRITES[spr].h, false, rgb565(40, 50, 60), 120); break; }
          gfx.glow(x, y - 26, 18 + rank * 3, 120, 230, 255, 60 + (int)(sinf(tsec * 3) * 20));
          if (((int)(tsec * 6) % (8 - rank)) == 0) addFx(FX_BOLT_LINE, o.x, o.y - 38, 0xBFFF, nullptr, 0.12f, o.x + (int)(sinf(tsec * 17) * 14), o.y - 54);
          break;
        }
        if (o.kind == OK_CAULDRON && s.brewItem) {
          // bubbles while it brews, a sparkle when it's done
          for (int b = 0; b < 3; b++) {
            float t = fmodf(tsec * 0.8f + b * 0.33f, 1.0f);
            gfx.circle(x - 18 + b * 8, y - 52 - (int)(t * 16), 2, brewReady() ? 0xFFE0 : 0x87F0, 200);
          }
          if (brewReady()) bubble(x - 20, y - 66, ITEMS[s.brewItem].sprite, nullptr);
        }
        if (o.kind == OK_LOG && s.logs[o.a].crop != 255) {
          const LogState &L = s.logs[o.a];
          if (s.day >= L.readyDay) {
            // caps up: two of the mushroom on the log, and a sparkle
            uint16_t ms = LOG_CROPS[L.crop].sprite;
            gfx.sprFeet(ms, x - 6, y - 6, false, gfx.lutWorld);
            gfx.sprFeet(ms, x + 6, y - 4, true, gfx.lutWorld);
            int sy = y - sd.h - 8 + (int)(sinf(tsec * 3 + o.a) * 2);
            uint16_t sc = ((int)(tsec * 4 + o.a) & 1) ? 0xFFE0 : 0xFFFF;
            gfx.fill(x - 1, sy - 3, 2, 7, sc); gfx.fill(x - 4, sy, 8, 1, sc);
          } else {
            gfx.sprFeet(SPR_W_SPROUT_TINY, x - 4, y - 8, false, gfx.lutWorld);
          }
        }
        if (o.kind == OK_SHELF) {
          ShelfState &st = s.shelves[o.a];
          if (st.count) {
            int ix = x - 8, iy = y - sd.h + 4;
            gfx.sprBox(ITEMS[st.item].sprite, ix, iy, 16, 16, gfx.lutWorld);
            char b[6]; snprintf(b, sizeof(b), "%d", st.count);
            gfx.textShadow(ix + 13, iy + 8, b, 0xFFFF);
          } else {
            gfx.textShadow(x - 10, y - sd.h + 6, "empty", ui::DIM);
          }
        }
        break;
      }
      case D_CROP: {
        Obj &o = m.objs[it.i];
        PlotState &p = s.plots[o.a];
        int x = o.x - cx, y = o.y - cy;
        if (p.crop == 255) break;
        const CropDef &c = CROPS[p.crop];
        bool ripe = p.days >= c.days;
        for (int q = 0; q < 4; q++) {
          int px = x - 16 + 8 + (q & 1) * 16, py = y - 32 + 14 + (q >> 1) * 14;
          if (ripe) gfx.sprFeet(c.sprite, px, py, q & 1, gfx.lutWorld);
          else if (p.days == 0) { gfx.fill(px - 1, py - 3, 3, 3, lit(rgb565(80, 150, 60))); }
          else gfx.sprFeet(SPR_W_SPROUT_TINY, px, py, q & 1, gfx.lutWorld);
        }
        if (ripe && ((int)(tsec * 2) % 3) == 0) gfx.glow(x, y - 16, 14, 70, 70, 20, 80);
        if (!p.watered && !ripe && !raining && !night && panel != P_TITLE) bubble(x, y - 24, 0xFFFF, "water");
        break;
      }
      case D_VIS: {
        Visitor &v = vis[it.i];
        const VisitorDef &d = VISITORS[v.def];
        int x = (int)v.w.x - cx, y = (int)v.w.y - cy;
        int bob = v.w.moving ? (int)(fabsf(sinf(v.w.walkT * 10)) * 2) : 0;
        gfx.shadow(x, y, 6, 2, 90);
        gfx.sprFeet(d.sprite, x, y - bob, v.w.flip, gfx.lutWorld);
        if (v.carry && v.state != VS_WAIT) gfx.sprBox(ITEMS[v.carry].sprite, x + 3, y - 18, 12, 12, gfx.lutWorld);
        if (v.state == VS_WAIT) {
          int top = y - SPRITES[d.sprite].h - (int)(sinf(tsec * 3) * 2);
          if (d.kind == VK_REQUEST) bubble(x, top, ITEMS[d.want].sprite, nullptr);
          else if (d.kind == VK_BUYER) { if (v.carry) bubble(x, top, ITEMS[v.carry].sprite, nullptr); else bubble(x, top, 0xFFFF, "?"); }
          else bubble(x, top, 0xFFFF, d.kind == VK_QUEST ? "!" : "*");
          // patience
          float f = clampf(v.timer / v.patience, 0, 1);
          gfx.fill(x - 10, y + 2, 20, 2, ui::INK);
          gfx.fill(x - 10, y + 2, (int)(20 * f), 2, f > 0.35f ? ui::GOOD : ui::BAD);
        }
        if (v.state == VS_LEAVE && v.happy && v.map == MAP_SHOP) { int hy = y - SPRITES[d.sprite].h - 8; gfx.circle(x - 2, hy, 2, 0xF8B2); gfx.circle(x + 2, hy, 2, 0xF8B2); gfx.fill(x - 3, hy + 1, 7, 2, 0xF8B2); gfx.fill(x - 1, hy + 3, 3, 2, 0xF8B2); }
        break;
      }
      case D_WIZ: {
        if (it.i == 1) {
          // the fetch: the wizard's double, dark and see-through, with a little smoke coming off it
          int x = SHOP_SERVE.x - cx, y = SHOP_SERVE.y - cy + (int)(sinf(tsec * 1.5f) * 1.2f);
          gfx.sprFeet(SPR_CH_WIZARD, x, y, false, gfx.lutWorld);
          gfx.sprSilhouette(SPR_CH_WIZARD, x - SPRITES[SPR_CH_WIZARD].w / 2, y - SPRITES[SPR_CH_WIZARD].h, false, 0x3008, 150);
          for (int k = 0; k < 3; k++) {
            float t = fmodf(tsec * 0.7f + k * 0.33f, 1.0f);
            gfx.fillA(x - 6 + k * 6, y - 8 - (int)(t * 30), 2, 2, 0x8010, (int)(200 * (1 - t)));
          }
          float left = (fetchUntil - s.minute) / 180.0f;
          gfx.fill(x - 10, y + 3, 20, 2, ui::INK);
          gfx.fill(x - 10, y + 3, (int)(20 * clampf(left, 0, 1)), 2, 0x901F);
          break;
        }
        int x = (int)wiz.x - cx, y = (int)wiz.y - cy;
        int bob = wiz.moving ? (int)(fabsf(sinf(wiz.walkT * 11)) * 2) : (int)(sinf(tsec * 2) * 0.6f);
        if (downT > 0) { gfx.sprSilhouette(SPR_CH_WIZARD, x - 14, y - 35, wiz.flip, 0x8410, 160); break; }
        gfx.shadow(x, y, 9, 3, 100);
        if (actT > 0) bob = (int)(fabsf(sinf(tsec * 14)) * 2);
        gfx.sprFeet(SPR_CH_WIZARD, x, y - bob, wiz.flip, gfx.lutWorld);
        if (actT > 0) {
          float f = 1.0f - clampf(actT / 1.4f, 0, 1);
          gfx.fill(x - 12, y - 42, 24, 4, ui::INK);
          gfx.fill(x - 11, y - 41, (int)(22 * f), 2, ui::GOLD);
        }
        break;
      }
      case D_EN: {
        Enemy &e = en[it.i];
        const EnemyDef &d = ENEMIES[e.def];
        int x = (int)e.x - cx, y = (int)e.y - cy;
        bool fly = d.ability == EA_FLY;
        int hover = fly ? 8 + (int)(sinf(tsec * 6 + it.i) * 2) : (int)(fabsf(sinf(tsec * 8 + it.i)) * 1.5f);
        gfx.shadow(x, y, SPRITES[d.sprite].w / 3, 2, fly ? 50 : 90);
        int flash = e.flash > 0 ? 200 : 0;
        if (e.frozenT > 0) gfx.sprSilhouette(d.sprite, x - SPRITES[d.sprite].w / 2, y - hover - SPRITES[d.sprite].h, e.flip, 0x9F7F, 110);
        if (d.ability == EA_GHOST) {
          gfx.sprSilhouette(d.sprite, x - SPRITES[d.sprite].w / 2, y - hover - SPRITES[d.sprite].h, e.flip, 0xC63F, 90);
          gfx.sprFeet(d.sprite, x, y - hover, e.flip, gfx.lutWorld, flash);
        } else gfx.sprFeet(d.sprite, x, y - hover, e.flip, gfx.lutWorld, flash);
        if (e.small) { /* little ones are drawn the same; they're just weaker */ }
        if (e.hp < e.maxHp && !d.boss) {
          int w = 16;
          gfx.fill(x - w / 2, y - hover - SPRITES[d.sprite].h - 5, w, 3, ui::INK);
          gfx.fill(x - w / 2, y - hover - SPRITES[d.sprite].h - 5, (int)(w * clampf(e.hp / e.maxHp, 0, 1)), 3, ui::BAD);
        }
        if (it.i == targetEnemy) gfx.ring(x, y, 10, ui::GOLD);
        if (e.carryGold) coin(x + 6, y - SPRITES[d.sprite].h - 2);
        if (e.poisonT > 0) gfx.circle(x - 6, y - 10 - (int)(fmodf(tsec * 20, 10)), 2, 0xA81F, 160);
        break;
      }
      case D_DEF: {
        DefState &d = s.defs[it.i];
        const DefenceDef &dd = DEFENCES[d.type];
        int x = d.tx * TILE + 8 - cx, y = d.ty * TILE + 15 - cy;
        uint16_t spr = dd.sprite;
        bool broken = dd.kind == DK_BLOCK && d.hp <= 0;
        gfx.shadow(x, y, 7, 2, 80);
        if (broken) { gfx.fill(x - 7, y - 4, 5, 3, lit(rgb565(120, 90, 60))); gfx.fill(x + 1, y - 3, 6, 3, lit(rgb565(100, 74, 50))); break; }
        // frost shards hum with cold
        if (d.type == DF_FROST && night && defRt[it.i].frozenT <= 0) gfx.glow(x, y - 8, 22 + d.level * 3, 120, 180, 255, 50);
        int bounce = defRt[it.i].fireT > 0 ? 1 : 0;
        gfx.sprFeet(spr, x, y - bounce, false, gfx.lutWorld, defRt[it.i].flash > 0 ? 180 : 0);
        if (defRt[it.i].frozenT > 0) gfx.sprSilhouette(spr, x - SPRITES[spr].w / 2, y - SPRITES[spr].h, false, 0x9F7F, 130);
        if (dd.kind == DK_BLOCK && d.hp < dd.hp * d.level) {
          gfx.fill(x - 8, y + 1, 16, 2, ui::INK);
          gfx.fill(x - 8, y + 1, 16 * d.hp / (dd.hp * d.level), 2, ui::GOOD);
        }
        // level pips; a fused one gets a soft gold light instead
        if (d.level >= GREATER_LEVEL) {
          gfx.glow(x, y - SPRITES[spr].h / 2, SPRITES[spr].h / 2 + 10, 255, 220, 120, 45);
          for (int l = 0; l < 3; l++) gfx.fill(x - 5 + l * 4, y - SPRITES[spr].h - 5 - (l == 1 ? 2 : 0), 3, 3, ui::GOLD);
        } else for (int l = 1; l < d.level; l++) gfx.fill(x - 6 + l * 4, y - SPRITES[spr].h - 4, 3, 3, ui::GOLD);
        if (d.type == DF_WARD && defRt[it.i].fireT > 0) gfx.glow(x, y - SPRITES[spr].h + 4, 10, 140, 160, 255, 120);
        break;
      }
      case D_PICK: {
        Pickup &p = pk[it.i];
        int x = (int)p.x - cx, y = (int)p.y - cy - (int)(fabsf(sinf(tsec * 5 + it.i)) * 3);
        if (p.gold) coin(x, y - 4);
        else gfx.sprBox(ITEMS[p.item].sprite, x - 6, y - 12, 12, 12, gfx.lutWorld);
        break;
      }
      case D_FAM: {
        int x = (int)famX - cx, y = (int)famY - cy;
        gfx.shadow(x, y, 6, 2, 90);
        gfx.sprFeet(SPR_CH_BLACK_CAT, x, y - (int)(fabsf(sinf(tsec * 12)) * 2), false, gfx.lutWorld);
        break;
      }
    }
  }
  // the spire's flash at the top of the tower
  if (cur == MAP_GROUNDS && spireFlash > 0) gfx.glow(322 - cx, 50 - cy, 34, 170, 235, 255, (int)(220 * spireFlash / 0.25f));
  // ---- shots and effects ----
  for (auto &p : pr) {
    if (!p.alive) continue;
    int x = (int)p.x - cx, y = (int)p.y - cy;
    if (p.hostile) { gfx.circle(x, y, 2, 0xF9A6); }
    else if (p.kind == 2) { gfx.circle(x, y, 4, 0xFC00); gfx.circle(x, y, 2, 0xFFE0); }
    else { gfx.circle(x, y, 2, 0x9DFF); gfx.fill(x - (int)(p.vx * 0.02f), y - (int)(p.vy * 0.02f), 2, 2, 0x4D9F); }
  }
  for (auto &f : fx) {
    if (!f.alive) continue;
    float t = f.t / f.life;
    int x = (int)f.x - cx, y = (int)f.y - cy;
    switch (f.kind) {
      case FX_BURST: { int r = (int)(4 + t * 16); gfx.circle(x, y, r, f.color, (int)(200 * (1 - t))); break; }
      case FX_RING: gfx.ring(x, y, (int)(4 + t * 60), f.color); gfx.ring(x, y, (int)(3 + t * 58), f.color); break;
      case FX_TEXT: gfx.textCenter(x, y - (int)(t * 14), f.txt, f.color); break;
      case FX_SPARK:
        for (int k = 0; k < 6; k++) {
          float a = k * 1.047f + f.x;
          gfx.fill(x + (int)(cosf(a) * t * 14), y + (int)(sinf(a) * t * 14), 2, 2, f.color);
        }
        break;
      case FX_BOLT_LINE: {
        int x2 = (int)f.x2 - cx, y2 = (int)f.y2 - cy;
        int mx = (x + x2) / 2 + (int)(sinf(f.t * 60) * 5), my = (y + y2) / 2 + (int)(cosf(f.t * 50) * 5);
        gfx.line(x, y, mx, my, f.color); gfx.line(mx, my, x2, y2, f.color);
        gfx.line(x + 1, y, mx + 1, my, 0xFFFF); gfx.line(mx + 1, my, x2 + 1, y2, 0xFFFF);
        break;
      }
      case FX_CLOUD: for (int k = 0; k < 5; k++) gfx.circle(x + (k - 2) * 7, y - (int)(t * 8) + (k & 1) * 4, 7, f.color, (int)(120 * (1 - t))); break;
      default: break;
    }
  }
  // ---- light ----
  if (inTower(cur)) {
    // indoors: candles, the hearth, the athanor when it's lit
    for (int k = 0; k < m.nObj; k++) {
      Obj &o = m.objs[k];
      if (o.hidden || o.sprite == NO_SPRITE) continue;
      int x = o.x - cx, y = o.y - SPRITES[o.sprite].h / 2 - cy;
      uint16_t sp = o.sprite;
      if (sp == SPR_W_HEARTH) gfx.glow(x, y + 10, 46, 255, 150, 60, 70 + (int)(sinf(tsec * 7) * 8));
      else if (sp == SPR_W_ATHANOR && stationOpen(ST_ATHANOR)) gfx.glow(x, y + 12, 26, 255, 120, 40, 70 + (int)(sinf(tsec * 5) * 10));
      else if (sp == SPR_W_SCRYING) gfx.glow(x, y - 4, 20, 190, 90, 255, 55);
    }
  }
  if (darkOutside && !m.indoor) {
    bool full = night;
    int inten = full ? 150 : 80;
    for (int k = 0; k < m.nObj; k++) {
      Obj &o = m.objs[k];
      if (o.hidden || o.sprite == NO_SPRITE || !glows(o.sprite)) continue;
      int x = o.x - cx, y = o.y - SPRITES[o.sprite].h + 6 - cy;
      if (x < -60 || x > SCR_W + 60 || y < -60 || y > SCR_H + 60) continue;
      gfx.glow(x, y, 34, 255, 190, 90, inten);
    }
    if (cur == MAP_GROUNDS) {
      gfx.glow(KEEP_DOOR.x - cx, KEEP_DOOR.y - 14 - cy, 30, 255, 170, 80, inten);           // the door lamp
      gfx.glow(320 - cx, 120 - cy, 16, 255, 200, 120, inten);                              // a window
      int pul = (int)(sinf(tsec * 2) * 20);
      gfx.glow(64 - cx, 80 - cy, 36 + pul / 4, 170, 80, 255, full ? 130 + pul : 60);       // the portal
    }
    if (cur == MAP_AWAY && awayKind == AW_REALM) {
      int pul = (int)(sinf(tsec * 2.5f) * 20);
      bool sealed = realmBoss >= 0 && en[realmBoss].alive;
      for (int k = 0; k < m.nObj; k++) {
        Obj &o = m.objs[k];
        if (o.kind == OK_RIFT) gfx.glow(o.x - cx, o.y - 24 - cy, 34 + pul / 4, sealed ? 255 : 170, 80, sealed ? 90 : 255, 140 + pul);
        else if (o.kind == OK_CACHE && !o.a) gfx.glow(o.x - cx, o.y - 8 - cy, 14, 255, 210, 120, 90);
        // a carbuncle lamp (or the Last Lamp in the tower) shows where the way and the caches are, off screen too
        if ((wayLit || (s.away.flags & 1)) && (o.kind == OK_RIFT || (o.kind == OK_CACHE && !o.a))) {
          int sx = o.x - cx, sy = o.y - 12 - cy;
          if (sx < 0 || sx >= SCR_W || sy < 0 || sy >= SCR_H) {
            sx = clampi(sx, 8, SCR_W - 9); sy = clampi(sy, 24, SCR_H - 48);
            bool rift = o.kind == OK_RIFT;
            gfx.glow(sx, sy, rift ? 14 : 9, rift ? 200 : 255, rift ? 110 : 200, rift ? 255 : 110, 160 + pul);
          }
        }
      }
    }
    if (downT <= 0) gfx.glow((int)wiz.x - cx + (wiz.flip ? -10 : 10), (int)wiz.y - 30 - cy, 26, 120, 160, 255, inten);
    for (auto &f : fx) if (f.alive && f.kind == FX_BURST) gfx.glow((int)f.x - cx, (int)f.y - cy, 24, 255, 140, 40, 120);
    for (auto &p : pr) if (p.alive && !p.hostile) gfx.glow((int)p.x - cx, (int)p.y - cy, 10, p.kind == 2 ? 255 : 90, p.kind == 2 ? 120 : 140, p.kind == 2 ? 30 : 255, 120);
  }
  // rain
  if (raining && !m.indoor && !night) {
    for (int k = 0; k < 70; k++) {
      int x = (int)((k * 97 + (int)(tsec * 60) * (k % 3 + 1)) % (SCR_W + 40)) - 20;
      int y = (int)((k * 53 + (int)(tsec * 220)) % (SCR_H + 20)) - 10;
      gfx.line(x, y, x - 2, y + 6, 0x9D3B);
    }
  }
}

void Game::draw() {
  setLighting();
  if (skipWorldDraw) return;
  gfx.noClip();
  if (panel == P_TITLE) {
    // the title: the keep at dusk
    uint8_t c0 = cur; float wx = wiz.x, wy = wiz.y, cx = camX, cy = camY; bool n0 = night;
    cur = MAP_GROUNDS; wiz.x = 336; wiz.y = 244; wiz.flip = true; camX = 170; camY = 30; night = false;
    light(1.0f, 0.78f, 0.62f, 0.8f, 1.1f); darkOutside = true; lastKey = -1;
    float m0 = s.minute; s.minute = 18 * 60 + 30;
    drawWorld();
    s.minute = m0; cur = c0; wiz.x = wx; wiz.y = wy; camX = cx; camY = cy; night = n0;
    return;
  }
  drawWorld();
}
