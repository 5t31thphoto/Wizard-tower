# Wizard's Keep: dev review (internal)

Checkpoint 0.4 (2026-12-06). This document describes what is built and how each part is expected to behave,
so it can be graded and given directed feedback. The numbered markers on the map and screen
images (`docs/dev/maps`, `docs/dev/screens`, and the PDF) refer to the footnotes printed under
each image.

Each expectation has an ID (for example D3.2). Quote the ID in feedback.

---

## 0. Controls and conventions

| ID | Expected behaviour |
|---|---|
| C1 | Tapping open ground walks the wizard there. A gold ring marks the spot. |
| C2 | Tapping a blocked spot (a tree, a building, a wall) walks the wizard to the nearest reachable point next to it. He never walks into or through anything solid. |
| C3 | Tapping an interactive thing walks the wizard next to it, then uses it (see D-sections). |
| C4 | Tapping a person shows their name. Tapping someone waiting at the counter starts the conversation. |
| C5 | A short tap counts as a tap; a drag does not. |
| C6 | Hardware buttons by day: A = Bag, B = Journal, C = close the open panel. |
| C7 | Hardware buttons by night: A = switch the bottom bar (build or spells), B = speed x1/x2, C = cancel placing, an armed spell, or a panel. |
| C8 | The day clock stops while any panel or conversation is open. The night also pauses while a defence's panel is open. |
| C9 | Every panel has a close box (top right) or a Close/Goodbye button, and C closes it. No panel can trap you. |
| C0 | At power-on the splash (the keep at dusk) shows at once with "Reading the SD card..." while the pictures load from `/wizkeep/sprites.z`. With no card or the wrong file, the splash stays up and says what to do. |
| C10 | The game saves itself each morning, after research, and every 45 seconds by day. The title offers Continue (your saved day) or New game, which asks for confirmation. |

## 1. Places (see the map images)

### 1.1 The grounds (40 x 30 tiles)

The keep stands in a clearing at the edge of the forest. Trees close in on every side.

| ID | Expected behaviour |
|---|---|
| M1.1 | The tower door leads into the shop. |
| M1.2 | The village road runs west to east along the bottom. Visitors arrive from the west along it. |
| M1.3 | The forest trail leaves west past the old portal; walking off the left end goes to the forest. |
| M1.4 | The garden (3 plots at first, up to 12) lies to the right of the tower with the well beside it. |
| M1.5 | The greenhouse sits at the clearing's west side, and the market stall by the road. |
| M1.6 | At night three gates open: the portal (NW), the road west, and from night 3 the road east. |
| M1.7 | Lantern posts and the door lamp glow at dusk and at night. |

### 1.2 The shop (inside the tower, 20 x 15)

| ID | Expected behaviour |
|---|---|
| M2.1 | The counter is where customers queue. The wizard serves from behind it. |
| M2.2 | Shelves: 3 at first, 5 then 6 with research or a quest. |
| M2.3 | The cauldron (alchemy station) top right. |
| M2.4 | The bookcase top left (research). |
| M2.5 | The bed bottom left. |
| M2.6 | The door at the bottom middle back out to the grounds. |

### 1.3 The forest (48 x 30)

| ID | Expected behaviour |
|---|---|
| M3.1 | Three zones from east (entry) to west: the near wood (open), the deep wood (behind a bramble wall), and the crystal hollow (behind a crystal wall). |
| M3.2 | The walls open through research, or the deep wood through the Fairy Ring quest. |
| M3.3 | Every gatherable thing shows a twinkling sparkle above it while it's ready. |

## 2. The day loop

The day runs from 06:00 to 19:00 (half a second per game minute), so a full day is about
6.5 minutes of play. The sky warms at dawn and reddens from 16:30. At 18:00 a bell warns that
night is coming.

### D1. Gathering (forest)

| ID | Expected behaviour |
|---|---|
| D1.1 | Tap a sparkling find: the wizard walks over and works it, with a progress bar over his head. |
| D1.2 | Gathering takes 10 game minutes; chopping (trees) takes 20. |
| D1.3 | Items go to the bag with a toast for each. Some finds give a bonus item. |
| D1.4 | A used find shows a stump or a sprout and regrows in 2 days (3 for chopping). Tapping it before then says how many days are left. |
| D1.5 | Deeper zones hold rarer things: night berries and violet caps, then crystals, moonstone and frost. |

### D2. The garden

