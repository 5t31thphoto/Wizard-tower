#!/usr/bin/env python3
"""Cut the sprites out of the two raw concept sheets (art/reference/).

The characters sit on a soft, glowing gradient: the backdrop is estimated as a smooth field from
the low-detail pixels, and a sprite is whatever differs from it. The world sheet sits on a flat
dark navy. Output: art/extracted/chars/cNNN.png and art/extracted/world/wNNN.png (+ meta.json with
each sprite's place on its sheet). Run: python3 tools/assets/extract_raw.py
"""
import json, os, shutil
import numpy as np
from PIL import Image
from scipy import ndimage as ndi

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
REF = os.path.join(ROOT, 'art', 'reference')
OUT = os.path.join(ROOT, 'art', 'extracted')


def crop_rgba(img, x, y):
    a = img[..., 3] > 0
    ys = np.where(a.any(1))[0]; xs = np.where(a.any(0))[0]
    return img[ys[0]:ys[-1] + 1, xs[0]:xs[-1] + 1], x + int(xs[0]), y + int(ys[0])


def characters():
    src = np.array(Image.open(os.path.join(REF, 'character_roster_concept.png')).convert('RGB')).astype(np.float32)
    H, W, _ = src.shape
    g = np.zeros((H, W), np.float32)
    for c in range(3):
        g += np.hypot(ndi.sobel(src[..., c], 1), ndi.sobel(src[..., c], 0))
    rough = ndi.binary_dilation(g > 90, iterations=6)
    wgt = (~rough).astype(np.float32)
    den = ndi.gaussian_filter(wgt, 18) + 1e-4
    bg = np.stack([ndi.gaussian_filter(src[..., c] * wgt, 18) / den for c in range(3)], -1)
    fg = np.sqrt(((src - bg) ** 2).sum(-1)) > 26
    fg = ndi.binary_fill_holes(ndi.binary_closing(ndi.binary_opening(fg, iterations=1), iterations=2))
    lab0, n0 = ndi.label(fg)
    sz0 = ndi.sum(fg, lab0, range(1, n0 + 1))
    fg = np.isin(lab0, np.where(sz0 >= 60)[0] + 1)
    rows = [(18, 189), (198, 334), (340, 477), (481, 609), (612, 754), (755, 882), (882, 1012)]
    srcu = src.astype(np.uint8)
    sprites = []
    for (y0, y1) in rows:
        lab, n = ndi.label(fg[y0:y1])
        boxes = sorted([[o[1].start, o[1].stop, o[0].start, o[0].stop, i + 1] for i, o in enumerate(ndi.find_objects(lab)) if o is not None])
        merged = []
        for b in boxes:
            if merged and b[0] <= merged[-1][1] + 3:
                m = merged[-1]; m[1] = max(m[1], b[1]); m[2] = min(m[2], b[2]); m[3] = max(m[3], b[3]); m[4].append(b[4])
            else:
                merged.append([b[0], b[1], b[2], b[3], [b[4]]])

        def split(x0, x1, yy0, yy1, ids, depth=0):
            m = np.isin(lab[yy0:yy1, x0:x1], ids)
            w = x1 - x0
            if w > 95 and depth < 4:
                prof = m.sum(0).astype(float)
                med = np.median(prof[prof > 0])
                best = None
                for c in range(28, w - 28):
                    v = prof[max(0, c - 1):c + 2].mean()
                    if v < 0.22 * med and (best is None or v < best[1]): best = (c, v)
                if best is not None:
                    out = []
                    for a0, a1 in ((x0, x0 + best[0]), (x0 + best[0], x1)):
                        sub = np.isin(lab[yy0:yy1, a0:a1], ids)
                        ys = np.where(sub.any(1))[0]; xs = np.where(sub.any(0))[0]
                        if len(ys): out += split(a0 + xs[0], a0 + xs[-1] + 1, yy0 + ys[0], yy0 + ys[-1] + 1, ids, depth + 1)
                    return out
            return [(x0, x1, yy0, yy1, ids)]

        for mb in merged:
            for x0, x1, yy0, yy1, ids in split(*mb):
                if (x1 - x0) * (yy1 - yy0) < 900: continue
                m = np.isin(lab[yy0:yy1, x0:x1], ids)
                l2, n2 = ndi.label(m)
                if n2 > 1:
                    sz = ndi.sum(m, l2, range(1, n2 + 1))
                    for k in range(n2):
                        if sz[k] < 0.02 * sz.max(): m[l2 == k + 1] = False
                rgba = np.zeros((yy1 - yy0, x1 - x0, 4), np.uint8)
                rgba[..., :3] = srcu[y0 + yy0:y0 + yy1, x0:x1]; rgba[..., 3] = m * 255
                sprites.append(crop_rgba(rgba, x0, y0 + yy0))
    # hand fixes, by the order found above: a staff that came apart, three groups that touch, a speck
    fixed = []
    for i, (im, x, y) in enumerate(sprites):
        if i == 8: continue
        if i == 7:
            im2, x2, y2 = sprites[8]
            X0, Y0 = min(x, x2), min(y, y2); X1 = max(x + im.shape[1], x2 + im2.shape[1]); Y1 = max(y + im.shape[0], y2 + im2.shape[0])
            c = np.zeros((Y1 - Y0, X1 - X0, 4), np.uint8)
            for a, ax, ay in ((im, x, y), (im2, x2, y2)):
                msk = a[..., 3] > 0
                c[ay - Y0:ay - Y0 + a.shape[0], ax - X0:ax - X0 + a.shape[1]][msk] = a[msk]
            fixed.append(crop_rgba(c, X0, Y0)); continue
        if i in (13, 73, 111):
            a = ndi.binary_dilation(im[..., 3] > 0, iterations=1)
            l3, n3 = ndi.label(a)
            sz = ndi.sum(a, l3, range(1, n3 + 1))
            bigs = [k + 1 for k in range(n3) if sz[k] > 150]
            parts = []
            for k in sorted(bigs, key=lambda k: np.where(l3 == k)[1].mean()):
                c = im.copy(); c[l3 != k] = 0; parts.append(crop_rgba(c, x, y))
            if i == 73 and len(parts) == 2:   # dragon and gargoyle still touch: cut between them
                big, bx, by = parts[0] if parts[0][0].shape[1] > parts[1][0].shape[1] else parts[1]
                a1 = big.copy(); a1[:, 112:] = 0
                a2 = big.copy(); a2[:, :112] = 0
                other = parts[1] if parts[0][0] is big else parts[0]
                parts = [crop_rgba(a1, bx, by), crop_rgba(a2, bx, by), other]
                parts.sort(key=lambda p: p[1])
            fixed += parts; continue
        fixed.append((im, x, y))
    return [f for f in fixed if f[0].shape[0] >= 40]   # drop stray specks


