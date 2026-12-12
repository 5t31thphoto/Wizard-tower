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

### 1.3 The forest (64 x 30)

| ID | Expected behaviour |
|---|---|
| M3.1 | Four zones from east (entry) to west: the forest edge (open), the deep wood (behind a bramble wall), the crystal hollow (behind a crystal wall) and the barrow downs (behind dead wood and fallen stones; new in 0.5). |
| M3.2 | The walls open through research (The Briar Path, The Crystal Road, The Barrow Road at level 10), or the deep wood through the Fairy Ring quest. |
| M3.4 | Every zone deals its kinds of find out evenly over its spots (16 at the edge, 14 in each other zone), so every kind has at least two spots. Before 0.5 some kinds had none at all: fly agarics, apple trees, mandrakes and rimestone never appeared. |
| M3.3 | Every gatherable thing shows a twinkling sparkle above it while it's ready. |

### 1.4 The river (west road, 40 x 30; new in 0.6)

| ID | Expected behaviour |
|---|---|
| M4.1 | Walk off the west end of the village road (or tap its arrow) from level 4. Before that a toast says there's no call to go yet. Walk off the east edge to come back. |
| M4.2 | A river runs north to south. The far bank is the village's: its road, jetty, lamp and signpost. Water can't be walked; our jetty runs out over it. |
| M4.3 | **The ferry**: on most days (7 in 10) Wat the ferryman works from 8:00 to 17:30. He waits at the village jetty, takes one or two villagers aboard, poles out into the stream and away down or up the river, and comes back later. He never lands on this side. On his days off the boat is tied up empty. |
| M4.4 | Tap the boat to shout across: a line of his, or village gossip. Once a day he may throw a parcel over (apples, haws, a pumpkin, seeds, amber). |
| M4.5 | **Ambrose, the hermit of the ford**, stands by his cottage. Tap him: Barter, Any news?, Any work?. |
| M4.6 | **Barter**: three swaps a day, no gold. He wants common things and gives rarer ones, better as your level rises. Each swap once a day. |
| M4.7 | **News**: one rumour a day, drawn from the game: the next boss night and what it is, a find you're short of and where it grows, a visitor who'll be coming and what they'll want (added to the grimoire), sightings in the fen, and from level 17 how to open the portal. Otherwise village gossip. |
| M4.8 | **Work**: an errand (2-5 of a material, or 1-2 of a brew you know, in 3-5 days) for gold and renown. It shows in the journal's Quests tab and lapses if late. One a day. |
| M4.9 | From level 12 his first errand is the fen: two Lych Lanterns to light the causeway. Handing them over opens the east road. |
| M4.10 | River finds (seven spots): white willow (bark), watermint, mussel beds (river pearls, slow), the kingfisher bank (feathers). |

### 1.5 The fen (east road, 48 x 30; new in 0.6)

| ID | Expected behaviour |
|---|---|
| M5.1 | Walk off the east end of the village road once the Hermit has opened it. Walk off the west edge to come back. |
| M5.2 | Causeways wind over the bog to the drowned church at the east end; pools are water. Every walkable tile is reachable from the road. |
| M5.3 | **Fighting by day**: health and mana bars show at the top, spells and quick potions at the bottom (and Bag). The wizard bolts the nearest creature in reach, or the one you tap. Spells work as at night. |
| M5.4 | About twelve creatures live there each day, each keeping near its own spot. They notice you within about 5 tiles (and call to their neighbours), chase you, and give up if you run far enough, healing a little. Beaten ones stay beaten until the next day. |
| M5.5 | Mostly safe: they are a tier or two below the night's at your level and hit softer. If the wizard falls he wakes at the west edge an hour later with most of his health. Nothing is lost. |
| M5.6 | Drops: the creature's usual drop at 1.5x the chance, plus wisp-light (likely from wisps) and sometimes bell bronze. Fen finds: sundew, bog myrtle, bog iron. |

