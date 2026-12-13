#!/usr/bin/env python3
"""Takes the website's screenshots from the game itself (the PC harness, tools/host/wkhost) and
saves clean copies in docs/screens, plus the crest: the wizard's own portrait. Then run
build_site.py to put them into website/index.html.
    tools/host/build.sh && python3 tools/website/make_shots.py && python3 tools/website/build_site.py
"""
import os, sys, tempfile
from PIL import Image
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'devpack'))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'assets'))
import make_devpack as D   # its run() drives the harness
import build_assets as B   # its shrink() makes sprites the way the game does
import catalog as C

B0 = D.BEGIN + ['cheat panel 0', 'cheat served 1']   # served: no first-day hint over the picture
SHOTS = {
    # the day
    'shop': B0 + ['cheat level 6', 'cheat talk 1', 'wait 0.5'],
    'study': B0 + ['cheat level 9', 'cheat map 4', 'wait 0.6'],
    'lab': B0 + ['cheat level 9', 'cheat research 3', 'cheat research 34', 'cheat map 5', 'wait 0.6'],
    'quarters': B0 + ['cheat level 9', 'cheat research 7', 'cheat map 6', 'wait 0.6'],
    'notes': B0 + ['cheat level 3', 'cheat panel 7', 'wait 0.3'],
    'visitor': B0 + ['cheat level 21', 'cheat talk 122', 'cheat open 0', 'wait 0.3'],
    'grounds': B0 + ['cheat level 6', 'cheat map 0', 'wait 1.2'],
    'forest': B0 + ['cheat map 2', 'wait 0.5', 'tapobj 1 0', 'wait 1.3'],
    'fen': B0 + ['cheat level 14', 'cheat spells 15', 'cheat away 2', 'wait 3.5'],
    'realm': B0 + ['cheat level 22', 'cheat all 3', 'cheat spells 15', 'cheat away 3 9', 'wait 4'],
    # the night
    'night_build': B0 + ['cheat level 12', 'cheat research 36', 'cheat night 0', 'wait 1', 'cheat adddef 2 17 17', 'cheat deflevel 3',
                         'cheat adddef 2 23 17', 'cheat deflevel 3', 'cheat adddef 2 20 19', 'cheat deflevel 3', 'cheat merge 0',
                         'cheat adddef 0 20 22', 'cheat adddef 4 21 24', 'cheat adddef 1 19 23', 'wait 1.6'],
    'night_wave': B0 + ['cheat level 16', 'cheat spells 15', 'cheat all 2', 'cheat spire 3', 'cheat night 0', 'wait 1',
                        'cheat adddef 2 18 18', 'cheat adddef 2 22 16', 'cheat adddef 0 20 22', 'cheat startwave 0', 'wait 5.15'],
}

def main():
    out = os.path.join(ROOT, 'docs', 'screens')
    os.makedirs(out, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        for name, script in SHOTS.items():
            img, _ = D.run(script + ['shot ' + name], name, tmp)
            img.save(os.path.join(out, name + '.png'))
            print('docs/screens/' + name + '.png')
    # the crest: the wizard's portrait, at the game's own size (the page scales it up crisply)
    k = [k for k, v in C.CHARS.items() if v == 'wizard'][0]
    src = os.path.join(ROOT, 'art', 'extracted', 'chars', f'c{k:03d}.png')
    if os.path.exists(src):   # art/extracted isn't in the checkpoint zips; the crest.png already made stays
        B.shrink(Image.open(src).convert('RGBA'), box=(52, 64)).save(os.path.join(out, 'crest.png'))
        print('docs/screens/crest.png')

if __name__ == '__main__':
    main()
