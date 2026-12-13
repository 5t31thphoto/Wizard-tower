#!/usr/bin/env python3
"""Puts the game screenshots (docs/screens) and the SD card files (sd/) into website/index.html,
embedded, so the page works as the single file the CI publishes. Run after the assets or the
screenshots change (tools/assets/build_assets.py, tools/devpack/make_devpack.py)."""
import base64, io, os, re
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
PAGE = os.path.join(ROOT, 'website', 'index.html')
SHOTS = [
    ('shop', 'The shop, first thing'),
    ('visitor', 'Somebody always comes asking'),
    ('study', 'Upstairs: the study'),
    ('lab', 'The laboratory, at the top of the tower'),
    ('notes', 'His notes to himself: what to do next'),
    ('quarters', 'Downstairs: a bed and a fire'),
    ('grounds', 'The keep at the forest\'s edge'),
    ('forest', 'Gathering in the woods'),
    ('fen', 'The fen, where the church went under'),
    ('realm', 'The Mid-Realm, through the portal'),
    ('night_build', 'Dusk: traps on the path, wards beside it'),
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
# the SD card file: the CI copies sd/wizkeep/sprites.z next to the page, like the firmware
sd = ('<!-- sd:start -->\n    <a class="btn btn-secondary" href="sd/wizkeep/sprites.z" '
      'download="sprites.z">Download SD Card File</a>\n    <!-- sd:end -->')
html = re.sub(r'<!-- sd:start -->.*?<!-- sd:end -->', lambda m: sd, html, flags=re.S)
# the crest: the wizard himself, from the game's own art, in place of an emoji
im = Image.open(os.path.join(ROOT, 'docs', 'screens', 'crest.png')).convert('RGBA')
buf = io.BytesIO(); im.save(buf, 'PNG', optimize=True)
crest = ('<!-- crest:start --><img class="crest" src="data:image/png;base64,' + base64.b64encode(buf.getvalue()).decode() +
         f'" width="{im.width * 2}" height="{im.height * 2}" alt="The wizard"><!-- crest:end -->')
html = re.sub(r'<!-- crest:start -->.*?<!-- crest:end -->', lambda m: crest, html, flags=re.S)
open(PAGE, 'w').write(html)
print('website/index.html:', len(html) // 1024, 'KB')