### 1.6 The Mid-Realm (through the portal; new in 0.6)

| ID | Expected behaviour |
|---|---|
| M6.1 | **Opening it**: the portal asks for renown level 20, then for all six great creatures beaten at least once (at night or in the realm; older saves are credited for boss nights already behind them), then for a Black Mirror. With all three, tapping it offers the Opening Night (it takes the mirror). |
| M6.2 | **The Opening Night**: seven waves, all six great creatures (one in each wave from the second), and only a few seconds between waves. Hold the keep and the portal opens for good (+150 renown). Lose and the mirror is gone; try again with another. |
| M6.3 | **A trip**: tap the portal (once a day), choose where to begin: depth 1 or any waystone you've reached (6, 11, 16...). Inside, the clock stands still: no customers, nothing brews. |
| M6.4 | Each depth is a new map: two-wide paths and chambers through the void, an arch (the way down) at the far end, two or three caches, and night creatures. Depth bands change the floor and light every five depths. |
| M6.5 | Creatures: more and older the deeper you go (6 + depth, up to 24; tiers rising every four depths), with more health and harder hits. Every fifth depth a guardian (the great creatures in turn) holds the way down; it's sealed until the guardian falls. |
| M6.6 | Loot: gold, the creature's drop at 1.5x, nightglass (often), and from guardians a Heart of Night. Caches give 2-4 rare things (nightglass, amethyst, moonstone, watching eyes, pinions, horns, elf-shot, and deeper star-iron, draconite, rarely a Heart of Night) and gold. |
| M6.7 | **Portal out** (top right) at any time: back to the grounds by the portal with everything, and a summary. |
| M6.8 | **Falling**: thrown out through the portal. Half of everything found that trip (rounded up) and half its gold are taken. The six most valuable kinds wait in a **glimmer** at that depth. Reach that depth again and touch the glimmer to take it all back. Fall again before then and it's gone. The summary shows what you kept. |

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
| D1.4 | A used find shows a stump or a sprout and regrows: 2 days for most, 3 for chopping and mandrake, 6 for a fallen star. Tapping it before then says how many days are left. |
| D1.5 | Deeper zones hold rarer things: belladonna, boletes and mandrake, then crystals, moonstone and rimestone, then the barrow downs (earthstar, scarlet elf cup, wolfsbane, black hellebore, yew, elf-shot, and fallen stars with star-iron and sometimes draconite). |

### D2. The garden

| ID | Expected behaviour |
|---|---|
| D2.1 | Tap an empty plot to plant: a panel shows your seeds with their days to grow. |
| D2.2 | A planted plot shows a "water" bubble until it's watered that day. Tap it to water (3 min); the soil darkens. |
| D2.3 | The well waters every plot that needs it (10 min). Rain waters everything for the day. |
| D2.4 | A watered crop grows one day each dawn; a dry one doesn't. |
| D2.5 | Ripe crops shine. Tap to harvest the yield (with a chance of +1) and sometimes a seed back. |
| D2.6 | The greenhouse gives 1 to 3 seedlings once a day. Better seeds come with higher renown. |
| D2.7 | The market stall sells seeds and basic materials for gold, with more stock as renown grows: 25 goods over two pages, including inkcaps and fly agarics (level 1-2), dreaming boletes (3), St John's wort (4), mandrake (5), and the barrow seeds, earthstars and elf cups (10-11). |
| D2.8 | **Spawn logs** (new in 0.5; The Spawn Logs, level 3): three logs in a row south of the garden. Tap a bare log and pick a mushroom from the bag (fly agaric, inkcap, foxfire, dreaming bolete, earthstar, scarlet elf cup); it uses one. The log then fruits every 2-3 days for good: a sprout while growing, the mushroom and a sparkle when ready. Tap a ready log to pick 2-3 (one more with the Mushroom Cellar). Tapping a growing log shows how long it has left and lets you start it again with something else. The Mushroom Cellar (level 9) adds three more logs. |
| D2.9 | Two new crops: wolfsbane (4 days) and black hellebore (5 days). Their seed comes from the barrow finds, the market and (once the barrow road is open) the greenhouse. |

