#!/usr/bin/env python3
"""Dev review pack for Wizard's Keep (internal, not user facing).

Drives the PC harness (tools/host/wkhost) through every screen, takes the screenshots, puts
numbered markers on them with footnotes underneath, renders every map whole, and binds it all
with the expected-behaviour write-up (docs/dev/DEV_REVIEW.md) into one PDF.

    tools/host/build.sh && python3 tools/devpack/make_devpack.py
"""
import os, re, subprocess, sys, tempfile, textwrap
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
HOST = os.path.join(ROOT, 'tools', 'host', 'wkhost')
OUT = os.path.join(ROOT, 'docs', 'dev')
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf'
FONTB = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'

# object kinds (src/game/world.h)
K = dict(DECOR=0, NODE=1, PLOT=2, DOOR=3, EXIT=4, SHELF=5, CAULDRON=6, COUNTER=7, BED=8, BOOKCASE=9,
         WELL=10, PORTAL=11, BRAMBLE=12, SIGN=13, MARKET=14, GREENHOUSE=15, LOG=16, NPC=17, RIFT=18, CACHE=19,
         GLIMMER=20, WAYSTONE=21)
# panels (src/game/game.h)
P = dict(BAG=2, BREW=3, SHELF=4, PLANT=5, RESEARCH=6, JOURNAL=7, DIALOG=8, SUMMARY=9, CONFIRM=10, TOWER=13, MARKET=14, LOG=15,
         BARTER=16, REALM=17)

BEGIN = ['tap 160 177', 'wait 0.6']

# which NODES entries are in which zone (src/game/data.cpp): the river's and fen's finds carry their NODES index
def _node_zones():
    src = open(os.path.join(ROOT, 'src', 'game', 'data.cpp')).read()
    block = src[src.index('const NodeDef NODES[] = {'):]
    block = block[:block.index('};')]
    zones = {}
    for i, m in enumerate(re.finditer(r'\{"[^"]+", SPR_\w+, IT_\w+, \d+, \d+, IT_\w+, [\d.]+f?, (\d+),', block)):
        zones.setdefault(int(m.group(1)), []).append(i)
    return zones
NODE_ZONE = _node_zones()
RIVER_NOTE = 'River finds: white willow, watermint, mussel beds (pearls), the kingfisher bank.'
FEN_NOTE = 'Fen finds: sundew, bog myrtle, bog iron.'


def font(size, bold=False):
    return ImageFont.truetype(FONTB if bold else FONT, size)


def run(script, name, tmp):
    """Run the harness on a script; returns (image, sidecar dict)."""
    sp = os.path.join(tmp, name + '.txt.in')
    with open(sp, 'w') as f:
        f.write('\n'.join(script) + '\n')
    save = os.path.join(tmp, name + '.save')
    if os.path.exists(save):
        os.remove(save)
    subprocess.run([HOST, sp, tmp, save], check=True, stdout=subprocess.DEVNULL)
    return Image.open(os.path.join(tmp, name + '.ppm')).convert('RGB'), sidecar(os.path.join(tmp, name + '.txt'))


def sidecar(path):
    d = dict(cam=(0, 0), wiz=(0, 0), obj=[], vis=[], en=[], defs=[], pick=[])
    if not os.path.exists(path):
        return d
    for line in open(path):
        p = line.split()
        if not p:
            continue
        if p[0] == 'cam': d['cam'] = (int(p[1]), int(p[2]))
        elif p[0] == 'wiz': d['wiz'] = (int(p[1]), int(p[2]))
        elif p[0] == 'obj': d['obj'].append(dict(kind=int(p[1]), spr=p[2], x=int(p[3]), y=int(p[4]), h=int(p[5]), a=int(p[6])))
        elif p[0] == 'vis': d['vis'].append(dict(id=int(p[1]), state=int(p[2]), x=int(p[3]), y=int(p[4])))
        elif p[0] == 'en': d['en'].append(dict(id=int(p[1]), x=int(p[2]), y=int(p[3]), boss=int(p[4])))
        elif p[0] == 'def': d['defs'].append(dict(type=int(p[1]), tx=int(p[2]), ty=int(p[3]), lvl=int(p[4])))
        elif p[0] == 'pick': d['pick'].append((int(p[1]), int(p[2])))
    return d


