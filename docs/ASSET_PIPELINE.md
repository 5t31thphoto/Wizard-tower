# Asset pipeline

Everything the game draws comes from `src/gen/assets.cpp`, which is generated. To change art,
change the sources or the catalogue and regenerate. Do not edit the generated files.

```
python tools/assets/extract_raw.py    # raw sheets -> art/extracted/chars/cNNN.png, world/wNNN.png
python tools/assets/build_assets.py   # catalogue -> src/gen/assets.h/.cpp + art/game_sprites_preview.png
```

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
- items: pack icons at 16x16
- tiles: 16x16 ground textures cut from swatches at the game's own scale, with the edges
  cross-faded so they repeat without a seam

## 3. Building (`build_assets.py`)

1. Downscale with alpha-premultiplied box filtering.
2. Quantise everything to one shared 255-colour palette (index 0 is clear).
3. Pack the pixels as bytes, and write a sprite table, enum names (`SPR_CH_WIZARD`,
   `SPR_PT_WIZARD`, `SPR_W_WELL`, `SPR_I_SAGE`, `SPR_T_GRASS`, ...) and the bitmap font.

Because every sprite shares one palette, the game re-lights the whole world (dawn, dusk, night,
indoors) by swapping a 256-entry colour table. No pixels are touched.

The total is about 557 KB of sprite pixels, in flash.

## Adding a visitor or creature

1. Find its cut-out in `art/extracted/chars/` and add it to `CHARS` in `catalog.py`.
2. Run `build_assets.py`.
3. Add a `V(...)` line (visitor) or an `E(...)` line (creature) in `src/game/data.cpp`.