### D3. The cauldron

| ID | Expected behaviour |
|---|---|
| D3.1 | The Recipes tab lists known recipes with have/need counts (green or red) and brew time. Brew is enabled only when you have everything. |
| D3.2 | Brewing runs on the clock. The cauldron bubbles, and shows the result in a bubble when it's ready (with a toast). Tap to collect. |
| D3.3 | Tapping a cauldron that is still brewing says how many minutes are left. |
| D3.4 | The Experiment tab: put 2 or 3 ingredients in and press Mix. The right set teaches its recipe (+5 renown) and brews it. The wrong set makes Murky Sludge. A recipe more than one level above you fizzles. |
| D3.5 | 4 recipes are known at the start (Vulnerary Balm, Smudge Lantern, Blackthorn Snare, Rowan Palisade). Each renown level teaches one more. Quests teach some. 33 recipes in all (11 new in 0.5, from Oak-Gall Ink at level 7 to The Red Stone at level 20). |
| D3.8 | A failed brew still teaches: if anything in the pot belongs in a brew you've heard of (and could make now), it's marked in the grimoire and a toast names the best lead ("Belladonna goes in Dwale.", "Partly right for Dwale.", "Too much in the pot for Dwale."). In the grimoire an unknown brew shows one box per ingredient: "?" until a failed brew shows it, then the ingredient's picture. Brews more than a level above you say "beyond me yet". The notes for the brews name or plainly describe what goes in them. |
| D3.9 | The Athanor (level 14) makes every brew give one more. |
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
| D4.14 | Visitor tiers: 0-5 arrive every two levels up to level 10, then tier 6 at level 12 and tier 7 at level 16 (new in 0.5: 19 new visitors and 4 new quests). The Great Work (The Red Bird) is offered from level 19. |
| D4.13 | Shelves: tap one to stock it from the bag (up to 6 of one thing), or take the stock back. Each shelf shows what's on it, or "empty". |

### D5. Research (the bookcase)

| ID | Expected behaviour |
|---|---|
| D5.1 | 25 studies, each costing gold plus an item. Some need a renown level or an earlier study, and locked ones say why. Three to a page: what you can study now first, then what's locked, then what's done. |
| D5.2 | Studying applies at once: more plots, shelves or spawn logs appear, spells unlock, the forest walls open, lanterns go up. |
| D5.3 | New in 0.5: The Spawn Logs (3), The Walled Garden (8: three more plots), The Mushroom Cellar (9), The Barrow Road (10), The Wardwright's Art (12: defences to level 4), The Ossuary (13: night drops twice as often), The Athanor (14), The Curtain Wall (15: +150 keep) and The Star-Glass (17: +60 mana, spells cost a third less). |
| D5.5 | New in 0.6: Halcyon Days (6: visitors wait 40% longer), The Bog-Iron Forge (13: traps hit a third harder), The Sanctus Bell (14: the door lamp hits 2.5x harder, further and faster), The Nightglass Lens (21: more from realm creatures and caches) and Heart of the Night (24: +50 health and +40 mana everywhere). |
| D5.4 | From level 12, three studies you can keep taking, each rank dearer than the last (up to rank 20): Refine the Wand (+2 bolt damage a rank), Thicken the Walls (+25 keep a rank) and Spread Your Name (+4% on everything sold a rank). The bookcase never runs out. |

### D6. The rest

