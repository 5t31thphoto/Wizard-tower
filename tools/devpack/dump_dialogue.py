#!/usr/bin/env python3
"""Writes docs/dev/DIALOGUE.md: every visitor's lines and every quest's text, straight from
src/game/data.cpp, so the writing can be reviewed (and marked up) in one place."""
import os, re

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
src = open(os.path.join(ROOT, 'src', 'game', 'data.cpp')).read()
TIERS = ['the village', 'travellers and forest folk', 'the uncanny', 'the strange', 'the otherworldly', 'from beyond (and the barrow road)',
         'the downs\' own people (level 12)', 'the masters (level 16)']
KIND = {'VK_BUYER': 'buyer', 'VK_REQUEST': 'request', 'VK_QUEST': 'quest giver', 'VK_SPECIAL': 'special'}
items = {}
for m in re.finditer(r'\{"([^"]+)", I\((\w+)\), CAT_\w+', src):
    pass
names = re.findall(r'^\s*\{"([^"]*)", (?:0|I\(\w+\)), CAT_\w+', src, re.M)
enum = re.findall(r'(IT_\w+)', open(os.path.join(ROOT, 'src', 'game', 'data.h')).read().split('enum ItemId')[1].split('};')[0])
item_name = {e: n for e, n in zip(enum, names)}
item_name['IT_NONE'] = 'anything'

out = ['# Dialogue (internal review)', '',
       'Every line a visitor can say, from `src/game/data.cpp`. Regenerate with `python3 tools/devpack/dump_dialogue.py`.', '',
       'Each visitor: **hello** is said on arrival at the counter; **ask** follows it for requests; '
       '**thanks** / **sorry** close the conversation.', '']
tier = -1
for m in re.finditer(r'V\("((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)", \w+, (\d), (VK_\w+), (IT_\w+), (\d+), (\d+), '
                     r'"((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)", "((?:[^"\\]|\\.)*)", (\d+)\)', src):
    name, title, t, kind, want, n, pay, hello, ask, thanks, sorry, quest = m.groups()
    t = int(t)
    if t != tier:
        tier = t
        out += ['', f'## Tier {t}: {TIERS[t]}', '']
    what = ''
    if kind == 'VK_REQUEST': what = f' wants {n} x {item_name.get(want, want)}'
    elif kind == 'VK_BUYER': what = f' (favourite: {item_name.get(want, want)})'
    elif kind in ('VK_QUEST', 'VK_SPECIAL'): what = f' (quest {quest})'
    out.append(f'**{name}**, {title}: {KIND[kind]}{what}')
    out.append('')
    for label, line in (('hello', hello), ('ask', ask), ('thanks', thanks), ('sorry', sorry)):
        if line:
            out.append(f'- {label}: "{line}"')
    out.append('')
out += ['', '## Quests', '']
for i, m in enumerate(re.finditer(r'\{"([^"]*)", "((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)", (IT_\w+), (\d+), (\d+), (QR_\w+)', src)):
    title, offer, done, item, count, days, reward = m.groups()
    if not title:
        continue
    out.append(f'**{i}. {title}**: bring {count} x {item_name.get(item, item)} within {days} days ({reward})')
    out.append('')
    out.append(f'- offer: "{offer}"')
    if done: out.append(f'- done: "{done}"')
    out.append('')
open(os.path.join(ROOT, 'docs', 'dev', 'DIALOGUE.md'), 'w').write('\n'.join(out).replace("\\'", "'") + '\n')
print('docs/dev/DIALOGUE.md')
