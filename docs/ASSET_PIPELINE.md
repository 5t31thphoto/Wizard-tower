# Asset pipeline

Everything the game draws comes from `src/gen/*.cpp`, which is generated. To change art,
change the sources or the catalogue and regenerate. Do not edit the generated files.

```
python tools/assets/build_assets.py   # catalogue -> src/gen/assets.h/.cpp, sd/wizkeep/sprites.z
tools/host/build.sh
python tools/assets/build_splash.py   # the boot splash (title scene) -> src/gen/splash.h/.cpp
python tools/website/build_site.py    # screenshots and the SD card download -> website/index.html
```

`build_assets.py` runs `extract_raw.py` first if `art/extracted` is missing (it is generated, not
kept in the repo). Its only other input is `art/items` (the 69 item icons used, copied from the
original asset pack). The output is byte-for-byte the same either way.

## 1. Cutting the raw sheets (`extract_raw.py`)

- **Characters** (`art/reference/character_roster_concept.png`). The backdrop is a soft painted
  gradient. It is estimated with a detail mask and a normalised blur, and pixels far from it are
  kept. The sheet is cut in its seven fixed row bands. Touching figures are split at valleys in
  the column profile. A few hand fixes are applied: the wizard's staff is merged back, three
  groups are split by component, and the dragon and gargoyle are cut apart. Specks under 40 px
  tall are dropped. Result: 118 characters.
- **World** (`art/reference/cozy_world_tileset_concept.png`). Objects stand on flat navy, so they
  are keyed against it. Result: 180 objects.

## 2. The catalogue (`catalog.py`)

This names which cut-out is what (for example `CHARS[3] = 'wizard'`) and gives each a scale:

- characters 0.21, with portraits fitted to 52x64
- trees 0.46, flora 0.40, furniture 0.40, buildings 0.42
- items: pack icons at 16x16 (from `art/items`)
- tiles: 16x16 ground textures cut from swatches at the game's own scale, with the edges
  cross-faded so they repeat without a seam

## 3. Building (`build_assets.py`)

1. Downscale with alpha-premultiplied box filtering.
2. Quantise everything to one shared 255-colour palette (index 0 is clear).
3. Pack the pixels as bytes and compress them (raw DEFLATE, level 9: 572 KB becomes 367 KB). The
   same compressed blob is also written to `sd/wizkeep/sprites.z` for SD builds. Then write a sprite table, enum names (`SPR_CH_WIZARD`,
   `SPR_PT_WIZARD`, `SPR_W_WELL`, `SPR_I_SAGE`, `SPR_T_GRASS`, ...) and the bitmap font.

Because every sprite shares one palette, the game re-lights the whole world (dawn, dusk, night,
indoors) by swapping a 256-entry colour table. No pixels are touched.

The total is about 572 KB of sprite pixels. They are 367 KB in flash (or 0, loaded from SD) and
are unpacked into PSRAM at boot by `src/game/inflate.cpp` and `src/game/assets_rt.cpp`.

## Adding a visitor or creature

1. Find its cut-out in `art/extracted/chars/` and add it to `CHARS` in `catalog.py`.
2. Run `build_assets.py`.
3. Add a `V(...)` line (visitor) or an `E(...)` line (creature) in `src/game/data.cpp`.

## The boot splash

The title scene, rendered by the PC harness and quantised to its own 255-colour palette, then
deflated into flash (about 36 KB). It shows the moment the device starts, while the sprites load
from the SD card, and it carries any startup error (no card, wrong file). Rebuild it with
`build_splash.py` after the title scene's art changes.