| ID | Expected behaviour |
|---|---|
| D2.1 | Tap an empty plot to plant: a panel shows your seeds with their days to grow. |
| D2.2 | A planted plot shows a "water" bubble until it's watered that day. Tap it to water (3 min); the soil darkens. |
| D2.3 | The well waters every plot that needs it (10 min). Rain waters everything for the day. |
| D2.4 | A watered crop grows one day each dawn; a dry one doesn't. |
| D2.5 | Ripe crops shine. Tap to harvest the yield (with a chance of +1) and sometimes a seed back. |
| D2.6 | The greenhouse gives 1 to 3 seedlings once a day. Better seeds come with higher renown. |
| D2.7 | The market stall sells seeds and basic materials for gold, with more stock as renown grows. |

### D3. The cauldron

| ID | Expected behaviour |
|---|---|
| D3.1 | The Recipes tab lists known recipes with have/need counts (green or red) and brew time. Brew is enabled only when you have everything. |
| D3.2 | Brewing runs on the clock. The cauldron bubbles, and shows the result in a bubble when it's ready (with a toast). Tap to collect. |
| D3.3 | Tapping a cauldron that is still brewing says how many minutes are left. |
| D3.4 | The Experiment tab: put 2 or 3 ingredients in and press Mix. The right set teaches its recipe (+5 renown) and brews it. The wrong set makes Murky Sludge. A recipe more than one level above you fizzles. |
| D3.5 | 4 recipes are known at the start (Vulnerary Balm, Smudge Lantern, Blackthorn Snare, Rowan Palisade). Each renown level teaches one more. Quests teach some. |
| D3.6 | Brews left at night finish overnight. |
| D3.7 | The Twin Retort (research or Gearleaf's quest) halves brew times. |

### D4. The shop and its visitors

| ID | Expected behaviour |
|---|---|
| D4.1 | Visitors arrive 07:30 to 18:00 along the road, walk up to the tower and go inside. A bell rings when someone arrives. |
| D4.2 | Buyers browse a stocked shelf (taking one item), then queue at the counter. |
| D4.3 | Requesters and quest givers go straight to the counter. |
| D4.4 | One customer at a time stands at the counter; the rest wait behind. |
| D4.5 | Someone waiting shows a bubble: the item they want, "?" (a buyer who found nothing), "!" (a quest) or "*" (a special). A patience bar sits under their feet. |
| D4.6 | If you're outside when someone starts waiting, a toast says so. |
| D4.7 | When patience runs out they leave unhappy, putting back anything they took. |
| D4.8 | Buyer conversation: Sell (full price), Haggle (half the time they pay 1.5x, otherwise they put it back and leave), or Not for sale. |
| D4.9 | Request conversation: Give N, enabled only if you have enough, or Sorry. |
| D4.10 | Quest conversation (first visit): the offer, Accept or Decline. On return visits: Hand over (when you have the items) or Not yet. Quests show in the journal with days left, and fail after their deadline. |
| D4.11 | Specials: Hopwick sells 5 rare seeds for 30g every 4th day, the courier brings a warning letter before night 4, and the Lantern Keeper lights the grounds for 80g. |
| D4.12 | Serving earns gold and renown. Stranger visitors (higher tiers) pay and give more. |
| D4.13 | Shelves: tap one to stock it from the bag (up to 6 of one thing), or take the stock back. Each shelf shows what's on it, or "empty". |

### D5. Research (the bookcase)

| ID | Expected behaviour |
|---|---|
| D5.1 | 13 topics, each costing gold plus an item. Some need a renown level or an earlier topic, and locked topics say why. |
| D5.2 | Studying applies at once: more plots or shelves appear, spells unlock, the forest walls open, lanterns go up. |

### D6. The rest

| ID | Expected behaviour |
|---|---|
| D6.1 | The bed after noon offers "Rest until nightfall?". Before noon it says it's too early. |
| D6.2 | The journal has four tabs: Quests (with counts and days left, plus totals), Grimoire (everything you've gathered, brewed, been asked for or read of in a known recipe, each with the wizard's plain-words note and its ingredients if known; the bag's Notes button opens an item's page), Folk (portraits of everyone met; tap one for their name and greeting) and Night (creatures seen, with notes and drops). |
| D6.3 | Renown levels at 40, 120, 240, 400 and so on. Each level brings a toast and a new recipe. Every second level brings stranger visitors and stronger nights. |

## 3. The night loop (tower defense)

The night is a tower defense. Creatures come out of the gates in waves and follow the shortest
route to the keep door. The red dots show that route while you build. Anything that reaches the
door gets in and costs the keep health. Lose all of it and the keep is breached.

| ID | Expected behaviour |
|---|---|
| N1 | At 19:00 the wizard is moved to the keep door and the night begins. A banner reads "Night N falls" ("...something big stirs" on a boss night). |
| N2 | **Build phase** before each wave: a countdown (45 s before the first wave, 20 s between waves). The preview shows the next wave's creature types and counts, and +BOSS on boss waves. **Send now** starts it at once and pays a bonus of essence (1 per 3 seconds skipped). |
| N3 | **Essence** (purple crystal, top bar) pays for building. You start with 30 + 6 per level + 4 per night survived (up to 10), and earn more from every creature beaten (1 + its tier, 30 for a boss) and each wave cleared (8 + 2 per wave). |
| N4 | **The build bar** (bottom) has six defences. Each button shows "free" plus a count if you have the matching charm in your bag (brewed by day), otherwise its essence cost (red if you can't afford it), or "LvN" if it is still locked. |
| N5 | Tap a defence button, then a **green tile**. Towers go beside the route (within 4 tiles of it) and traps and barricades go on it; the green tiles show exactly where. A wrong tile gives a toast with the reason. You keep placing the same kind until you tap Done (or C) or run out. |
| N6 | **Defences** (level 1; upgrades add +60% damage per level, +10 reach for towers, and fire 15% faster). Wave and boss sizes are in N9. |
| | **Blackthorn Snare** (trap, 10): roots and scratches whatever steps by. |
| | **Kenaz Rune** (trap, 25, Lv2): bursts for area damage. |
| | **Hermetic Ward** (tower, 30): bolts the creature closest to the door. |
| | **Rime Shard** (tower, 30, Lv3): slows everything in reach. |
| | **Rowan Palisade** (block, 15): blocks the route, so creatures path round it if they can and smash through if they can't. It shows a health bar and is rebuilt each morning. |
| | **Puffball Censer** (tower, 35, Lv2): poisons a group. |
| N7 | **Tap a placed defence** for its panel (it opens at the top or bottom, whichever keeps the defence in view): stats, the reach ring, Upgrade (essence at night, gold by day, up to level 3) and Remove. At night Remove refunds half the essence spent; by day it gives the charm back. |
| N8 | **Defences stay** from night to night, so your layout grows over the days. |
| N9 | **Waves**: 3 waves on night 1, up to 7 later. Each wave has two kinds of creature, 5 + 2 per wave + 1 per night (max 22). A boss comes on every 5th night, in the last wave. |
| N10 | **Creature tricks**: pickpurses steal gold at the door and run for the road (catch them to get it back), flyers ignore the route, ghosts pass barricades, splitters split, healers heal, summoners call bats, armour halves trap damage, the Salamander and Hooded Saboteur put traps out of action for 6 s, the Rime Golem and Frostmother freeze nearby defences, the Mossback Colossus regrows and sheds briars, and the Watcher's gaze blinds a defence and burns the wizard. |
| N11 | **The wizard**: walks where you tap and auto-bolts the nearest creature (tap one to focus it). He blocks up to 3 melee creatures, which stop to fight him. Ranged creatures shoot him in passing. He regains health when nothing is near. At 0 health he is down for 6 s and then gets up at the door. |
| N12 | **Spells** (bottom bar in Spells mode): Salamander Fire (tap a spot), Boreas' Breath (at once, around you), Jove's Lightning (tap near a creature) and Familiar (at once, a black cat fights with you). Each costs mana, shown as the number on its button, and has a cooldown, shown as a dark sweep over the button. Quick potions sit to the right. |
| N13 | **Speed**: x1/x2 button (top right). |
| N14 | **Loot**: creatures drop gold and items, which fly to the wizard when he's near. Anything left is swept up at dawn. |
| N15 | **The door**: a creature that reaches it is gone and the keep loses health (a red burst and a number). The door lamp also throws a weak spark at anything close. |
| N16 | **Dawn**: after the last wave, or a breach, the summary shows "The keep held!" or "...breached", creatures beaten, gold gathered or lost, and the spoils. "Good morning" goes to the shop at 06:00 the next day. A breach costs a quarter of your gold. |
| N17 | Survived nights give renown (8 + 2 per night). Each creature beaten gives 1 renown, and a boss gives a lot. |

## 4. Known limits in this checkpoint

- Characters are single frames (they bob as they walk); there are no walk cycles.
- Sound is simple tones.
- Balance has been checked by the bot over 20 days, not by a person. The night difficulty curve
  needs a human pass (see the soak report).
- No hardware run on my side: the Core2 build is verified by CI only.

## 5. How this was checked

`tools/host/soak.cpp` runs the real game code with no screen:

1. It taps every tile of all three maps and checks that the walk always finishes and the wizard
   never ends up inside anything.
2. It walks to and uses every interactive object (123), checking every panel closes.
3. It runs three idle nights (1, 5 and 10), each of which must end on its own.
4. A bot plays 20 days and nights. It serves, brews, plants, studies, builds and upgrades
   defences, sends waves early, casts and makes random taps. It checks every frame that the
   wizard is never inside anything solid, that no visitor or creature is stuck, and that every
   night ends.

All of it runs under AddressSanitizer and UndefinedBehaviorSanitizer.
