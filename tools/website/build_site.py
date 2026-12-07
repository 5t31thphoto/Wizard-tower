#!/usr/bin/env python3
"""Puts the game screenshots (docs/screens) and the SD card files (sd/) into website/index.html,
embedded, so the page works as the single file the CI publishes. Run after the assets or the
screenshots change (tools/assets/build_assets.py, tools/devpack/make_devpack.py)."""
import base64, io, os, re
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
PAGE = os.path.join(ROOT, 'website', 'index.html')
SHOTS = [
    ('shop', 'Morning in the shop'),
    ('customer', 'A customer at the counter'),
    ('grounds', 'The keep at the forest\'s edge'),
    ('forest', 'Gathering in the woods'),
    ('night_build', 'Dusk: build on the red path'),
    ('night_wave', 'Night: hold the door'),
]

figs = []
for name, caption in SHOTS:
    im = Image.open(os.path.join(ROOT, 'docs', 'screens', name + '.png')).convert('RGB')
    im = im.resize((320, 240), Image.NEAREST)   # the device's own pixels; the page scales them up crisply
    buf = io.BytesIO()
    im.quantize(256, method=Image.MEDIANCUT, dither=Image.NONE).save(buf, 'PNG', optimize=True)
    data = base64.b64encode(buf.getvalue()).decode()
    figs.append(f'    <figure><img src="data:image/png;base64,{data}" width="320" height="240" alt="{caption}"><figcaption>{caption}</figcaption></figure>')

html = open(PAGE).read()
block = '<!-- screens:start -->\n  <section class="shots">\n' + '\n'.join(figs) + '\n  </section>\n  <!-- screens:end -->'
html = re.sub(r'<!-- screens:start -->.*?<!-- screens:end -->', lambda m: block, html, flags=re.S)
# the SD card files: the CI zips sd/wizkeep into site/sd/wizards-keep-sd-card.zip next to the page
sd = ('<!-- sd:start -->\n    <a class="btn btn-secondary" href="sd/wizards-keep-sd-card.zip" '
      'download="wizards-keep-sd-card.zip">Download SD Card Files</a>\n    <!-- sd:end -->')
html = re.sub(r'<!-- sd:start -->.*?<!-- sd:end -->', lambda m: sd, html, flags=re.S)
open(PAGE, 'w').write(html)
print('website/index.html:', len(html) // 1024, 'KB')