def world():
    src = np.array(Image.open(os.path.join(REF, 'cozy_world_tileset_concept.png')).convert('RGB')).astype(np.float32)
    flat = src.reshape(-1, 3)
    bgc = np.median(flat[flat.sum(1) < 150], 0)
    fg = np.sqrt(((src - bgc) ** 2).sum(-1)) > 22
    fg = ndi.binary_opening(ndi.binary_fill_holes(ndi.binary_closing(fg, iterations=1)), iterations=1)
    lab, n = ndi.label(fg)
    items = []
    for i, o in enumerate(ndi.find_objects(lab)):
        if o is None: continue
        m = lab[o] == i + 1
        if m.sum() < 120: continue
        rgba = np.zeros(m.shape + (4,), np.uint8)
        rgba[..., :3] = src[o].astype(np.uint8); rgba[..., 3] = m * 255
        items.append((rgba, o[1].start, o[0].start))
    items.sort(key=lambda t: (t[2] // 40, t[1]))
    return items, src.astype(np.uint8), fg


def save(name, sprites):
    d = os.path.join(OUT, name)
    shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    meta = []
    for k, (im, x, y) in enumerate(sprites):
        Image.fromarray(im).save(os.path.join(d, f'{name[0]}{k:03d}.png'))
        meta.append(dict(x=int(x), y=int(y), w=int(im.shape[1]), h=int(im.shape[0])))
    json.dump(meta, open(os.path.join(d, 'meta.json'), 'w'), indent=0)
    print(name, len(sprites))


if __name__ == '__main__':
    save('chars', characters())
    items, src, fg = world()
    save('world', items)
    np.save(os.path.join(OUT, 'world_fg.npy'), fg)
