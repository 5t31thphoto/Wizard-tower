#!/usr/bin/env python3
"""Build the game's art: every sprite shrunk to its game size, all of them mapped onto one
256-colour palette (index 0 = clear), written to src/gen/assets.h / assets.cpp.
The palette is what the game re-lights for dawn, dusk and night.
Run: python3 tools/assets/build_assets.py   (after tools/assets/extract_raw.py)
"""
import json, os, sys
import numpy as np
from PIL import Image, ImageFont, ImageDraw
sys.path.insert(0, os.path.dirname(__file__))
import catalog as C

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
EX = os.path.join(ROOT, 'art', 'extracted')
ITEMS_DIR = os.path.join(ROOT, 'art', 'items')   # the item icons used (copied from the original asset pack)
GEN = os.path.join(ROOT, 'src', 'gen')


def stairs_up():
    """A wooden stair climbing the back wall to a dark landing (drawn here: the pack has none)."""
    from PIL import ImageDraw
    im = Image.new('RGBA', (52, 76), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rectangle([24, 0, 51, 22], fill=(28, 20, 30, 255))                 # the opening above
    d.rectangle([24, 0, 51, 2], fill=(70, 52, 44, 255))
    for k in range(7):                                                    # treads, from the bottom up
        x0 = 2 + k * 7; y0 = 70 - k * 9
        d.rectangle([x0, y0 - 9, x0 + 22, y0], fill=(96, 62, 38, 255))
        d.rectangle([x0, y0 - 9, x0 + 22, y0 - 7], fill=(150, 104, 62, 255))
        d.rectangle([x0, y0 - 1, x0 + 22, y0], fill=(58, 38, 26, 255))
    d.line([(1, 75), (47, 12)], fill=(60, 40, 28, 255), width=3)          # the stringer and a rail
    d.line([(10, 52), (50, 0)], fill=(120, 80, 48, 255), width=2)
    for k in range(4): d.line([(12 + k * 11, 50 - k * 14), (12 + k * 11, 60 - k * 14)], fill=(120, 80, 48, 255), width=1)
    return im

def stairs_down():
    """A stairwell in the floor, steps going down into the warm dark, a low rail round it."""
    from PIL import ImageDraw
    im = Image.new('RGBA', (48, 36), (0, 0, 0, 0)); d = ImageDraw.Draw(im)
    d.rectangle([2, 6, 45, 35], fill=(70, 46, 30, 255))
    d.rectangle([5, 9, 42, 35], fill=(24, 16, 18, 255))
    for k in range(4):
        y = 12 + k * 6; c = 110 - k * 22
        d.rectangle([7, y, 40, y + 3], fill=(c, int(c * 0.66), int(c * 0.42), 255))
    d.rectangle([0, 0, 2, 34], fill=(110, 74, 44, 255)); d.rectangle([45, 0, 47, 34], fill=(110, 74, 44, 255))
    d.rectangle([0, 0, 47, 2], fill=(140, 96, 58, 255))
    return im

def shrink(img, scale=None, box=None):
    """RGBA downscale with clean edges: colour averaged over opaque pixels only, alpha thresholded."""
    w, h = img.size
    if box:
        k = min(box[0] / w, box[1] / h)
    else:
        k = scale
    nw, nh = max(1, round(w * k)), max(1, round(h * k))
    a = np.array(img).astype(np.float32)
    al = a[..., 3:4] / 255.0
    pre = np.concatenate([a[..., :3] * al, al * 255], -1).astype(np.float32)
    pim = Image.fromarray(np.clip(pre, 0, 255).astype(np.uint8), 'RGBA').resize((nw, nh), Image.BOX)
    p = np.array(pim).astype(np.float32)
    alpha = p[..., 3:4] / 255.0
    rgb = np.where(alpha > 0.01, p[..., :3] / np.maximum(alpha, 1e-3), 0)
    out = np.zeros((nh, nw, 4), np.uint8)
    out[..., :3] = np.clip(rgb, 0, 255)
    out[..., 3] = (p[..., 3] > 118) * 255
    # a little crispness: shrinking blurs pixel art; sharpen colour lightly
    return Image.fromarray(out, 'RGBA')


def tileable(img, n=16):
    """A square swatch -> an n x n texture that repeats without a seam (edges cross-faded)."""
    w, h = img.size
    # take the middle at roughly the game's own scale (about 2.4 sheet pixels per game pixel),
    # so grass stays grass instead of a muddy average of the whole swatch
    side = min(w, h, int(n * 2.4))
    x0, y0 = (w - side) // 2, (h - side) // 2
    img = img.crop((x0, y0, x0 + side, y0 + side)).convert('RGB').resize((n * 2, n * 2), Image.LANCZOS).resize((n, n), Image.BOX)
    a = np.array(img).astype(np.float32)
    r = np.roll(np.roll(a, n // 2, 0), n // 2, 1)
    yy, xx = np.mgrid[0:n, 0:n]
    d = np.minimum(np.minimum(xx, n - 1 - xx), np.minimum(yy, n - 1 - yy)) / (n / 4)
    wgt = np.clip(d, 0, 1)[..., None]
    out = a * wgt + r * (1 - wgt)
    o = np.zeros((n, n, 4), np.uint8); o[..., :3] = out.clip(0, 255); o[..., 3] = 255
    return Image.fromarray(o, 'RGBA')


def clean_pack_item(img):
    """Pack icons sometimes keep a rim of their old backdrop: drop edge-connected pixels that are
    near the darkest border colour."""
    a = np.array(img.convert('RGBA'))
    op = a[..., 3] > 0
    if not op.any():
        return img
    border = np.concatenate([a[0], a[-1], a[:, 0], a[:, -1]])
    border = border[border[..., 3] > 0][..., :3].astype(int)
    if len(border) > 8:
        from scipy import ndimage as ndi
        ref = np.median(border, 0)
        near = (np.abs(a[..., :3].astype(int) - ref).sum(-1) < 60) & op
        lab, n = ndi.label(near)
        edge = set(np.unique(np.concatenate([lab[0], lab[-1], lab[:, 0], lab[:, -1]]))) - {0}
        kill = np.isin(lab, list(edge))
        if kill.sum() < 0.5 * op.sum():
            a[kill, 3] = 0
    return Image.fromarray(a, 'RGBA')


def main():
    # the cut-outs are made from the raw sheets on demand (art/extracted is not kept in the repo)
    if not os.path.isdir(os.path.join(EX, 'chars')) or not os.path.isdir(os.path.join(EX, 'world')):
        import subprocess, sys
        subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'extract_raw.py')], check=True)
    sprites = []   # (name, RGBA image)
    chars = json.load(open(os.path.join(EX, 'chars', 'meta.json')))
    for i, name in C.CHARS.items():
        im = Image.open(os.path.join(EX, 'chars', f'c{i:03d}.png')).convert('RGBA')
        sprites.append(('ch_' + name, shrink(im, C.BIG.get(name, C.CHAR_SCALE))))
        sprites.append(('pt_' + name, shrink(im, box=(52, 64))))
    PACK = os.path.join(ROOT, 'art', 'pack', 'sprites')
    PCH = os.path.join(ROOT, 'art', 'chars')   # the pack characters used (copied, like art/items)
    for (folder, i), (name, sc) in C.PACK_CHARS.items():
        fn = f'{folder}_{i:03d}.png'
        if os.path.isdir(os.path.join(PACK, folder)):
            os.makedirs(PCH, exist_ok=True)
            Image.open(os.path.join(PACK, folder, fn)).save(os.path.join(PCH, fn))
        im = Image.open(os.path.join(PCH, fn)).convert('RGBA')
        sprites.append(('ch_' + name, shrink(im, sc)))
        sprites.append(('pt_' + name, shrink(im, box=(52, 64))))
    for (folder, i), (name, wpx) in C.PACK_PROPS.items():
        fn = f'{folder}_{i:03d}.png'
        PDIR = os.path.join(ROOT, 'art', 'props')
        if os.path.isdir(os.path.join(PACK, folder)):
            os.makedirs(PDIR, exist_ok=True)
            Image.open(os.path.join(PACK, folder, fn)).save(os.path.join(PDIR, fn))
        im = Image.open(os.path.join(PDIR, fn)).convert('RGBA')
        sprites.append(('w_' + name, shrink(im, box=(wpx, 999))))
    sprites.append(('w_stairs_up', stairs_up()))
    sprites.append(('w_stairs_down', stairs_down()))
    world_src = {}
    for i, (name, sc) in C.WORLD.items():
        im = Image.open(os.path.join(EX, 'world', f'w{i:03d}.png')).convert('RGBA')
        world_src[name] = (im, sc)
        sprites.append(('w_' + name, shrink(im, sc)))
    for name, (src, hue, bright) in C.DERIVED.items():
        im, sc = world_src[src]
        a = np.array(im).astype(np.float32)
        hsv = np.array(Image.fromarray(a[..., :3].astype(np.uint8)).convert('HSV')).astype(np.float32)
        if hue: hsv[..., 0] = (hsv[..., 0] + hue * 255 / 360) % 255; hsv[..., 1] = np.maximum(hsv[..., 1], 90)
        rgb = np.array(Image.fromarray(hsv.astype(np.uint8), 'HSV').convert('RGB')).astype(np.float32) * bright
        out = np.dstack([np.clip(rgb, 0, 255), a[..., 3]]).astype(np.uint8)
        sprites.append(('w_' + name, shrink(Image.fromarray(out, 'RGBA'), sc)))
    sheet = np.array(Image.open(os.path.join(ROOT, 'art', 'reference', 'cozy_world_tileset_concept.png')).convert('RGB'))
    fg = np.load(os.path.join(EX, 'world_fg.npy'))
    for name, ((x0, y0, x1, y1), sc) in C.RECTS.items():
        rgba = np.zeros((y1 - y0, x1 - x0, 4), np.uint8)
        rgba[..., :3] = sheet[y0:y1, x0:x1]; rgba[..., 3] = fg[y0:y1, x0:x1] * 255
        sprites.append(('b_' + name, shrink(Image.fromarray(rgba, 'RGBA'), sc)))
    for i, name in C.ITEMS.items():
        im = clean_pack_item(Image.open(os.path.join(ITEMS_DIR, f'items_{i:03d}.png')))
        sprites.append(('i_' + name, shrink(im, box=(24, 24))))
    for name, (kind, ref) in C.TILES.items():
        im = Image.open(os.path.join(EX, 'world', f'w{ref:03d}.png')).convert('RGBA')
        sprites.append(('t_' + name, tileable(im)))
    # ---- one palette for everything ----
    pix = np.concatenate([np.array(s)[..., :3][np.array(s)[..., 3] > 0] for _, s in sprites])
    rng = np.random.default_rng(1)
    sample = pix[rng.choice(len(pix), min(len(pix), 120000), replace=False)]
    side = int(np.ceil(np.sqrt(len(sample))))
    canvas = np.zeros((side * side, 3), np.uint8); canvas[:len(sample)] = sample; canvas[len(sample):] = sample[0]
    q = Image.fromarray(canvas.reshape(side, side, 3)).quantize(colors=255, method=Image.Quantize.MEDIANCUT, kmeans=2)
    pal = np.array(q.getpalette()[:255 * 3]).reshape(-1, 3)
    # nearest palette entry per pixel
    def to_idx(img):
        a = np.array(img)
        rgb = a[..., :3].reshape(-1, 3).astype(np.int32)
        d = ((rgb[:, None, :] - pal[None, :, :]) ** 2).sum(-1)
        idx = d.argmin(1).reshape(a.shape[:2]) + 1
        idx[a[..., 3] == 0] = 0
        return idx.astype(np.uint8)
    blob = bytearray(); table = []
    for name, im in sprites:
        idx = to_idx(im)
        h, w = idx.shape
        table.append((name, w, h, len(blob)))
        blob += idx.tobytes()
    # ---- font: the classic PIL bitmap font (variable width, 11 px) ----
    font = ImageFont.load_default_imagefont()
    glyphs = []
    for c in range(32, 127):
        ch = chr(c)
        l, t, r, b = font.getbbox(ch)
        adv = max(3, int(font.getlength(ch))) if hasattr(font, 'getlength') else r
        img = Image.new('1', (8, 11), 0)
        ImageDraw.Draw(img).text((0, 0), ch, font=font, fill=1)
        bits = np.array(img)
        rows = [int(sum((1 << (7 - x)) for x in range(8) if bits[y, x])) for y in range(11)]
        glyphs.append((adv, rows))
    # ---- write ----
    os.makedirs(GEN, exist_ok=True)
    # the pixels go in deflated (raw DEFLATE, best compression): about a third smaller in flash
    import zlib
    co = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
    packed = co.compress(bytes(blob)) + co.flush()
    # the same data as a file for the SD card (for builds with WK_SPRITES_ON_SD)
    sd = os.path.join(ROOT, 'sd', 'wizkeep')
    os.makedirs(sd, exist_ok=True)
    with open(os.path.join(sd, 'sprites.z'), 'wb') as f:
        f.write(packed)
    with open(os.path.join(GEN, 'assets.h'), 'w') as f:
        f.write('// generated by tools/assets/build_assets.py - do not edit\n#pragma once\n#include <stdint.h>\n\n')
        f.write('struct SpriteDef { uint16_t w, h; uint32_t off; };\n')
        f.write(f'#define SPRITE_COUNT {len(table)}\n')
        f.write('enum SpriteId : uint16_t {\n')
        for k, (name, w, h, off) in enumerate(table):
            f.write(f'  SPR_{name.upper()} = {k},\n')
        f.write('};\n')
        f.write('extern const SpriteDef SPRITES[SPRITE_COUNT];\n')
        f.write('// Sprite pixels (palette indices) ship deflated and are unpacked once at boot (src/game/assets_rt.cpp).\n')
        f.write('// SPRITE_PX points at the unpacked pixels after assetsInit().\n')
        f.write(f'#define SPRITE_PX_SIZE {len(blob)}\n#define SPRITE_PX_Z_SIZE {len(packed)}\n')
        f.write('extern const uint8_t *SPRITE_PX;\n')
        f.write('#ifndef WK_SPRITES_ON_SD\nextern const uint8_t SPRITE_PX_Z[SPRITE_PX_Z_SIZE];\n#endif\n')
        f.write('extern const uint8_t PALETTE_RGB[256 * 3];\n')
        f.write('extern const uint8_t FONT_ADV[95];\nextern const uint8_t FONT_ROWS[95 * 11];\n#define FONT_H 11\n')
        f.write('const char *spriteName(int id);\n')
    with open(os.path.join(GEN, 'assets.cpp'), 'w') as f:
        f.write('// generated by tools/assets/build_assets.py - do not edit\n#include "assets.h"\n\n')
        f.write('const SpriteDef SPRITES[SPRITE_COUNT] = {\n')
        for name, w, h, off in table:
            f.write(f'  {{{w}, {h}, {off}}},  // {name}\n')
        f.write('};\n')
        f.write('#ifdef WK_HOST   // sprite names are only for the PC tools; the device doesn\'t carry them\n')
        f.write('static const char *const NAMES[SPRITE_COUNT] = {' + ','.join(f'"{n}"' for n, *_ in table) + '};\n')
        f.write('const char *spriteName(int id) { return id >= 0 && id < SPRITE_COUNT ? NAMES[id] : ""; }\n')
        f.write('#else\nconst char *spriteName(int) { return ""; }\n#endif\n')
        f.write('const uint8_t PALETTE_RGB[256 * 3] = {0,0,0,' + ','.join(str(int(v)) for v in pal.reshape(-1)) + '};\n')
        f.write('#ifndef WK_SPRITES_ON_SD   // built with that flag, the pixels come from the SD card instead\n')
        f.write('const uint8_t SPRITE_PX_Z[SPRITE_PX_Z_SIZE] = {\n')
        for k in range(0, len(packed), 64):
            f.write(','.join(str(b) for b in packed[k:k + 64]) + ',\n')
        f.write('};\n#endif\n')
        f.write('const uint8_t FONT_ADV[95] = {' + ','.join(str(a) for a, _ in glyphs) + '};\n')
        f.write('const uint8_t FONT_ROWS[95 * 11] = {' + ','.join(str(r) for _, rows in glyphs for r in rows) + '};\n')
    print(len(table), 'sprites,', len(blob), 'bytes of pixels,', len(packed), 'deflated')
    # preview of everything at game size, through the palette
    cols = 16; cell = 72
    S = Image.new('RGB', (cols * cell, ((len(table) + cols - 1) // cols) * (cell + 10)), (60, 60, 70)); d = ImageDraw.Draw(S)
    palf = np.vstack([[255, 0, 255], pal]).astype(np.uint8)
    for k, (name, w, h, off) in enumerate(table):
        idx = np.frombuffer(bytes(blob[off:off + w * h]), np.uint8).reshape(h, w)
        rgba = np.zeros((h, w, 4), np.uint8); rgba[..., :3] = palf[idx]; rgba[..., 3] = (idx > 0) * 255
        im = Image.fromarray(rgba, 'RGBA')
        if w > cell - 4 or h > cell - 4: im.thumbnail((cell - 4, cell - 4), Image.NEAREST)
        x, y = (k % cols) * cell, (k // cols) * (cell + 10)
        S.paste(im, (x + 2, y + 2), im); d.text((x + 2, y + cell - 2), name[:12], fill=(255, 220, 120))
    S.save(os.path.join(ROOT, 'art', 'game_sprites_preview.png'))


if __name__ == '__main__':
    main()