| ID | Expected behaviour |
|---|---|
| D6.1 | The bed after noon offers "Rest until nightfall?". Before noon it says it's too early. |
| D6.2 | The journal has four tabs: Quests (with counts and days left, plus totals), Grimoire (everything you've gathered, brewed, been asked for or read of in a known recipe, each with the wizard's plain-words note and its ingredients if known; the bag's Notes button opens an item's page), Folk (portraits of everyone met; tap one for their name and greeting) and Night (creatures seen, with notes and drops). |
| D6.3 | Renown levels at 40, 120, 240, 400 and so on, up to level 30 (was 20). Each level brings a toast and a new recipe while there are any left. Stranger visitors come every second level to 10, then at 12 and 16; stronger nights to level 11. |

## 3. The night loop (tower defense)

The night is a tower defense. Creatures come out of the gates in waves and follow the shortest
route to the keep door. The red dots show that route while you build. Anything that reaches the
door gets in and costs the keep health. Lose all of it and the keep is breached.

| ID | Expected behaviour |
|---|---|
| N1 | At 19:00 the wizard is moved to the keep door and the night begins. A banner reads "Night N falls" ("...something big stirs" on a boss night). |
| N2 | **Build phase** before each wave: a countdown (45 s before the first wave, 20 s between waves). The preview shows the next wave's creature types and counts, and +BOSS on boss waves. **Send now** starts it at once and pays a bonus of essence (1 per 3 seconds skipped). |
| N3 | **Essence** (purple crystal, top bar) pays for building. You start with 30 + 6 per level + 4 per night survived (up to 10), and earn more from every creature beaten (1 + its tier, 30 for a boss) and each wave cleared (8 + 2 per wave). |
| N4 | **The build bar** (bottom) has eight defences. Each button shows "free" plus a count if you have the matching charm in your bag (brewed by day), otherwise its essence cost (red if you can't afford it), or "LvN" if it is still locked. |
| N5 | Tap a defence button, then a **green tile**. Towers go beside the route (within 4 tiles of it) and traps and barricades go on it; the green tiles show exactly where. A wrong tile gives a toast with the reason. You keep placing the same kind until you tap Done (or C) or run out. |
| N6 | **Defences** (level 1; upgrades add +60% damage per level, +10 reach for towers, and fire 15% faster). Wave and boss sizes are in N9. |
| | **Blackthorn Snare** (trap, 10): roots and scratches whatever steps by. |
| | **Kenaz Rune** (trap, 25, Lv2): bursts for area damage. |
| | **Hermetic Ward** (tower, 30): bolts the creature closest to the door. |
| | **Rime Shard** (tower, 30, Lv3): slows everything in reach. |
| | **Rowan Palisade** (block, 15): blocks the route, so creatures path round it if they can and smash through if they can't. It shows a health bar and is rebuilt each morning. |
| | **Puffball Censer** (tower, 35, Lv2): poisons a group. |
| | **Lych Lantern** (tower, 45, Lv11; new): flares every 4 s when anything is near, freezing everything in reach (not bosses) for about a second, more at higher levels. |
| | **Barrow Sentinel** (tower, 55, Lv13; new): long reach (120), heavy shots (40) at the toughest creature in range, slow to reload. |
| N7 | **Tap a placed defence** for its panel (it opens at the top or bottom, whichever keeps the defence in view): stats, the reach ring, Upgrade (essence at night, gold by day, up to level 3, or 4 with The Wardwright's Art) and Remove. At night Remove refunds half the essence spent; by day it gives the charm back. |
| N8 | **Defences stay** from night to night, so your layout grows over the days. |
| N9 | **Waves**: 3 waves on night 1, up to 7 later. Each wave has two kinds of creature, 5 + 2 per wave + 1 per night (max 22, rising to 34 after night 20). A boss comes on every 5th night, in the last wave: the six in order, then round again. Creature health grows 7% a night, and 17% a night after night 20. |
| N9b | **Tier 5 creatures** (from level 11; new): Redcap (fast, drops elf cups), Will-o'-the-Wisp (flies, drops foxfire), Barrow Wight (walks through barricades, drops elf-shot), Barrow Troll (armoured, sometimes drops draconite). |
| N10 | **Creature tricks**: pickpurses steal gold at the door and run for the road (catch them to get it back), flyers ignore the route, ghosts pass barricades, splitters split, healers heal, summoners call bats, armour halves trap damage, the Salamander and Hooded Saboteur put traps out of action for 6 s, the Rime Golem and Frostmother freeze nearby defences, the Mossback Colossus regrows and sheds briars, and the Watcher's gaze blinds a defence and burns the wizard. |
| N11 | **The wizard**: walks where you tap and auto-bolts the nearest creature (tap one to focus it). He blocks up to 3 melee creatures, which stop to fight him. Ranged creatures shoot him in passing. He regains health when nothing is near. At 0 health he is down for 6 s and then gets up at the door. |
| N12 | **Spells** (bottom bar in Spells mode): Salamander Fire (tap a spot), Boreas' Breath (at once, around you), Jove's Lightning (tap near a creature) and Familiar (at once, a black cat fights with you). Each costs mana, shown as the number on its button, and has a cooldown, shown as a dark sweep over the button. Quick potions sit to the right. |
| N13 | **Speed**: x1/x2 button (top right). |
| N14 | **Loot**: creatures drop gold and items, which fly to the wizard when he's near. Anything left is swept up at dawn. |
| N15 | **The door**: a creature that reaches it is gone and the keep loses health (a red burst and a number). The door lamp also throws a weak spark at anything close. |
| N16 | **Dawn**: after the last wave, or a breach, the summary shows "The keep held!" or "...breached", creatures beaten, gold gathered or lost, and the spoils. "Good morning" goes to the shop at 06:00 the next day. A breach costs a quarter of your gold. |
| N17 | Survived nights give renown (8 + 2 per night). Each creature beaten gives 1 renown, and a boss gives a lot. |

A new recipe set came with the places: Willow-Bark Draught (4), Halcyon Charm (5) and Ros Solis (12).

## 4. Known limits in this checkpoint

- Characters are single frames (they bob as they walk); there are no walk cycles.
- Sound is simple tones.
- Balance has been checked by the bot and by `tools/host/night_balance`, not by a person. With a
  well-built keep (a defence for most levels, upgraded) ordinary nights after level 16 are held
  comfortably and the boss nights are the hard ones. Tune with night_balance after playing.
- No hardware run on my side: the Core2 build is verified by CI only.

## 5. How this was checked

`tools/host/soak.cpp` runs the real game code with no screen:

1. It taps every tile of all three maps and checks that the walk always finishes and the wizard
   never ends up inside anything.
2. It walks to and uses every interactive object (85 with every zone and all six logs), checking every panel closes.
3. It runs three idle nights (1, 5 and 10), each of which must end on its own.
4. A bot plays 20 days and nights. It serves, brews, plants, studies, builds and upgrades
   defences, sends waves early, casts and makes random taps. It checks every frame that the
   wizard is never inside anything solid, that no visitor or creature is stuck, and that every
   night ends.

All of it runs under AddressSanitizer and UndefinedBehaviorSanitizer. `SOAK_LEVEL=14 soak 14 11 x`
starts the bot at level 14 with the bookcase studied, for the late game.

`tools/host/reach_check.cpp` works out, level by level, everything the player can get hold of
(forest zones they can open, crops, spawn logs, the market, the night's ordinary creatures, and
anything brewable from those) and checks every visitor's request, every quest and every bookcase
study against the level where it first comes up. Boss drops don't count. It exits with an error if
anything can't be had within two levels of being asked for.

The soak also walks every tile and uses every object of the river, the fen (levels 12 and 18) and
seven Mid-Realm depths (1 to 41), then fights there for 90 seconds each.

`tools/host/night_balance.cpp` plays one night at each stage with a scripted keep and reports
whether it held (`heavy` for a player who built everything).

`tools/host/dialogue_check.cpp` checks every conversation, quest, grimoire note, failed-brew clue and
bookcase description fits its box.
