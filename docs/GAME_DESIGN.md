# Wizard's Keep: design

## The loop

The day is for building up, and the night tests it.

| Day (06:00 to 19:00) | Night |
|---|---|
| Gather in the forest (three zones) | Tower defense: build between waves (45 s, then 20 s), waves follow the route to the door |
| Garden: plant, water, harvest; greenhouse seedlings; market stall | Essence buys and upgrades defences; charms brewed by day build them free |
| Cauldron: brew known recipes, experiment for new ones | The wizard: auto-bolt, blocks up to 3, spells, quick potions |
| Shop: stock shelves, serve customers, haggle | Thieves, flyers, ghosts, splitters, healers, summoners |
| Quests and special visitors | Spoils and renown at dawn; a breach costs a quarter of your gold |
| Research at the bookcase | |

## Progression

Renown sets the level. Thresholds are 40, 120, 240, 400 and so on (20 x (L-1) x L).

- Each level teaches a recipe.
- The visitor tier is level / 2, up to 5. Visitors lean toward the strangest tier you have
  reached, so the cast drifts further from ordinary as you grow:
  - tier 0: village folk
  - tier 5: dragons and things from beyond
- The creature tier also rises with level and with the nights you have survived. Enemy health
  grows by 6% a night.

## The cast

There are about 80 visitors, each with their own lines. They come in four kinds:

- **Buyers** take something from a shelf and pay at the counter.
- **Requests** ask for a specific item.
- **Quest givers** offer a task with a deadline and a reward: a recipe, more plots, a spell,
  stronger walls, or zones opened.
- **Specials**:
  - Hopwick the rabbit seed merchant (every 4th day)
  - the shadow courier's warning letter
  - the Lantern Keeper

## The night

A tower defense. Creatures follow a flow field (shortest path to the keep door). Palisades cost
extra on that field, so creatures go around when they can and smash through when they can't.
Ghosts ignore barricades, flyers go straight, and saboteurs and ember elementals jam traps they
cross. The route (red dots) is shown while building. Towers must stand within 4 tiles of it and
traps must lie on it.

Defences (level 1 to 3) stay from night to night, so the layout grows with the days. Essence comes
from the night itself (a starting amount by level and nights survived), from kills, from cleared
waves, and as a bonus for sending a wave early.

There are six bosses, one every fifth night:

1. Grumbelly the Ogre
2. Mossback Colossus
3. Stonegrim
4. Vorthax
5. The Watcher Beyond
6. Frostmother

Full expected behaviour, for review: `docs/dev/DEV_REVIEW.md`.