def anchor(a, sc):
    """Where a marker goes on the 320x240 screen."""
    cx, cy = sc['cam']
    t = a[0]
    if t == 'ui':
        return a[1], a[2]
    if t == 'wiz':
        return sc['wiz'][0] - cx, sc['wiz'][1] - 22 - cy
    if t == 'obj':
        for o in sc['obj']:
            if o['spr'] == a[1]:
                return o['x'] - cx, o['y'] - o['h'] // 2 - cy
    if t == 'kind':
        n = a[2] if len(a) > 2 else 0
        hits = [o for o in sc['obj'] if o['kind'] == a[1]]
        # prefer ones on screen
        hits.sort(key=lambda o: 0 if 0 <= o['x'] - cx < 320 and 20 <= o['y'] - cy < 240 else 1)
        if len(hits) > n:
            o = hits[n]
            h = o['h'] if o['spr'] != '-' else o['h']
            return o['x'] - cx, o['y'] - max(8, h // 2) - cy
    if t == 'vis':
        if len(sc['vis']) > a[1]:
            v = sc['vis'][a[1]]
            return v['x'] - cx, v['y'] - 16 - cy
    if t == 'visfeet':
        if len(sc['vis']) > a[1]:
            v = sc['vis'][a[1]]
            return v['x'] - cx, v['y'] + 4 - cy
    if t == 'en':
        es = sorted(sc['en'], key=lambda e: -e['boss'])
        if len(es) > a[1]:
            e = es[a[1]]
            return e['x'] - cx, e['y'] - 14 - cy
    if t == 'def':
        if len(sc['defs']) > a[1]:
            d = sc['defs'][a[1]]
            return d['tx'] * 16 + 8 - cx, d['ty'] * 16 + 4 - cy
    if t == 'pick':
        if len(sc['pick']) > a[1]:
            p = sc['pick'][a[1]]
            return p[0] - cx, p[1] - 6 - cy
    if t == 'world':
        return a[1] - cx, a[2] - cy
    return None


def marker(d, x, y, n, scale):
    r = 11 if scale >= 2 else 9
    d.ellipse((x - r - 2, y - r - 2, x + r + 2, y + r + 2), fill=(0, 0, 0))
    d.ellipse((x - r, y - r, x + r, y + r), fill=(255, 214, 64))
    f = font(13 if n < 10 else 11, True)
    w = d.textlength(str(n), font=f)
    d.text((x - w / 2, y - 8), str(n), fill=(0, 0, 0), font=f)


def annotate(img, notes, title, scale, anchor_fn):
    """img scaled by `scale`, markers on it, footnotes underneath. notes = [(anchor, text)]"""
    W, H = img.width * scale, img.height * scale
    base = img.resize((W, H), Image.NEAREST)
    f = font(15)
    lines = []
    wrapw = max(60, int(W / 8.6))
    numbered = []
    seen = {}
    for a, text in notes:
        if text in seen:
            n = seen[text]
        else:
            n = len(seen) + 1
            seen[text] = n
            numbered.append((n, text))
        numbered_anchor = anchor_fn(a)
        if numbered_anchor is not None:
            lines.append((n, numbered_anchor))
    foot = []
    for n, text in numbered:
        wrapped = textwrap.wrap(text, wrapw - 5)
        foot.append((n, wrapped))
    fh = sum(len(w) for _, w in foot) * 20 + len(foot) * 6 + 60
    canvas = Image.new('RGB', (W, H + fh), (250, 248, 242))
    canvas.paste(base, (0, 0))
    d = ImageDraw.Draw(canvas)
    # each marker sits a little off its target with a leader line, so it never hides what it points at
    placed = []
    for n, (x, y) in lines:
        px = max(4, min(W - 4, x * scale)); py = max(4, min(H - 4, y * scale))
        best = None
        for ox, oy in ((-22, -22), (22, -22), (-22, 22), (22, 22), (-30, 0), (30, 0), (0, -30), (0, 30)):
            mx, my = px + ox, py + oy
            if not (14 <= mx <= W - 14 and 14 <= my <= H - 14):
                continue
            if any((mx - qx) ** 2 + (my - qy) ** 2 < 26 ** 2 for qx, qy in placed):
                continue
            best = (mx, my); break
        if best is None:
            best = (max(14, min(W - 14, px - 22)), max(14, min(H - 14, py - 22)))
        mx, my = best
        d.line((px, py, mx, my), fill=(0, 0, 0), width=4)
        d.line((px, py, mx, my), fill=(255, 214, 64), width=2)
        d.ellipse((px - 4, py - 4, px + 4, py + 4), fill=(0, 0, 0))
        d.ellipse((px - 2, py - 2, px + 2, py + 2), fill=(255, 214, 64))
        placed.append((mx, my))
        marker(d, mx, my, n, scale)
    d.text((16, H + 12), title, fill=(40, 30, 60), font=font(18, True))
    y = H + 42
    for n, wrapped in foot:
        marker(d, 26, y + 9, n, 2)
        for i, w in enumerate(wrapped):
            d.text((48, y + i * 20), w, fill=(30, 30, 30), font=f)
        y += len(wrapped) * 20 + 6
    return canvas


# ---------------------------------------------------------------------------------------------
# every screen: id, title, script, [(anchor, footnote)]
HUD = [(('ui', 46, 9), 'Clock: day and time. The thin bar under it is the day running out toward nightfall (19:00).'),
       (('ui', 128, 9), 'Gold.'),
       (('ui', 280, 9), 'Renown level and progress to the next level.')]

SCREENS = [
    ('01_title', 'Title screen (first launch)', [], [
        (('ui', 160, 28), 'Title over the keep at dusk.'),
        (('ui', 160, 177), 'Begin starts a new game. With a save present this shows "Continue - day N" and "New game" (asks to confirm).')]),
    ('02_shop', 'The shop, start of day 1', BEGIN + ['wait 1'], HUD + [
        (('wiz',), 'The wizard (player). Tap the floor to walk; tap things to use them.'),
        (('kind', K['COUNTER']), 'The counter: customers wait in front of it; tap it (or the customer) to serve.'),
        (('kind', K['SHELF'], 0), 'Shelves: show what is for sale and how many. Tap to stock from the bag.'),
        (('kind', K['SHELF'], 2), 'Shelves: show what is for sale and how many. Tap to stock from the bag.'),
        (('kind', K['CAULDRON']), 'Cauldron: brew recipes and experiment.'),
        (('kind', K['BOOKCASE']), 'Bookcase: research.'),
        (('ui', 100, 205), 'First-day hint. Disappears after the first customer is served.'),
        (('ui', 238, 223), 'Bag (also hardware A).'),
        (('ui', 291, 223), 'Journal (also hardware B).')]),
    ('03_customer', 'A customer waiting at the counter', BEGIN + ['cheat talk 1', 'wait 0.4'], [
        (('vis', 0), 'Customer waiting. The bubble shows what they want ("?" buyer with nothing found, "!" quest, "*" special).'),
        (('visfeet', 0), 'Patience bar: green, then red. When it empties they leave unhappy.'),
        (('wiz',), 'Tap the customer or the counter: the wizard steps behind the counter and the conversation opens.')]),
    ('04_dialog_request', 'Conversation: a request', BEGIN + ['cheat talk 1', 'cheat open 0', 'wait 0.2'], [
        (('ui', 38, 160), 'Portrait of the visitor (from the character roster).'),
        (('ui', 150, 125), 'Name and title.'),
        (('ui', 200, 150), 'What they say, with the price they will pay.'),
        (('ui', 120, 170), 'The item and count wanted, and how many you have (green when you have enough).'),
        (('ui', 131, 216), 'Give: hands the items over, earns gold and renown. Greyed out if you do not have enough.'),
        (('ui', 252, 216), 'Sorry: they leave (no penalty beyond the missed sale).')]),
    ('05_dialog_buyer', 'Conversation: a buyer who took something off a shelf', BEGIN + ['cheat talk 2', 'cheat open 0', 'wait 0.2'], [
        (('ui', 200, 150), 'The buyer names the item and the price.'),
        (('ui', 110, 216), 'Sell: full price.'),
        (('ui', 192, 216), 'Haggle: half the time they pay 1.5x; otherwise they put it back and leave.'),
        (('ui', 274, 216), 'Not for sale: the item goes back on the shelf.')]),
    ('06_dialog_quest', 'Conversation: a quest offer', BEGIN + ['cheat talk 16', 'cheat open 0', 'wait 0.2'], [
        (('ui', 200, 150), 'The quest: what to bring and by when (shown in the journal once accepted).'),
        (('ui', 131, 216), 'Accept. The giver returns later; then the options are Hand over / Not yet.'),
        (('ui', 252, 216), 'Decline.')]),
    ('07_bag', 'The bag', BEGIN + ['cheat all 2', 'btn A', 'wait 0.1', 'tap 40 60', 'wait 0.1'], [
        (('ui', 200, 31), 'Tabs: All, Gathered (materials, drops, seeds), Brews, Charms.'),
        (('ui', 40, 62), 'Items with counts. Tap one to select it.'),
        (('ui', 70, 162), 'Pages when there are more than 18 kinds.'),
        (('ui', 180, 196), 'The selected item: name, value, its label. By day, Notes opens its page in the grimoire. At night usable items get a Use button and charms a Place button.'),
        (('ui', 296, 31), 'Close (or C).')]),
    ('08_cauldron', 'The cauldron: recipes', BEGIN + ['cheat all 2', 'cheat panel 3', 'wait 0.1'], [
        (('ui', 120, 54), 'A known recipe and what it makes.'),
        (('ui', 70, 74), 'Ingredients with have/need (green enough, red short).'),
        (('ui', 220, 52), 'Brew time in game minutes (halved by the twin cauldron).'),
        (('ui', 274, 64), 'Brew: starts it (only when you have everything). Collect from the cauldron when it bubbles gold.'),
        (('ui', 212, 31), 'Experiment tab.'),
        (('ui', 230, 214), 'How many recipes you know.')]),
    ('09_experiment', 'The cauldron: experimenting', BEGIN + ['cheat all 2', 'cheat panel 3', 'cheat tab 1', 'wait 0.1', 'tap 40 118', 'tap 88 118', 'wait 0.1'], [
        (('ui', 60, 80), 'Up to three ingredients in the pot (tap one to take it out).'),
        (('ui', 181, 80), 'Mix: the right set teaches the recipe (+5 renown) and brews it; the wrong one makes Murky Sludge.'),
        (('ui', 251, 80), 'Clear the pot.'),
        (('ui', 150, 140), 'Your materials and drops: tap to add.')]),
    ('10_shelf', 'A shelf', BEGIN + ['cheat all 2', 'cheat panel 4', 'wait 0.1'], [
        (('ui', 100, 66), 'What is on this shelf now and the rough price.'),
        (('ui', 263, 66), 'Take back: returns the stock to the bag.'),
        (('ui', 100, 120), 'Your bag (brews and charms first): tap to stock up to 6 of one thing.')]),
    ('11_plant', 'Planting a garden plot', BEGIN + ['cheat all 2', 'cheat panel 5', 'wait 0.1'], [
        (('ui', 40, 80), 'Your seeds with counts; the small number is days to grow. Tap to plant.'),
        (('ui', 160, 49), 'Water every day (tap the plot, use the well, or let it rain).')]),
    ('12_research', 'The bookcase: research', BEGIN + ['cheat gold 300', 'cheat all 4', 'cheat panel 6', 'wait 0.1'], [
        (('ui', 100, 48), 'A study and what it does (three to a page; what you can study now comes first).'),
        (('ui', 60, 81), 'Cost: gold and an item, with what you have (red when short).'),
        (('ui', 270, 69), 'Study: applies at once.'),
        (('ui', 100, 189), 'Locked studies say why (a renown level or an earlier study). Finished ones go to the end.'),
        (('ui', 60, 222), 'Pages.')]),
    ('12b_research_late', 'The bookcase later on (level 14)', BEGIN + ['cheat level 14', 'cheat gold 3000', 'cheat all 6', 'cheat research 0', 'cheat research 13',
                                                               'cheat research 11', 'cheat research 12', 'cheat panel 6', 'wait 0.1'], [
        (('ui', 100, 48), 'New in 0.5: nine more studies (level 3 to 17), among them the spawn logs, the barrow road and a fourth defence level.'),
        (('ui', 150, 160), 'From level 12, three studies you can keep taking (Refine the Wand, Thicken the Walls, Spread Your Name): each rank costs more. The bookcase never runs dry.'),
        (('ui', 60, 222), 'Pages.')]),
    ('13_journal_quests', 'Journal: quests', BEGIN + ['cheat quest 1', 'cheat quest 2', 'cheat panel 7', 'wait 0.1'], [
        (('ui', 200, 31), 'Tabs: Quests, Grimoire, Folk, Night.'),
        (('ui', 100, 50), 'Active quests: what to bring, how many you have, days left. Done and failed ones are listed too.'),
        (('ui', 160, 222), 'Totals: served, nights held, creatures beaten.')]),
    ('14_journal_grimoire', 'Journal: the grimoire', BEGIN + ['cheat panel 7', 'cheat tab 1', 'cheat sel 54', 'wait 0.1'], [
        (('ui', 150, 60), 'Everything you have gathered, brewed, been asked for, or read of in a recipe.'),
        (('ui', 60, 120), 'The selected entry, with its ingredients if you know the recipe.'),
        (('ui', 160, 150), 'The wizard\'s own note on it, in plain words: what it is and why it matters.'),
        (('ui', 60, 218), 'Pages.')]),
    ('14b_journal_folk', 'Journal: folk you have met', BEGIN + ['cheat met 30', 'cheat panel 7', 'cheat tab 2', 'cheat sel 1', 'wait 0.1'], [
        (('ui', 150, 80), 'Portraits of everyone met ("?" for those not met yet).'),
        (('ui', 160, 168), 'The selected visitor: name, title and greeting.'),
        (('ui', 60, 218), 'Pages (the cast is about 80).')]),
    ('15_journal_night', 'Journal: creatures of the night', BEGIN + ['cheat seen 14', 'cheat panel 7', 'cheat tab 3', 'cheat sel 2', 'wait 0.1'], [
        (('ui', 150, 74), 'Creatures faced so far ("?" for unseen).'),
        (('ui', 160, 158), 'The selected creature: name, what it does, what it drops.')]),
    ('16_market', 'The market stall', BEGIN + ['cheat gold 120', 'cheat level 3', 'cheat panel 14', 'wait 0.1'], [
        (('ui', 50, 76), 'Goods: icon, how many you have, price. Tap to buy one.'),
        (('ui', 200, 196), 'Higher-level goods show the renown level they need.')]),
    ('16b_market_late', 'The market stall, second page (level 12)', BEGIN + ['cheat gold 400', 'cheat level 12', 'cheat panel 14', 'wait 0.1', 'tap 105 224', 'wait 0.1'], [
        (('ui', 50, 70), 'Later stock: wolfsbane and hellebore seed, earthstars and elf cups (levels 10-11). Mushrooms, mandrake and St John\'s wort are on the first page.'),
        (('ui', 70, 222), 'Pages: 25 goods in all.')]),
    ('17b_spawn_logs', 'The spawn logs by the garden', BEGIN + ['cheat research 13', 'cheat research 14', 'cheat log 0 4 0', 'cheat log 1 0 2', 'cheat log 2 3 0',
                                                             'cheat map 0', 'cheat wizat 440 330', 'wait 1.5'], [
        (('kind', K['LOG'], 0), 'A log that is ready: the mushroom is up and a sparkle shows. Tap to pick 2-4; it fruits again in 2-3 days on its own.'),
        (('kind', K['LOG'], 1), 'A log still growing: a sprout. Tap to see how long, or to start it again with another mushroom.'),
        (('kind', K['LOG'], 4), 'A bare log: tap to rub a mushroom into it (uses one).'),
        (('wiz',), 'Three logs with The Spawn Logs (level 3); six, and a bigger crop, with The Mushroom Cellar (level 9).')]),
    ('17c_log_panel', 'A spawn log: choosing a mushroom', BEGIN + ['cheat research 13', 'cheat all 2', 'cheat log 0 1 2', 'cheat panel 15', 'wait 0.1'], [
        (('ui', 120, 54), 'What is growing on it and when it is ready.'),
        (('ui', 40, 100), 'Mushrooms you have that grow on a log (fly agaric, inkcap, foxfire, dreaming bolete, earthstar, scarlet elf cup); the small number is days to fruit.'),
        (('ui', 160, 178), 'Picking one replaces what was growing.')]),
    ('17_grounds', 'The grounds by day', BEGIN + ['cheat map 0', 'wait 1.2'], [
        (('kind', K['DOOR']), 'The tower door: into the shop.'),
        (('kind', K['WELL']), 'The well: waters every plot that needs it.'),
        (('kind', K['PLOT'], 0), 'Garden plots ("water" bubble when dry).'),
        (('kind', K['GREENHOUSE']), 'Greenhouse: a few seedlings once a day.'),
        (('kind', K['MARKET']), 'Market stall: buy seeds and supplies.'),
        (('ui', 300, 200), 'The forest crowds the clearing on every side.')]),
    ('18_forest', 'The forest: gathering', BEGIN + ['cheat map 2', 'wait 0.5', 'tapobj 1 0', 'wait 1.3'], [
        (('wiz',), 'Working a find: the gold bar over the wizard fills (10 min to gather, 20 to chop).'),
        (('kind', K['NODE'], 1), 'A find that is ready: twinkling sparkle above it.'),
        (('kind', K['BRAMBLE'], 0), 'The bramble wall to the deep wood (research opens it).'),
        (('ui', 28, 231), 'Where you are.')]),
    ('18b_barrow', 'The barrow downs (level 10, The Barrow Road)', BEGIN + ['cheat research 11', 'cheat research 12', 'cheat research 16', 'cheat map 2',
                                                                     'cheat wizat 140 250', 'wait 1.5'], [
        (('wiz',), 'The fourth zone, west of the crystal hollow: dead trees, standing stones, the old mounds.'),
        (('ui', 160, 60), 'Its finds: earthstars, scarlet elf cups, wolfsbane, black hellebore, barrow yew, barrow stones (elf-shot), and fallen stars (star-iron, sometimes draconite; slow to come back).'),
        (('ui', 160, 200), 'Every zone deals its kinds out evenly: at least two spots of each.')]),
    ('19_defence_day', 'A defence by day', BEGIN + ['cheat gold 200', 'cheat adddef 2 14 15', 'cheat map 0', 'wait 1', 'cheat seldef 0', 'wait 0.1'], [
        (('ui', 60, 34), 'The defence, its level pips, what it does.'),
        (('ui', 150, 68), 'Its numbers: damage, reach, rate.'),
        (('ui', 66, 107), 'Upgrade with gold by day (essence at night), to level 3.'),
        (('ui', 184, 107), 'Take back: returns the charm to the bag.'),
        (('ui', 160, 135), 'The panel opens at the top or bottom, whichever keeps the defence in view.'),
        (('def', 0), 'The reach ring.')]),
    ('20_bed', 'Resting until nightfall', BEGIN + ['cheat minute 900', 'tapobj 8 0', 'wait 4'], [
        (('ui', 160, 100), 'After noon the bed offers to skip to dusk; before noon it says it is too early.')]),
    ('21_dusk', 'Dusk on the grounds', BEGIN + ['cheat map 0', 'cheat minute 1100', 'wait 1'], [
        (('ui', 46, 9), 'The clock bar turns orange at dusk.'),
        (('ui', 160, 120), 'The light warms and reddens from 16:30; lamps start to glow.')]),
    # ---- the river, the fen, the mid-realm (0.6) ----
    ('29_river', 'The river (west road, level 4)', BEGIN + ['cheat level 6', 'cheat minute 540', 'cheat away 1', 'cheat wizat 300 300', 'wait 1.5'], [
        (('wiz',), 'The road from the keep comes in on the east edge (walk off it to go back). The jetty runs out into the river.'),
        (('ui', 70, 120), 'The river. The far bank is the village side: nobody crosses it from here.'),
        (('kind', K['NPC']), 'Ambrose, the hermit of the ford, by his cottage: tap to talk.'),
        (('ui', 300, 210), 'Bag and Journal as usual: no fighting here.')]),
    ('29b_ferry', 'The ferry, out on the river', BEGIN + ['cheat level 6', 'cheat minute 600', 'cheat away 1', 'cheat wizat 260 286', 'wait 0.6', 'cheat ferry 0', 'wait 0.1'], [
        (('ui', 70, 175), 'Wat the ferryman poling villagers up and down the river. He works most days between 8:00 and 17:30, ties up on the far side in between, and never lands this side.'),
        (('ui', 150, 120), 'Tap the boat to shout across: gossip, and now and then a parcel thrown over from the village (once a day).')]),
    ('30_hermit', 'Ambrose, hermit of the ford', BEGIN + ['cheat level 6', 'cheat away 1', 'cheat hermit 0', 'wait 0.2'], [
        (('ui', 150, 216), 'Barter: three swaps a day, no coin.'),
        (('ui', 214, 216), 'Any news?: one rumour a day: the next boss night, finds you\'re short of, who is coming to the shop, the fen, the portal.'),
        (('ui', 276, 216), 'Any work?: a rotating errand (bring N of something in 3-5 days for gold and renown). From level 12 his first errand opens the fen.')]),
    ('30b_barter', 'Bartering with the Hermit', BEGIN + ['cheat level 12', 'cheat all 6', 'cheat away 1', 'cheat hermit 14', 'wait 0.1'], [
        (('ui', 80, 96), 'What he wants, how many, and how many you have.'),
        (('ui', 200, 96), 'What he gives: rarer things, better as your level rises (moonstone, pearls, seeds, elf-shot, later star-iron and nightglass).'),
        (('ui', 278, 94), 'Swap: once each per day; new offers tomorrow.')]),
    ('30c_errand', 'The Hermit\'s errand', BEGIN + ['cheat level 8', 'cheat away 1', 'cheat hermit 16', 'wait 0.1'], [
        (('ui', 190, 150), 'The errand: what, how many and by when. It shows in the journal\'s Quests tab while you work on it, and lapses if late.'),
        (('ui', 131, 216), 'Take it on.')]),
    ('31_fen', 'The fen (east road; opened by the Hermit\'s lanterns)', BEGIN + ['cheat level 14', 'cheat spells 15', 'cheat all 2', 'cheat away 2', 'wait 2'], [
        (('ui', 40, 26), 'Health and mana: by day in the fen the wizard fights with his staff and spells.'),
        (('ui', 200, 26), 'Where you are.'),
        (('ui', 80, 221), 'Spells and quick potions, the same as at night. Tap a spell, then a spot (fire, lightning); frost and the familiar cast at once.'),
        (('ui', 296, 221), 'Bag.'),
        (('ui', 160, 120), 'Causeways over the bog; pools are water and can\'t be walked. Creatures keep near home until you come close, then chase; they give up if you run far enough. Beaten ones stay beaten until tomorrow.'),
        (('ui', 12, 140), 'Walk off the west edge to go home. If the wizard falls here he wakes at this edge an hour later, none the worse.')]),
    ('32_realm_start', 'The portal: choosing where to begin', BEGIN + ['cheat level 22', 'cheat away 3 12', 'cheat panel 17', 'wait 0.1'], [
        (('ui', 160, 70), 'Deepest depth reached. One trip a day; inside, the clock stands still.'),
        (('ui', 120, 124), 'Waystones: begin at depth 1, or at any 5n+1 you have reached.')]),
    ('33_realm', 'The Mid-Realm, depth 1', BEGIN + ['cheat level 20', 'cheat spells 15', 'cheat away 3 1', 'wait 3.5'], [
        (('kind', K['WAYSTONE']), 'A waystone: depths 1, 6, 11... you can start from next time.'),
        (('ui', 200, 26), 'The depth.'),
        (('ui', 282, 30), 'Portal out: back to the keep at once, with everything found.'),
        (('ui', 160, 150), 'Every depth is a new map: paths through the nothing, caches to open, night creatures to hunt, and the way down (an arch) at the far end. Deeper is harder and richer.'),
        (('ui', 80, 221), 'Spells and potions.')]),
    ('33b_realm_guardian', 'A guardian depth (every fifth)', BEGIN + ['cheat level 22', 'cheat spells 15', 'cheat away 3 5', 'wait 3.5'], [
        (('ui', 160, 52), 'The guardian (the great creatures, in turn): the way down is sealed while it stands. Beating one drops a Heart of Night.')]),
    ('34_realm_fall', 'Falling in the Mid-Realm', BEGIN + ['cheat level 20', 'cheat away 3 4', 'cheat wizhp 0', 'wait 0.3'], [
        (('ui', 160, 60), 'Thrown out through the portal.'),
        (('ui', 160, 110), 'Half of everything found this trip (rounded up) and half the gold are left in a glimmer at that depth. Go back to it next trip to take it all back; fall again first and it is gone.'),
        (('ui', 160, 200), 'Onward: you are on the grounds by the portal; the day carries on where it stopped.')]),
    # ---- night ----
    ('22_night_build', 'Night: the build phase', BEGIN + ['cheat night 0', 'wait 2.6'], [
        (('ui', 40, 9), 'Night number.'),
        (('ui', 180, 9), 'Essence: the night\'s building currency.'),
        (('ui', 70, 26), 'Keep health (the "lives").'),
        (('ui', 170, 26), 'Wizard health.'),
        (('ui', 270, 26), 'Wizard mana.'),
        (('ui', 50, 46), 'Next wave and the countdown.'),
        (('ui', 140, 46), 'What the next wave brings (types and counts; +BOSS on boss waves).'),
        (('ui', 247, 46), 'Send now: start the wave early for bonus essence.'),
        (('ui', 300, 46), 'Speed x1 / x2.'),
        (('world', 320, 300), 'The red dots: the route the creatures will walk.'),
        (('ui', 24, 221), 'Build bar: each defence with its essence cost, "free" plus a count if you have its charm, or the renown level that unlocks it.'),
        (('ui', 296, 221), 'Switch to spells.')]),
    ('22b_night_build_late', 'Night: the build bar later on (level 14, all eight defences)', BEGIN + ['cheat level 14', 'cheat night 0', 'wait 2.6'], [
        (('ui', 160, 221), 'Eight defences share the bar. New in 0.5: Lych Lantern (level 11: flares and freezes everything near it for a moment) and Barrow Sentinel (level 13: long reach, heavy shots at the toughest thing in range).'),
        (('ui', 296, 221), 'Switch to spells.')]),
    ('23_night_placing', 'Night: placing a Hermetic Ward', BEGIN + ['cheat night 0', 'wait 2.6', 'tap 113 221', 'wait 0.1'], [
        (('ui', 113, 221), 'The chosen defence (purple).'),
        (('world', 280, 290), 'Green tiles: where it can go (towers beside the route, traps and barricades on it).'),
        (('ui', 160, 192), 'What to do.'),
        (('ui', 296, 221), 'Done: stop placing.')]),
    ('24_night_tower', 'Night: a defence\'s panel', BEGIN + ['cheat night 0', 'wait 2.6', 'cheat adddef 2 18 18', 'cheat essence 80', 'cheat seldef 0', 'wait 0.1'], [
        (('def', 0), 'The reach ring of the selected defence.'),
        (('ui', 66, 107), 'Upgrade with essence (up to level 3).'),
        (('ui', 184, 107), 'Remove: refunds half the essence spent.'),
        (('ui', 277, 107), 'Close (the night waits while this is open).')]),
    ('25_night_wave', 'Night: a wave in progress', BEGIN + ['cheat spells 15', 'cheat all 2', 'cheat night 0', 'wait 1',
                                                         'cheat adddef 2 18 18', 'cheat adddef 2 22 16', 'cheat adddef 0 19 19', 'cheat adddef 4 2 9',
                                                         'cheat startwave 0', 'wait 9'], [
        (('en', 0), 'Creatures follow the route; health bars show once hurt.'),
        (('def', 0), 'Hermetic Ward striking the creature nearest the door.'),
        (('def', 2), 'Blackthorn Snare on the route.'),
        (('wiz',), 'The wizard auto-bolts the nearest creature; tap one to focus it.'),
        (('ui', 60, 41), 'Wave progress: how many are left.'),
        (('ui', 80, 221), 'Spells: mana cost on each, dark sweep while cooling down. Salamander Fire and Jove\'s Lightning: tap the spell, then the spot.'),
        (('ui', 200, 221), 'Quick items (balm, aether tincture, star-iron sigil) when you have them.'),
        (('ui', 296, 221), 'Back to the build bar (you can build during waves too).')]),
    ('26_night_boss', 'Night: a boss', BEGIN + ['cheat night 0', 'wait 1', 'cheat startwave 0', 'cheat boss 25', 'wait 2'], [
        (('ui', 155, 66), 'The boss\'s name and health bar.'),
        (('en', 0), 'The boss (one every fifth night, in the last wave).')]),
    ('27_night_down', 'Night: the wizard is down', BEGIN + ['cheat night 0', 'wait 1', 'cheat startwave 0', 'cheat wizhp 0', 'wait 0.6'], [
        (('ui', 160, 126), 'Down for 6 seconds, then he gets up at the door with some health back.')]),
    ('28_dawn', 'Dawn: the keep held', BEGIN + ['cheat all 1', 'cheat night 0', 'wait 1', 'cheat adddef 2 18 18', 'cheat adddef 2 22 16', 'cheat adddef 2 17 10',
                                               'tap 246 46', 'wait 45', 'tap 246 46', 'wait 45', 'tap 246 46', 'wait 60'], [
        (('ui', 160, 42), 'Dawn of the next day.'),
        (('ui', 160, 64), 'The keep held, or was breached (which costs a quarter of your gold).'),
        (('ui', 110, 100), 'Creatures beaten, gold gathered (and lost).'),
        (('ui', 70, 145), 'Spoils: items the creatures dropped.'),
        (('ui', 160, 200), 'Good morning: on to the next day in the shop.')]),
]


# clean (unannotated) copies of these go to docs/screens for the README and the website
PUBLIC = {'02_shop', '03_customer', '04_dialog_request', '08_cauldron', '17_grounds', '18_forest', '22_night_build', '25_night_wave', '28_dawn'}


def maps(tmp):
    """Whole maps with footnotes."""
    out = []
    # day maps
    script = BEGIN + ['cheat research 13', 'cheat research 14', 'mapshot 0 map_grounds', 'mapshot 1 map_shop', 'mapshot 2 map_forest']
    sp = os.path.join(tmp, 'maps.in')
    open(sp, 'w').write('\n'.join(script) + '\n')
    subprocess.run([HOST, sp, tmp, os.path.join(tmp, 'maps.save')], check=True, stdout=subprocess.DEVNULL)
    # night grounds with defences and the route
    script = BEGIN + ['cheat nights 2', 'cheat night 0', 'wait 1', 'cheat adddef 2 18 18', 'cheat adddef 2 22 16', 'cheat adddef 0 19 19', 'cheat adddef 4 2 9',
                      'cheat adddef 5 9 12', 'cheat adddef 1 30 21', 'mapshot 0 map_grounds_night']
    open(sp, 'w').write('\n'.join(script) + '\n')
    subprocess.run([HOST, sp, tmp, os.path.join(tmp, 'maps2.save')], check=True, stdout=subprocess.DEVNULL)

    def objs(name):
        o = []
        for line in open(os.path.join(tmp, name + '.txt')):
            p = line.split()
            if p[0] == 'def':
                o.append(dict(kind='def', type=int(p[1]), tx=int(p[2]), ty=int(p[3])))
            else:
                o.append(dict(kind=int(p[0]), x=int(p[1]), y=int(p[2]), h=int(p[3]), spr=p[4], a=int(p[5])))
        return o

    def note_for(o, mapid):
        k = o['kind']
        if k == 'def':
            names = ['Blackthorn Snare (trap, on the route)', 'Kenaz Rune (trap, on the route)', 'Hermetic Ward (tower, beside the route)',
                     'Rime Shard (tower)', 'Rowan Palisade (on the route: they go round or smash it)', 'Puffball Censer (tower)',
                     'Lych Lantern (tower: freezes)', 'Barrow Sentinel (tower: long reach)']
            return names[o['type']]
        s = o['spr']
        if k == K['DOOR']: return 'Tower door: into the shop. Also the creatures\' goal at night.'
        if k == K['PLOT']: return 'Garden plots (3 at first, up to 12 with research and quests).'
        if k == K['WELL']: return 'Well: waters every dry plot (10 min).'
        if k == K['GREENHOUSE']: return 'Greenhouse: 1-3 seedlings once a day.'
        if k == K['MARKET']: return 'Market stall: seeds and supplies for gold.'
        if k == K['SIGN']: return 'Sign by the road.'
        if k == K['PORTAL']: return 'The old portal: night gate 1 (the creatures appear in front of it).'
        if k == K['EXIT']:
            if mapid == 0 and o['a'] == 3:
                return 'Road ends: west to the river (level 4), east to the fen (once the Hermit opens it).'
            return {0: 'Trail into the forest (walk off the west edge).', 1: 'Shop door: out to the grounds.',
                    2: 'Back to the grounds (east edge).', 3: 'The way back to the keep.'}[mapid]
        if k == K['SHELF']: return 'Shelves (3 at first; 5 and 6 with research/quests).'
        if k == K['CAULDRON']: return 'Cauldron: brew and experiment.'
        if k == K['COUNTER']: return 'Counter: customers queue in front, the wizard serves from behind.'
        if k == K['BED']: return 'Bed: after noon, rest until nightfall.'
        if k == K['BOOKCASE']: return 'Bookcase: research.'
        if k == K['NODE']:
            return ['Finds at the forest edge (rowan, oak, vervain, fly agaric, inkcap, haws, apples, myrtle).',
                    'Finds in the deep wood (foxfire, boletes, belladonna, moonwort, mandrake, rock crystal, amber).',
                    'Finds in the crystal hollow (amethyst, moonstone, rimestone, St John\'s wort, salamander lilies).',
                    'Finds in the barrow downs (earthstar, elf cup, wolfsbane, hellebore, yew, elf-shot, fallen stars).'][max(0, min(3, o['a']))] if mapid == 2 else \
                   (RIVER_NOTE if o['a'] in NODE_ZONE.get(4, ()) else FEN_NOTE)
        if k == K['LOG']: return 'Spawn logs: grow mushrooms (The Spawn Logs / The Mushroom Cellar).'
        if k == K['NPC']: return 'Ambrose, the hermit of the ford: barter, news, errands.'
        if k == K['RIFT']: return 'The way down to the next depth (sealed while a guardian stands).'
        if k == K['CACHE']: return 'A cache: rare things and gold, richer deeper down.'
        if k == K['WAYSTONE']: return 'Waystone: you can begin here next trip.'
        if mapid == 3 and k == K['EXIT']: return 'The way back to the keep.'
        if k == K['BRAMBLE']:
            return {1: 'Bramble wall: opens with The Briar Path.', 2: 'Crystal wall: opens with The Crystal Road.',
                    3: 'Dead wood and stones: opens with The Barrow Road.'}.get(o['a'], 'Wall.')
        if s == 'b_tower': return 'The keep (tower). Solid; the door is at its foot.'
        if s == 'w_pond': return 'Pond in a forest glade.'
        return None

    def mark_map(name, mapid, title, extra, scale):
        img = Image.open(os.path.join(tmp, name + '.ppm')).convert('RGB')
        notes = []
        walls = set()
        for o in objs(name):
            n = note_for(o, mapid)
            if not n:
                continue
            if o['kind'] == K['BRAMBLE']:
                # a wall is a whole column of brambles or crystals: mark it once, halfway down
                if n in walls or o['y'] < 230:
                    continue
                walls.add(n)
            if o['kind'] == 'def':
                notes.append((('world', o['tx'] * 16 + 8, o['ty'] * 16 + 4), n))
            else:
                hh = o['h'] if o['spr'] != '-' else o['h']
                notes.append((('world', o['x'], o['y'] - max(8, hh // 2)), n))
        notes += extra
        sc = dict(cam=(0, 0))
        im = annotate(img, notes, title, scale, lambda a: (a[1], a[2]) if a[0] == 'world' else None)
        im.save(os.path.join(OUT, 'maps', name + '.png'), optimize=True)
        out.append((name, title))

    mark_map('map_grounds', 0, 'The grounds (whole map, by day)', [
        (('world', 320, 352), 'The village road: visitors arrive from the west; at night creatures come along it from both ends.'),
        (('world', 330, 290), 'The tower path down to the road.'),
        (('world', 60, 160), 'The forest trail (west), past the portal.'),
        (('world', 330, 250), 'The clearing: the forest closes in on all sides.')], 2)
    mark_map('map_grounds_night', 0, 'The grounds at night (night 3: three gates open), with defences and the route', [
        (('world', 56, 136), 'Gate 1: in front of the portal.'),
        (('world', 12, 352), 'Gate 2: the road, west end.'),
        (('world', 628, 352), 'Gate 3: the road, east end (from night 3).'),
        (('world', 320, 210), 'The keep door: anything reaching it costs the keep health.'),
        (('world', 250, 352), 'Red dots: the route they will walk (shown while building).')], 2)
    mark_map('map_shop', 1, 'The shop (inside the tower)', [], 3)
    script = BEGIN + ['cheat level 12', 'cheat away 1', 'mapshot 3 map_river', 'cheat away 2', 'mapshot 3 map_fen', 'cheat away 3 7', 'mapshot 3 map_realm']
    open(sp, 'w').write('\n'.join(script) + '\n')
    subprocess.run([HOST, sp, tmp, os.path.join(tmp, 'maps3.save')], check=True, stdout=subprocess.DEVNULL)
    mark_map('map_river', 3, 'The river (whole map)', [
        (('world', 184, 300), 'The ferry\'s lane (the boat itself is drawn when you\'re there).'),
        (('world', 60, 280), 'The far bank: the village road and jetty.')], 2)
    mark_map('map_fen', 3, 'The fen (whole map; the causeway from the west edge to the drowned church)', [
        (('world', 690, 250), 'The drowned church: walls in the water, the bell tower\'s stump on its island.')], 2)
    mark_map('map_realm', 3, 'The Mid-Realm, one depth (each is generated fresh)', [], 2)
    mark_map('map_forest', 2, 'The forest (whole map; entry on the east edge)', [
        (('world', 880, 250), 'The forest edge: open from the start.'),
        (('world', 610, 250), 'The deep wood: behind the brambles (The Briar Path, or the Fairy Ring quest).'),
        (('world', 370, 250), 'The crystal hollow: behind the crystals (The Crystal Road).'),
        (('world', 120, 250), 'The barrow downs: behind the dead wood (The Barrow Road, level 10).')], 2)
    return out


def write_pdf(screen_list, map_list):
    from reportlab.lib.pagesizes import A4
    from reportlab.lib.units import mm
    from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Image as RLImage, PageBreak, Table, TableStyle
    from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
    from reportlab.lib import colors
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    pdfmetrics.registerFont(TTFont('DV', FONT))
    pdfmetrics.registerFont(TTFont('DVB', FONTB))
    from reportlab.pdfbase.pdfmetrics import registerFontFamily
    registerFontFamily('DV', normal='DV', bold='DVB', italic='DV', boldItalic='DVB')
    ss = getSampleStyleSheet()
    body = ParagraphStyle('b', parent=ss['BodyText'], fontName='DV', fontSize=9.2, leading=12.5)
    h1 = ParagraphStyle('h1', parent=ss['Heading1'], fontName='DVB', fontSize=18, spaceAfter=8, textColor=colors.HexColor('#3b2a55'))
    h2 = ParagraphStyle('h2', parent=ss['Heading2'], fontName='DVB', fontSize=13, spaceBefore=8, spaceAfter=4, textColor=colors.HexColor('#3b2a55'))
    h3 = ParagraphStyle('h3', parent=ss['Heading3'], fontName='DVB', fontSize=11, spaceBefore=6, spaceAfter=3)
    cell = ParagraphStyle('c', parent=body, fontSize=8.6, leading=11)
    path = os.path.join(OUT, 'Wizards_Keep_Dev_Review.pdf')
    doc = SimpleDocTemplate(path, pagesize=A4, leftMargin=14 * mm, rightMargin=14 * mm, topMargin=14 * mm, bottomMargin=14 * mm,
                            title="Wizard's Keep - dev review (internal)")
    W = A4[0] - 28 * mm
    story = []

    def md_inline(t):
        t = t.replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;')
        t = re.sub(r'\*\*(.+?)\*\*', r'<b>\1</b>', t)
        t = re.sub(r'`(.+?)`', r'<font name="DV" color="#5a3d7a">\1</font>', t)
        return t

    # the write-up, from the markdown
    lines = open(os.path.join(OUT, 'DEV_REVIEW.md')).read().split('\n')
    # then every line of dialogue, for the writing pass
    subprocess.run([sys.executable, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'dump_dialogue.py')], check=True, stdout=subprocess.DEVNULL)
    lines += ['', '---', ''] + open(os.path.join(OUT, 'LORE.md')).read().split('\n')
    lines += ['', '---', ''] + open(os.path.join(OUT, 'DIALOGUE.md')).read().split('\n')
    table = []
    para = []

    def flush_table():
        nonlocal table
        if not table:
            return
        rows = [r for r in table if not re.match(r'^\|[-| ]+\|$', r)]
        data = []
        for r in rows:
            cells = [c.strip() for c in r.strip().strip('|').split('|')]
            data.append([Paragraph(md_inline(c), cell) for c in cells])
        cw = [16 * mm, W - 16 * mm] if len(data[0]) == 2 else [W * f for f in (0.2, 0.27, 0.33, 0.2)] if len(data[0]) == 4 else None
        t = Table(data, colWidths=cw, repeatRows=1)
        t.setStyle(TableStyle([('BACKGROUND', (0, 0), (-1, 0), colors.HexColor('#e9e2f2')), ('VALIGN', (0, 0), (-1, -1), 'TOP'),
                               ('GRID', (0, 0), (-1, -1), 0.3, colors.HexColor('#c9c0d6')), ('LEFTPADDING', (0, 0), (-1, -1), 4)]))
        story.append(t)
        story.append(Spacer(1, 4))
        table = []

    def flush_para():
        nonlocal para
        if para:
            story.append(Paragraph(md_inline(' '.join(para)), body))
            story.append(Spacer(1, 3))
            para = []

    for ln in lines:
        if ln.startswith('|'):
            flush_para(); table.append(ln); continue
        flush_table()
        if ln.startswith('# '):
            flush_para(); story.append(Paragraph(md_inline(ln[2:]), h1))
        elif ln.startswith('## '):
            flush_para(); story.append(Paragraph(md_inline(ln[3:]), h2))
        elif ln.startswith('### '):
            flush_para(); story.append(Paragraph(md_inline(ln[4:]), h3))
        elif ln.startswith('- ') or re.match(r'^\d+\. ', ln):
            flush_para(); story.append(Paragraph('• ' + md_inline(re.sub(r'^(- |\d+\. )', '', ln)), body))
        elif ln.strip() in ('', '---'):
            flush_para()
        else:
            para.append(ln.strip())
    flush_para(); flush_table()

    def add_img(p, title):
        story.append(PageBreak())
        im = Image.open(p)
        w = W
        h = im.height * w / im.width
        maxh = A4[1] - 34 * mm
        if h > maxh:
            h = maxh; w = im.width * h / im.height
        story.append(RLImage(p, width=w, height=h))

    story.append(PageBreak())
    story.append(Paragraph('Maps', h1))
    story.append(Paragraph('Each map rendered whole from the game itself. Numbers are footnoted under each image.', body))
    for name, title in map_list:
        add_img(os.path.join(OUT, 'maps', name + '.png'), title)
    story.append(PageBreak())
    story.append(Paragraph('Screens', h1))
    story.append(Paragraph('Every screen captured from the game running on the PC harness (the same code as the Core2), shown at 2x. '
                           'Numbers are footnoted under each image.', body))
    for sid, title in screen_list:
        add_img(os.path.join(OUT, 'screens', sid + '.png'), title)
    doc.build(story)
    return path


def main():
    if not os.path.exists(HOST):
        sys.exit('build the harness first: tools/host/build.sh')
    os.makedirs(os.path.join(OUT, 'screens'), exist_ok=True)
    os.makedirs(os.path.join(OUT, 'maps'), exist_ok=True)
    os.makedirs(os.path.join(ROOT, 'docs', 'screens'), exist_ok=True)
    for f in os.listdir(os.path.join(ROOT, 'docs', 'screens')):
        os.remove(os.path.join(ROOT, 'docs', 'screens', f))
    with tempfile.TemporaryDirectory() as tmp:
        screens = []
        for sid, title, script, notes in SCREENS:
            img, sc = run(script + ['shot ' + sid], sid, tmp)
            if sid in PUBLIC:
                img.resize((640, 480), Image.NEAREST).save(os.path.join(ROOT, 'docs', 'screens', sid[3:] + '.png'), optimize=True)
            im = annotate(img, notes, title, 2, lambda a, sc=sc: anchor(a, sc))
            im.save(os.path.join(OUT, 'screens', sid + '.png'), optimize=True)
            screens.append((sid, title))
            print('screen', sid)
        map_list = maps(tmp)
        print('maps done')
    print(write_pdf(screens, map_list))


if __name__ == '__main__':
    main()
