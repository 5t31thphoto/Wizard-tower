#include "data.h"

#define I(n) SPR_I_##n
// What a wizard keeps on his shelves. The voice of every description is the shop's own label:
// short, practical, with the old lore in it. (The bag shows about 80 characters.)
const ItemDef ITEMS[IT_COUNT] = {
  {"nothing", 0, CAT_MAT, 0, ""},
  // ---- gathered and grown ----
  {"Rowan Twigs", I(ROWAN), CAT_MAT, 1, "Rowan and red thread keep a witch from the door. Or so the witches say."},
  {"Oak Heartwood", I(OAK), CAT_MAT, 3, "The middle of an old oak. Doors made of it don't open for strangers."},
  {"Vervain", I(VERVAIN), CAT_MAT, 2, "The herb of grace. Calms, heals, wards. Druids cut it with the moon dark."},
  {"Fly Agaric", I(FLY_AGARIC), CAT_MAT, 2, "Red, white-spotted, rude. Never eaten. Frequently useful."},
  {"Inkcap", I(INKCAP), CAT_MAT, 2, "Melts to black ink overnight. Scribes buy the ink. Witches, the rest."},
  {"Foxfire", I(FOXFIRE), CAT_MAT, 6, "Rot that glows in the dark. Miners follow it. Sensible people don't."},
  {"Dreaming Bolete", I(BOLETE), CAT_MAT, 5, "Under a pillow, it brings dreams of whoever put it there."},
  {"Hawthorn Haws", I(HAWTHORN), CAT_MAT, 2, "From the fairy thorn. Good for the heart. Ask before you pick."},
  {"Belladonna", I(BELLADONNA), CAT_MAT, 5, "Fair lady. Three berries make a sleeping draught. Five, a funeral."},
  {"Apple of Avalon", I(APPLE), CAT_MAT, 3, "Avalon means the isle of apples. This one grew nearer home."},
  {"Mandrake Root", I(MANDRAKE), CAT_MAT, 12, "Pull it with your ears stopped. The scream is real. The dying is rumour."},
  {"Moonwort", I(MOONWORT), CAT_MAT, 7, "A small fern that opens locks and unshoes horses. Pick it by moonlight."},
  {"Salamander Lily", I(SALAMANDER_LILY), CAT_MAT, 8, "Grows where something burned. Still warm an hour after picking."},
  {"St John's Wort", I(ST_JOHNS_WORT), CAT_MAT, 8, "Monks called it devil's flight. Evil things can't abide the smell."},
  {"Owl Feather", I(OWL_FEATHER), CAT_MAT, 4, "Shed by the white owl on the tower roof. Don't tell the professor."},
  {"Amber", I(AMBER), CAT_MAT, 9, "Old tree sap gone hard as stone. Rub it and it pulls at straw."},
  {"Rock Crystal", I(ROCK_CRYSTAL), CAT_MAT, 8, "Clear as a held breath. Scryers grind it. Everyone else looks into it."},
  {"Amethyst", I(AMETHYST), CAT_MAT, 14, "The Greeks wore it so they wouldn't get drunk. Good against forgetting, too."},
  {"Rimestone", I(RIMESTONE), CAT_MAT, 14, "Ice that forgot how to melt. Keep it well away from the cauldron."},
  {"Moonstone", I(MOONSTONE), CAT_MAT, 18, "Waxes and wanes with the moon. At the full, it shows what's coming."},
  {"Pumpkin", I(PUMPKIN), CAT_MAT, 6, "Hollowed and lit, it tells passing spirits the house is taken."},
  {"Myrtle", I(MYRTLE), CAT_MAT, 4, "Venus's own shrub. Brides wear it. Philtre-makers steep it."},
  // ---- what the night leaves behind ----
  {"Knucklebone", I(KNUCKLEBONE), CAT_DROP, 3, "Diviners throw them. Necromancers ask them things."},
  {"Skull", I(SKULL), CAT_DROP, 9, "It grins. They always grin. A few of them talk."},
  {"Ectoplasm", I(ECTOPLASM), CAT_DROP, 12, "Spirit-stuff gone cold in a jar. Smells faintly of seance."},
  {"Salamander Ember", I(EMBER), CAT_DROP, 10, "A coal with a salamander still living in it. It will not go out."},
  {"Watching Eye", I(EYE), CAT_DROP, 16, "Still watching. Keep it in a drawer at night, or don't sleep."},
  {"Star-Iron", I(STAR_IRON), CAT_DROP, 30, "Iron that fell out of the sky. Smiths and sorcerers both want it."},
  {"Draconite", I(DRACONITE), CAT_DROP, 60, "The stone from a dragon's head. Only taken from a live one, they say."},
  {"Gargoyle Pinion", I(PINION), CAT_DROP, 20, "A stone feather. Heavy, and a little smug about it."},
  {"Demon's Horn", I(HORN), CAT_DROP, 24, "Smells of brimstone and bad bargains."},
  // ---- seed ----
  {"Vervain Seed", I(SEED_VERVAIN), CAT_SEED, 3, "Sow it, water it, and it flowers in two days."},
  {"Pumpkin Seed", I(SEED_PUMPKIN), CAT_SEED, 5, "Four days to a pumpkin. Lanterns need them."},
  {"Moonwort Spores", I(SEED_MOONWORT), CAT_SEED, 8, "Sow in the shade. Ready in three nights."},
  {"Belladonna Seed", I(SEED_BELLADONNA), CAT_SEED, 7, "Three days to fruit. Wash your hands after."},
  {"Foxfire Spawn", I(SEED_FOXFIRE), CAT_SEED, 8, "Rot in a pouch. Bury it and it glows in three days."},
  {"Salamander Bulb", I(SEED_LILY), CAT_SEED, 10, "Four days. The soil will be warm to the touch."},
  // ---- the cauldron's work ----
  {"Vulnerary Balm", I(BALM), CAT_BREW, 22, "Vervain and haw in goose fat. Closes cuts, steadies hearts. Heals at night."},
  {"Aether Tincture", I(AETHER), CAT_BREW, 30, "The fifth element, the stuff of stars, steeped in spirit. Refills mana at night."},
  {"Dwale", I(DWALE), CAT_BREW, 26, "The old surgeons' sleeping-drink. One spoon for sleep. Never two."},
  {"Jovial Elixir", I(JOVIAL), CAT_BREW, 48, "Brewed for luck under Jupiter, the lucky planet. Hence 'jovial'."},
  {"Salamander Tincture", I(SALAMANDER_TINCTURE), CAT_BREW, 40, "Fire, bottled. Thaws frozen hands. Uncorked at a foe, it burns them."},
  {"Philtre of Venus", I(PHILTRE), CAT_BREW, 55, "Brewed on a Friday. Works best on people who were already looking."},
  {"Ghostsight Collyrium", I(COLLYRIUM), CAT_BREW, 62, "An eyewash. For a while you see who else is in the room."},
  {"Aurum Potabile", I(AURUM), CAT_BREW, 150, "Drinkable gold, the highest thing alchemy can make. The years step back."},
  {"Smudge Lantern", I(LANTERN), CAT_BREW, 24, "A gourd with vervain smouldering inside. Small hauntings take the hint."},
  {"Caput Mortuum", I(CAPUT), CAT_BREW, 1, "'Dead head': the black muck left when a brew fails. Goblins buy it."},
  {"Theriac", I(THERIAC), CAT_BREW, 45, "A cure-all for poison. The old recipe wants sixty things. Yours has three."},
  {"Weapon-Salve", I(WEAPON_SALVE), CAT_BREW, 34, "Rub it on the blade that cut you and the wound mends. Strange, but true."},
  {"Witch Bottle", I(WITCH_BOTTLE), CAT_BREW, 30, "Thorn and bone, stoppered. Buried at a door, it sends a curse home."},
  {"Aqua Vitae", I(AQUA_VITAE), CAT_BREW, 14, "Water of life: apple spirit, thrice distilled. Every tincture starts here."},
  {"Moly", I(MOLY), CAT_BREW, 38, "The herb a god gave a hero against a witch's spells. Breaks charms."},
  {"Corpse Candle", I(CORPSE_CANDLE), CAT_BREW, 42, "Burns blue. While it burns, sleepers stay asleep. Thieves loved them."},
  // ---- charms for the night ----
  {"Blackthorn Snare", I(SNARE), CAT_CHARM, 14, "Night defence, on the path. What steps in finds it hard to step out."},
  {"Kenaz Rune", I(KENAZ), CAT_CHARM, 24, "Night defence, on the path. The torch-rune wakes in fire when trodden."},
  {"Hermetic Ward", I(HERM), CAT_CHARM, 40, "Night defence, beside the path. A carved boundary stone that strikes."},
  {"Rime Shard", I(RIME_SHARD), CAT_CHARM, 32, "Night defence, beside the path. The air round it forgets warmth."},
  {"Rowan Palisade", I(PALISADE), CAT_CHARM, 10, "Night defence, on the path. Unkind things go round rowan, or chew."},
  {"Puffball Censer", I(CENSER), CAT_CHARM, 20, "Night defence, beside the path. Breathes a cloud no one should breathe."},
  {"Star-Iron Sigil", I(SIGIL), CAT_CHARM, 90, "Use at night. Spoken aloud, it reminds the sky where it came from."},
  // ---- keepsakes ----
  {"Sealed Letter", I(LETTER), CAT_KEEP, 0, "Black wax, no seal. Addressed to 'the keeper'."},
  {"Old Compass", I(COMPASS), CAT_KEEP, 0, "Points at whatever you've lost. Lately, at the portal."},
  {"Odd Hourglass", I(HOURGLASS), CAT_KEEP, 0, "The sand falls upward on Tuesdays."},
  {"Clockwork Heart", I(CLOCKWORK), CAT_KEEP, 0, "It ticks. Sometimes in time with yours."},
  {"Violet Tome", I(TOME), CAT_KEEP, 0, "Most of the pages are still being written. Some of them by you."},
};

// The grimoire: the wizard's own notes on everything he has come across, in plain words.
// Shown in the journal. They explain what a thing is and why it matters without lecturing:
// the voice of somebody who knows this stuff well and doesn't assume you do.
const char *const ITEM_NOTES[IT_COUNT] = {
  "",
  // ---- gathered and grown ----
  "Rowan is the little tree with red berries that grows by old doors. Folk have trusted it against bad luck forever. Things of the night won't cross it gladly, which is why my snares and palisades start with it.",
  "The dark, hard wood at the very middle of an old oak. It doesn't rot and it doesn't split. Good for anything that has to stand between me and something else.",
  "Grows in any ditch, but don't let that fool you: every healer keeps some. Steep it for calm, crush it into a cut, burn it to clear a room. Half my balms start with vervain.",
  "The red mushroom with white spots from every storybook. Poisonous, so nobody eats it. But fairy rings love it, and its spores are what make a puffball censer so nasty.",
  "A grey mushroom that melts into black ink a day after it's picked. Scribes write with the ink. Cooks swear it soaks up a hex. In the cauldron it binds a mixture together.",
  "Some rotting wood glows faintly green at night, and that glow is foxfire. It's the gentlest light there is and it holds magic well, which is why my aether tinctures need it.",
  "A purple mushroom from the deep wood. Sleep near one and your dreams get very vivid. I use it in sleeping-draughts and, carefully, in the censers.",
  "The red berries of the hawthorn, which old folk call the fairy thorn. Good for the heart and good in a balm, and the thorns make fine snares. Ask the tree first. I'm serious.",
  "Deadly nightshade. The name means 'beautiful lady': ladies once put drops of it in their eyes to look striking. A pinch makes you sleep. More, and you don't wake. Respect it.",
  "Avalon is the island where King Arthur was carried to heal, and the name means 'isle of apples'. These come from the old tree at the wood's edge. Distilled, they become aqua vitae.",
  "A root shaped like a little person. The legend says its scream kills whoever pulls it up. In my experience it only deafens. Powerful in medicine and in the strongest work.",
  "A small fern with half-moon leaves. Old stories say it can open locks and pull the shoes off a horse. I can't promise that. I can promise it carries moonlight into a brew.",
  "An orange lily that only grows where something has burned. It stays warm in the hand. Named for the salamander, the little spirit that lives in fire.",
  "A yellow flower that blooms around midsummer, St John's Day. Monks called it 'devil's flight', because evil things can't stand it. It brings luck and light to a brew.",
  "The white owl on my roof drops these. Owls fly without a sound, so their feathers make silent arrows and quiet charms. The professor would not approve of me keeping them.",
  "Not a stone: it's tree sap gone hard over thousands of years, sometimes with a tiny insect inside. Rub it on wool and it pulls at straw. The ancients thought that was magic. It is, a bit.",
  "Clear quartz. Fortune-tellers gaze into balls of it. It focuses whatever you put through it, which is why it sits at the heart of a ward or a lucky elixir.",
  "Purple quartz. The name is old Greek for 'not drunk': people wore it to keep a clear head at feasts. I find it keeps a spell clear-headed, too.",
  "Ice from the crystal hollow that never melts, and nobody knows why. I keep it wrapped in wool, far from the cauldron, and make frost shards with it.",
  "A milky stone with a blue shine that moves as you turn it. It's tied to the moon and, they say, to glimpses of the future. It steadies the most delicate brews.",
  "Carve it, hollow it, light it, and spirits passing by assume the house is already haunted and move along. That's the whole idea behind a smudge lantern.",
  "A sweet-smelling evergreen. The Romans said it belonged to Venus, goddess of love, so brides wear it and every love-philtre needs some.",
  // ---- what the night leaves behind ----
  "Small bones the night's creatures leave behind. Fortune-tellers throw them like dice. In my work they bind anything that has to do with the dead.",
  "Left behind after the night's work. Don't be squeamish: old healers kept skulls for the moss that grew on them, the main thing in a weapon-salve.",
  "What ghosts leave behind: a cold, faintly glowing goo. Fake mediums used to pretend to produce it. This is the real thing, and it lets an eye see spirits.",
  "A coal that never goes out, because a salamander (a fire spirit) is still living in it. Handle with tongs. Good for fire runes and tinctures.",
  "Taken from the eye spiders. It keeps looking about, even now. Some visitors from very far away will pay a fortune for one.",
  "Iron from a falling star. Harder than any iron dug from the ground, and it still answers to the sky. The rarest thing I can make a sigil from.",
  "A red stone said to grow inside a dragon's head. The old stone-books insist it only keeps its power if taken from a living dragon. I don't ask the dragons.",
  "A stone feather from a gargoyle's wing. Gargoyles are rain-spouts that got ideas. Retired ones sometimes come shopping for spares.",
  "Left behind by the horned demons. It smells of burnt matches. Somebody always wants to buy one, and I always wonder what for.",
  // ---- seed ----
  "Plant it in a garden plot and water it every day. Vervain is quick: two days and it's ready. You'll always need more than you think.",
  "Pumpkins take four days and plenty of water. Worth it: every smudge lantern starts as one of these.",
  "Ferns grow from spores, not seeds, but you plant them in a plot just the same. Three days.",
  "Grows in three days. Wash your hands after planting, and don't let anyone pick the berries for a snack.",
  "A pouch of glowing rot. Bury it in a plot and in three days there's enough to harvest.",
  "Plant it and the soil turns warm. Four days. Useful when the lilies in the hollow have been picked clean.",
  // ---- the cauldron's work ----
  "'Vulnerary' just means 'for wounds'. Vervain and hawthorn in goose fat: it closes cuts and calms a racing heart. My best seller. At night it patches me up, and the keep door too.",
  "The old thinkers said there were four elements, plus a fifth that the stars are made of: aether. A tincture is herbs steeped in strong spirit. This one refills my magic at night.",
  "An old sleeping-drink surgeons gave before they cut. It works too well, so I measure every spoon. People who can't sleep ask for it, and some who shouldn't be awake.",
  "Brewed while Jupiter, the planet of good fortune, is high. 'Jovial' comes from Jove, another name for Jupiter. It doesn't make you lucky so much as make luck easier to find.",
  "A fire spirit, bottled. A spoonful keeps a soldier warm in a blizzard. Uncork it at something nasty and it burns.",
  "A love potion, brewed on a Friday, Venus's day. It can't make anyone love anyone. It makes people notice what was already there. Very popular.",
  "A collyrium is an eye-wash. A few drops of this and you can see the spirits around you. Some people find that comforting. Most don't.",
  "Drinkable gold. Alchemists spent their lives chasing it: it's said to turn back the years. It takes a mandrake, a moonstone and a dragon's stone. Only my oldest customers can pay for it.",
  "A hollow pumpkin with vervain smouldering inside. The smoke clears a room, and the glow tells small spirits the house is spoken for. Simple and honest. The village loves them.",
  "Latin for 'dead head': the black muck left in the pot when a brew goes wrong. Painters make a brown from it. Goblins and toads buy it. I try not to make too much.",
  "A cure-all against poison, famous since Roman times. The real recipe calls for sixty-odd ingredients and a year of ageing. Mine uses three and a lot of confidence. It works.",
  "The strangest cure I know: you rub the salve on the blade that cut you, not on the cut, and the wound heals. Doctors argued about it for a hundred years. Knights still buy it.",
  "A bottle of thorns and bone, corked and buried by the door. If anyone curses the house, the curse gets caught in the thorns and goes back to whoever sent it.",
  "'Water of life'. Apple spirit run through the still three times, till it's strong enough to burn. On its own it warms you. In the cauldron it carries other things' power.",
  "In the old story, the god Hermes gave the hero Odysseus a white flower called moly, so the witch Circe's spells couldn't touch him. Mine breaks charms and glamours the same way.",
  "A candle that burns blue and keeps sleepers sound asleep while it's lit. Burglars used to want them, for obvious reasons. I sell them only to people I trust. Mostly.",
  // ---- charms for the night ----
  "A night defence: set it on the creatures' path. Blackthorn and hawthorn wound together. Whatever steps in gets stuck, and scratched.",
  "A night defence, set on the path. Kenaz is the old torch-rune. Cut into slate and fed an ember, it bursts into flame under anything that steps on it.",
  "A night defence, set beside the path. A herm is a carved boundary stone, an old way of saying 'this land is guarded'. Mine means it: it strikes whatever is closest to the door.",
  "A night defence, set beside the path. A splinter of never-melting ice. Everything near it slows down, as if wading through snow.",
  "A night defence, set on the path. A fence of rowan stakes. Night creatures would rather walk round rowan than through it, so it bends their route. If there's no way round, they chew.",
  "A night defence, set beside the path. A censer is a bowl for burning incense. This one burns poisonous mushrooms instead, and breathes the cloud over anything passing.",
  "A sigil is a magic sign. This one is hammered out of iron from a falling star. Used at night, it calls the sky down on every creature in sight. Save it for the worst nights.",
  // ---- keepsakes ----
  "No name, black wax. It warns that something big comes on the fifth night. I wish I knew who sent it.",
  "It points to whatever you've lost. Lately it points at the portal.",
  "The sand runs upward on Tuesdays. I've stopped trying to understand it.",
  "A clockwork heart. It ticks. Sometimes it ticks in time with mine, and I don't care for that.",
  "Mostly blank, but pages fill themselves in as I learn things. This journal might be part of it.",
};

// The cauldron. Ingredients follow the old associations: vervain and hawthorn for healing, the
// nightshades for sleep, Jupiter's herbs for luck, Venus's for love, and the tria prima of the
// Great Work at the top.
const Recipe RECIPES[] = {
  // out, n, ingredients, counts, level, minutes
  {IT_HEAL, 1, {IT_SAGE, IT_REDBERRY, 0}, {2, 1, 0}, 1, 30},                       // Vulnerary Balm
  {IT_LANTERN, 1, {IT_PUMPKIN, IT_SAGE, 0}, {1, 1, 0}, 1, 40},                     // Smudge Lantern
  {IT_SNARE, 1, {IT_TWIGS, IT_REDBERRY, 0}, {2, 1, 0}, 1, 20},                     // Blackthorn Snare
  {IT_BARRICADE, 1, {IT_LOG, IT_TWIGS, 0}, {2, 1, 0}, 1, 20},                      // Rowan Palisade
  {IT_AQUAVITAE, 1, {IT_APPLE, 0, 0}, {2, 0, 0}, 1, 30},                           // Aqua Vitae
  {IT_WITCHBOTTLE, 1, {IT_TWIGS, IT_BONE, IT_REDBERRY}, {1, 1, 1}, 2, 30},         // Witch Bottle
  {IT_SLEEP, 1, {IT_VIOLETCAP, IT_NIGHTBERRY, 0}, {1, 1, 0}, 2, 30},               // Dwale
  {IT_MANA, 1, {IT_GLOWCAP, IT_MOONFLOWER, 0}, {1, 1, 0}, 2, 30},                  // Aether Tincture
  {IT_SPOREMINE, 1, {IT_REDCAP, IT_VIOLETCAP, IT_TANCAP}, {1, 1, 1}, 2, 25},       // Puffball Censer
  {IT_WEAPONSALVE, 1, {IT_SKULL, IT_SAGE, IT_AMBER}, {1, 1, 1}, 3, 35},            // Weapon-Salve
  {IT_THERIAC, 1, {IT_MANDRAKE, IT_NIGHTBERRY, IT_AQUAVITAE}, {1, 1, 1}, 3, 45},  // Theriac
  {IT_FIRERUNE, 1, {IT_EMBER, IT_AMBER, 0}, {1, 1, 0}, 3, 30},                     // Kenaz Rune
  {IT_FIRETONIC, 1, {IT_FIREBLOOM, IT_EMBER, IT_AQUAVITAE}, {1, 1, 1}, 3, 35},     // Salamander Tincture
  {IT_WARD, 1, {IT_QUARTZ, IT_MOONSTONE, IT_LOG}, {1, 1, 1}, 4, 45},               // Hermetic Ward
  {IT_LUCK, 1, {IT_SUNBLOOM, IT_FEATHER, IT_QUARTZ}, {1, 1, 1}, 4, 40},            // Jovial Elixir
  {IT_MOLY, 1, {IT_SUNBLOOM, IT_MOONFLOWER, 0}, {1, 1, 0}, 4, 35},                 // Moly
  {IT_FROSTSHARD, 1, {IT_FROST, IT_GLOWCAP, 0}, {1, 1, 0}, 5, 35},                 // Rime Shard
  {IT_LOVE, 1, {IT_GRAPES, IT_SUNBLOOM, IT_AMBER}, {1, 1, 1}, 5, 45},              // Philtre of Venus
  {IT_CORPSECANDLE, 1, {IT_SKULL, IT_AMBER, IT_NIGHTBERRY}, {1, 1, 1}, 5, 40},     // Corpse Candle
  {IT_GHOSTBREW, 1, {IT_ECTO, IT_MOONFLOWER, IT_BONE}, {1, 1, 1}, 6, 50},          // Ghostsight Collyrium
  {IT_STARFALL, 1, {IT_STARSTONE, IT_AMETHYST, IT_FEATHER}, {1, 1, 1}, 8, 60},     // Star-Iron Sigil
  {IT_ELIXIR, 1, {IT_MANDRAKE, IT_MOONSTONE, IT_RUBY}, {1, 1, 1}, 9, 90},          // Aurum Potabile
};
const int RECIPE_COUNT = sizeof(RECIPES) / sizeof(RECIPES[0]);

const CropDef CROPS[] = {
  {IT_SEED_SAGE, IT_SAGE, 2, SPR_W_HERB_LEAFY, 3},
  {IT_SEED_PUMPKIN, IT_PUMPKIN, 4, SPR_W_PUMPKIN_LANTERN, 2},
  {IT_SEED_MOON, IT_MOONFLOWER, 3, SPR_W_HERB_WHITE, 2},
  {IT_SEED_NIGHT, IT_NIGHTBERRY, 3, SPR_W_BUSH_TEALBERRY, 3},
  {IT_SEED_GLOW, IT_GLOWCAP, 3, SPR_W_MUSHROOM_PURPLE, 2},
  {IT_SEED_FIRE, IT_FIREBLOOM, 4, SPR_W_FLOWER_PINK, 2},
};
const int CROP_COUNT = sizeof(CROPS) / sizeof(CROPS[0]);
int cropForSeed(int seed) { for (int i = 0; i < CROP_COUNT; i++) if (CROPS[i].seed == seed) return i; return 0; }

const NodeDef NODES[] = {
  // name, sprite, item, min, max, extra item, extra chance, zone, chop
  {"Fallen rowan", SPR_W_STUMP, IT_TWIGS, 2, 3, IT_AMBER, 0.08f, 0, false},
  {"Old oak", SPR_W_TREE_OAK, IT_LOG, 1, 2, IT_FEATHER, 0.20f, 0, true},
  {"Vervain", SPR_W_HERB_LEAFY, IT_SAGE, 1, 3, IT_SEED_SAGE, 0.25f, 0, false},
  {"Fly agarics", SPR_W_MUSHROOM_RED_S, IT_REDCAP, 1, 2, IT_TANCAP, 0.4f, 0, false},
  {"Inkcaps", SPR_W_MUSHROOM_TAN, IT_TANCAP, 1, 3, IT_NONE, 0, 0, false},
  {"Fairy thorn", SPR_W_BUSH_REDBERRY, IT_REDBERRY, 2, 3, IT_NONE, 0, 0, false},
  {"Old apple tree", SPR_W_BUSH_APPLE, IT_APPLE, 1, 2, IT_SEED_PUMPKIN, 0.15f, 0, false},
  {"Myrtle", SPR_W_BUSH_BERRY, IT_GRAPES, 1, 2, IT_NONE, 0, 0, false},
  {"Foxfire log", SPR_W_MUSHROOM_PURPLE, IT_GLOWCAP, 1, 2, IT_SEED_GLOW, 0.2f, 1, false},
  {"Dreaming boletes", SPR_W_MUSHROOM_GREY, IT_VIOLETCAP, 1, 2, IT_NONE, 0, 1, false},
  {"Belladonna", SPR_W_BUSH_TEALBERRY, IT_NIGHTBERRY, 1, 2, IT_SEED_NIGHT, 0.2f, 1, false},
  {"Moonwort", SPR_W_HERB_WHITE, IT_MOONFLOWER, 1, 2, IT_SEED_MOON, 0.2f, 1, false},
  {"Mandrake mound", SPR_W_HERB_REED, IT_MANDRAKE, 1, 1, IT_NONE, 0, 1, false},
  {"Mossy rock", SPR_W_ROCK_MOSS, IT_QUARTZ, 1, 1, IT_AMBER, 0.2f, 1, true},
  {"Amber stump", SPR_W_STUMP_B, IT_AMBER, 1, 1, IT_TWIGS, 0.5f, 1, true},
  {"Amethyst cluster", SPR_W_CRYSTAL_PURPLE, IT_AMETHYST, 1, 1, IT_QUARTZ, 0.3f, 2, true},
  {"Moonstone spire", SPR_W_CRYSTAL_BLUE, IT_MOONSTONE, 1, 1, IT_NONE, 0, 2, true},
  {"Rimestone", SPR_W_CRYSTAL_GREEN, IT_FROST, 1, 1, IT_NONE, 0, 2, true},
  {"St John's wort", SPR_W_HERB_YELLOW, IT_SUNBLOOM, 1, 2, IT_NONE, 0, 2, false},
  {"Salamander lilies", SPR_W_FLOWER_PINK, IT_FIREBLOOM, 1, 2, IT_SEED_FIRE, 0.2f, 2, false},
};
const int NODE_COUNT = sizeof(NODES) / sizeof(NODES[0]);

// ------------------------------------------------------------------------------------------
// The cast. Tier 0 are the village; each tier is a little further from ordinary.
// ------------------------------------------------------------------------------------------
#define V(nm, ti, sp, tier, kind, want, wn, pay, a, b, c, d, q) {nm, ti, SPR_CH_##sp, SPR_PT_##sp, tier, kind, want, wn, pay, a, b, c, d, q}
const VisitorDef VISITORS[] = {
  // ---- tier 0: the village. Plain folk with one strange problem each ----
  V("Nell Thistle", "Baker", NELL, 0, VK_REQUEST, IT_LANTERN, 1, 8, "My oven hums hymns at midnight. All four verses.", "A smudge lantern, to smoke out whatever's singing?", "Not a peep last night. I nearly missed it.", "I'll learn the words, then.", 0),
  V("Mara Moss", "Herbalist", MARA, 0, VK_REQUEST, IT_SAGE, 2, 6, "My tinctures have gone flat. Village vervain's poor this year.", "Two sprigs from your garden? Tower-grown takes a blessing.", "Smell that. That's what it's meant to smell like.", "River vervain, then. It sulks, but it's free.", 0),
  V("Rosa Wren", "Seamstress", ROSA, 0, VK_BUYER, IT_HEAL, 1, 4, "Pricked myself on a needle that wasn't in my hand.", "", "Ta. I'm burning that needle.", "Nothing for me today, then.", 0),
  V("Old Tobin", "Woodcutter", WOODCUTTER, 0, VK_REQUEST, IT_HEAL, 1, 12, "Axe turned in my hand. On its own. I'd swear to it.", "Something for this cut, before the wife sees?", "Not a mark. She'll never know.", "A clean sock and a prayer, then.", 0),
  V("Brann", "Blacksmith", SMITH, 0, VK_BUYER, IT_AQUAVITAE, 1, 4, "Forge has run hot as a tongue all week. What've you got that's strong?", "", "Good. Burns going down.", "Water it is. Bah.", 0),
  V("Hollis Fenn", "Farmer", FARMER, 0, VK_REQUEST, IT_SNARE, 1, 10, "Something's at the turnips. Something with too many knees.", "One of your blackthorn snares?", "If it's still in there come morning, I'll bring it you.", "I'll sit up with the pitchfork. And the dog.", 0),
  V("Pip", "Village lad", CAP_LAD, 0, VK_BUYER, IT_SLUDGE, 1, 2, "Mum says I'm not to touch anything. Is that a dead head?", "", "It's WARM. Brilliant.", "Aww.", 0),
  V("Granny Bell", "Knows everybody", GRANNY, 0, VK_REQUEST, IT_SLEEP, 1, 10, "Haven't slept since Michaelmas. Don't ask me why. I know why.", "A spoon of dwale? Just the one spoon, mind.", "There. Now I can stop listening to the walls.", "I'll count the knocks again.", 0),
  V("Fennick", "Bard", BARD, 0, VK_BUYER, IT_LOVE, 1, 10, "I'm writing a ballad about your tower. It needs a love interest.", "", "Verse four is yours.", "Then the ballad will have to rhyme with 'alone'.", 0),
  V("Captain Dorne", "Village watch", KNIGHT, 0, VK_REQUEST, IT_HEAL, 2, 16, "Three of my lads saw lights on the old road. Two came back.", "Two pots of balm for the watch house.", "I'll say they're from you. They'll stand straighter.", "Clean rags and courage, then.", 0),
  V("Tamsin", "Shepherd's girl", LITTLE_LASS, 0, VK_REQUEST, IT_REDBERRY, 3, 4, "Bessie ate a mushroom in the wood and now she glows at night.", "Gran says haws settle a fey stomach. Three?", "She's only a bit glowy now. That's fine!", "We'll use her for a lamp, I suppose.", 0),
  V("Wenna", "Washerwoman", VILLAGE_WIFE, 0, VK_BUYER, IT_NONE, 1, 3, "The stains on the vicar's shirts move when I'm not looking.", "", "That'll do me.", "Just looking, love.", 0),
  V("Ottilie", "Farmwife", FARMWIFE, 0, VK_REQUEST, IT_WITCHBOTTLE, 1, 12, "Every pail curdles. Somebody's put the evil eye on our Daisy.", "Could you make a witch bottle, to send it back where it came from?", "Whoever it was will be curdling themselves by Sunday.", "Then I'll knock on every door till somebody flinches.", 0),
  V("Gilly", "Little sister", BLUE_GIRL, 0, VK_BUYER, IT_APPLE, 1, 1, "Can you really turn into a frog? Do it. Go on.", "", "I'm going to wish on it. It's a secret what.", "Okay bye!", 0),
  V("Hamish", "Miner", PROSPECTOR, 0, VK_REQUEST, IT_SNARE, 2, 10, "When we knock in the deep shaft, something knocks back. Politely.", "Two snares for the shaft mouth. In case it comes up.", "Ta. We'll knock quieter, an' all.", "We'll stop knocking, then.", 0),
  V("Corin", "Baker's boy", BOY, 0, VK_BUYER, IT_LANTERN, 1, 2, "Nell sent me. The oven's started on the descant.", "", "She says ta and put it on her slate.", "She'll be cross. Not with you. Just cross.", 0),
  V("Mayor Pottle", "The mayor", TOP_HAT, 0, VK_QUEST, IT_NONE, 0, 0, "Ahem. A civic matter, wizard.", "", "", "", 1),
  V("Beatrix", "Cook", BAKER, 0, VK_REQUEST, IT_TANCAP, 3, 6, "Somebody's hexed my stew. It hums. The vicar noticed.", "Three inkcaps? The old book says they drink up a hex.", "Silent soup. You've no idea.", "The stew hums on, then.", 0),
  V("Old Mother Hubb", "Wise woman", POTION_OLD, 0, VK_QUEST, IT_NONE, 0, 0, "Sit down, child. There's a task coming to you.", "", "", "", 2),
  // ---- tier 1: travellers and forest folk. They know the rules of the wood ----
  V("Sir Rowan", "Retired adventurer", MACE_KNIGHT, 1, VK_REQUEST, IT_WEAPONSALVE, 1, 18, "Your tower has a reputation. So did I, once.", "Weapon-salve. I'll dress the sword. The knee can fend for itself.", "Paracelsus would be proud. Whoever he was.", "I'll limp on. It's what knees are for.", 0),
  V("Lysa Quill", "Wandering ranger", RANGER, 1, VK_REQUEST, IT_SNARE, 2, 14, "Wolves on the north road. Their eyes are the wrong colour.", "Two blackthorn snares?", "Iron didn't hold them. Thorn might.", "Rope, then, and a lot of it.", 0),
  V("Bramble", "Mushroom gatherer", MUSHROOM_KID, 1, VK_REQUEST, IT_REDCAP, 3, 8, "The ring sang all last night. It wants something red.", "Three fly agarics, to lay in the ring?", "It'll stop singing now. Or start a new one.", "The little ones will wait. They're good at waiting.", 0),
  V("Hopwick", "Rabbit merchant", RABBIT_FOLK, 1, VK_SPECIAL, IT_NONE, 0, 0, "Seeds! From the far side of the hedge! Ears up, wizard!", "", "", "", 3),
  V("Reynard", "Fox of fortune", FOX_FOLK, 1, VK_REQUEST, IT_LUCK, 1, 30, "A fox makes his own luck. Tonight he'd like a little help.", "One jovial elixir. There's a card game. There's a goose.", "The goose won't know what hit it.", "Then I'll cheat the honest way.", 0),
  V("Grumph", "Toad merchant", TOAD_MERCHANT, 1, VK_BUYER, IT_SLUDGE, 1, 6, "Croak. Your failures, wizard. I buy them.", "", "Fine dead head. Croak.", "Croak.", 0),
  V("Mossbeard", "Forest dwarf", MOSS_DWARF, 1, VK_REQUEST, IT_LOG, 3, 10, "Me house fell down again. Something big keeps sitting on it.", "Three lengths of your oak. Big things don't sit on wizard oak.", "Back up by supper. Let it try.", "I'll kip with the badger. He snores.", 0),
  V("Tilda Cask", "Pack dwarf", PACK_DWARF, 1, VK_BUYER, IT_MOLY, 1, 8, "I trade with the fair folk. You want a clear head for it.", "", "Fair's fair. They won't get a word past me now.", "Then I'll stuff my ears with wool and hope.", 0),
  V("Wynn", "Archer of the wood", ARCHER, 1, VK_REQUEST, IT_FEATHER, 2, 10, "Arrows fletched with owl fly silent. The deer never hear them.", "Two owl feathers?", "Not a whisper. Thank you.", "Goose, then. Goose honks the whole way.", 0),
  V("Brother Ash", "Travelling monk", HOOD_VILLAGER, 1, VK_BUYER, IT_HEAL, 1, 6, "I walk the pilgrim roads. My feet have opinions.", "", "God keep your tower. He'd better.", "Peace anyway.", 0),
  V("Ffion", "Twig sprite", TWIG_KID, 1, VK_REQUEST, IT_SAGE, 2, 6, "The rowan told me about you. Rowans gossip.", "Two vervain for my nest? It keeps the jays out.", "Soft and green! I'll name a leaf after you.", "Moss, then. Moss doesn't keep anything out.", 0),
  V("Puddleglum", "Frog-folk fisher", FROG_FOLK, 1, VK_REQUEST, IT_SLEEP, 1, 14, "There's a pike in the millpond as long as a door.", "A drop of dwale. For the pike. Mostly for the pike.", "Hee. Sleepy pike.", "Ribbit. Then it eats the ducks again.", 0),
  V("Captain Thrae", "Red blade", RED_BLADE, 1, VK_REQUEST, IT_FIRETONIC, 1, 26, "My company winters in the hills. Two lads have lost toes already.", "A salamander tincture. A spoonful each, in the snow.", "That'll keep their boots full of feet.", "Then we burn the wagons.", 0),
  V("Mistress Hesper", "Hedge witch", HEDGE_WITCH, 1, VK_QUEST, IT_NONE, 0, 0, "Another witch in my wood? Let's see what you're made of.", "", "", "", 4),
  V("Bertram Bloom", "Garden enthusiast", MONOCLE, 1, VK_BUYER, IT_NONE, 2, 6, "Is that belladonna by your well? Splendid. Lethal, splendid.", "", "Capital! Capital.", "Another day!", 0),
  V("Ruth Tallow", "Candle maker", LANTERN_MAN, 1, VK_REQUEST, IT_AMBER, 1, 12, "My vigil candles keep blowing out. There's no draught.", "A bead of amber for the wick-holder? It's an old trick.", "That'll burn till dawn. Whoever's blowing can sulk.", "Then the vigil keeps in the dark.", 0),
  V("The Bear", "Is a bear", BEAR_FOLK, 1, VK_REQUEST, IT_APPLE, 4, 10, "...", "...apples. The good ones. Four.", "Hrrm. (pleased)", "Hrrm. (not pleased)", 0),
  V("Odo", "Cat burglar", CAT_FOLK, 1, VK_BUYER, IT_CORPSECANDLE, 1, 10, "I'm not here. You never saw me. Nice shelves.", "", "Pleasure doing no business.", "Never mind. I was never here.", 0),
  // ---- tier 2: the uncanny. Courteous, odd, and owed something ----
  V("Madame Moth", "Wandering witch", MOTH_WITCH, 2, VK_REQUEST, IT_MANA, 1, 30, "Your aura is a disgrace, darling, but the shop has promise.", "Your best aether tincture. I'll know if it's second best.", "Clear. Bright. Adequate. I'll tell nobody.", "How very disappointing.", 0),
  V("The Plague Doctor", "Physician", PLAGUE_DOCTOR, 2, VK_REQUEST, IT_THERIAC, 2, 30, "The fever is in Marrowby. I go where it goes.", "Two theriacs. The real thing, not market treacle.", "Then Marrowby lives. Most of it.", "Then I must be quicker than the fever.", 0),
  V("Greenwatch", "Hooded stranger", GREEN_EYE, 2, VK_BUYER, IT_VIOLETCAP, 1, 12, "Your door doesn't creak. You oil it with something.", "", "We will remember this.", "We will remember this too.", 0),
  V("Lady Pale", "Ghostly noble", LADY_PALE, 2, VK_REQUEST, IT_GHOSTBREW, 1, 40, "Dead since the old king. My husband walks straight through me.", "An eyewash for him. I'd like to be seen, once.", "He saw me. He dropped his soup. It was wonderful.", "Then I'll knock things off shelves like a common spirit.", 0),
  V("Wicker Jack", "Woven man", WICKER_MAN, 2, VK_REQUEST, IT_TWIGS, 6, 14, "I'm unravelling. A little at the elbows. A lot at the heart.", "Six rowan twigs, to weave me shut.", "Tight as a basket. Thank you, weaver.", "I'll creak along, then, and shed.", 0),
  V("Mother Morel", "Mushroom elder", CAP_ELDER, 2, VK_QUEST, IT_NONE, 0, 0, "The ring has been asking after you, tall one.", "", "", "", 5),
  V("Sprout", "Very small", SPROUT, 2, VK_REQUEST, IT_GLOWCAP, 1, 10, "!!!", "!! (points at the foxfire, then at the dark)", "!!!!! (glows a little too)", "... (goes back into the dark)", 0),
  V("Ilsa", "Night apprentice", VIOLET_APPRENTICE, 2, VK_REQUEST, IT_MANA, 2, 26, "My master wants two tinctures by moonrise. I burnt mine.", "Two aether tinctures? I'll say I made them.", "He'll never know. Probably. Don't tell him.", "It's a newt for me, then.", 0),
  V("Gearleaf", "Tinkerer", TINKERER, 2, VK_QUEST, IT_NONE, 0, 0, "Your cauldron's got a rattle. I heard it from the road.", "", "", "", 6),
  V("Snapjaw", "Polite plant", SNAP_PLANT, 2, VK_REQUEST, IT_BONE, 2, 12, "I've been vegetarian since spring. Mostly.", "Two knucklebones. For the soil. My soil.", "Crunch. I mean: thank you.", "Snap. (politely)", 0),
  V("Lord Velvetine", "Gentleman", LADY_VIOLET, 2, VK_BUYER, IT_LOVE, 1, 24, "One dines with a duchess at eight. One must be irresistible.", "", "Splendid. One shall be insufferable.", "One shall dine on charm alone. Grim.", 0),
  V("Squire Bones", "Skeleton, friendly", SKELETON, 2, VK_REQUEST, IT_BONE, 1, 10, "Lost a finger in the wars. Which wars? Yes.", "Any knucklebone will do. I'm not proud.", "Perfect fit! Rattle rattle.", "I'll point with my elbow.", 0),
  V("Nightingale", "Shadow courier", NIGHT_GIRL, 2, VK_SPECIAL, IT_NONE, 0, 0, "Letter for the keeper of the tower. No signature needed.", "", "", "", 7),
  V("The Fogling", "Blue ghost", BLUE_GHOST, 2, VK_BUYER, IT_ECTO, 1, 14, "Ooo. Is this the shop? Are you the shop man? Ooo.", "", "Ooooo!", "Oo...", 0),
  V("Archivist Corm", "Crow scholar", CROW, 2, VK_REQUEST, IT_FEATHER, 1, 8, "Caw. Copying the Picatrix. Caw. Page nine hundred.", "One owl feather for a quill. Don't tell Hollowell.", "Caw! The marginalia will be magnificent.", "Caw. I'll write with my foot.", 0),
  V("Sister Antlered", "Forest druid", ANTLER_DRUID, 2, VK_QUEST, IT_NONE, 0, 0, "The old wood turned over in its sleep. You felt it.", "", "", "", 8),
  // ---- tier 3: the strange. They speak plainly about impossible things ----
  V("Bonewhisper", "Skeleton mage", BONE_SPEAR, 3, VK_REQUEST, IT_GHOSTBREW, 1, 50, "The dead talk about your wards, keeper. Favourably.", "A collyrium strong enough to show the dead to each other.", "They'll stop bumping into each other now. Thank you.", "Then they'll go on gossiping blind.", 0),
  V("Mossback", "Young treant", BARK_DRUID, 3, VK_REQUEST, IT_LOG, 4, 20, "Creeeak. The roots are restless. Something walks under them.", "Four lengths of oak. To splint my brothers.", "Creeeak. (grateful)", "Creeeak. (patient. very patient.)", 0),
  V("Vesper", "Violet ghost", VIOLET_GHOST, 3, VK_REQUEST, IT_MOONFLOWER, 3, 24, "I drift. You don't mind? I'll mind the floor.", "Three moonwort, for my grave? No one's brought flowers in years.", "Silver. They remembered I liked silver.", "Bare stone, then. It's quieter.", 0),
  V("Grimble Gourd", "Pumpkin head", PUMPKIN_HEAD, 3, VK_REQUEST, IT_PUMPKIN, 3, 20, "I'm looking for my brothers. Has anybody carved them?", "Three pumpkins. I'll know which ones.", "There you are! Oh, you've all grown.", "Lonely patch, this.", 0),
  V("The Ghoul Next Door", "Neighbour", GHOUL, 3, VK_BUYER, IT_SKULL, 1, 20, "Hello, neighbour! Could I borrow a cup of skull?", "", "Delightful. I'll bring the cup back.", "Next time!", 0),
  V("Imperia", "Imp, tiny", BAT_IMP, 3, VK_REQUEST, IT_EMBER, 2, 22, "COLD. Your world is COLD. How do you STAND it.", "Two salamander embers. For my pockets.", "Ahhh. Toasty. I could almost stay.", "Brrrr. I'm telling.", 0),
  V("Silent Sister", "Hooded rogue", HOOD_ROGUE, 3, VK_BUYER, IT_SLEEP, 2, 20, "...", "", "... (a nod)", "...", 0),
  V("Professor Hollowell", "Owl scholar", WHITE_OWL, 3, VK_QUEST, IT_NONE, 0, 0, "Hoo. I've been charting your raids. They keep time.", "", "", "", 9),
  V("Duchess Gloam", "Lady of shadows", LADY_GOLD, 3, VK_REQUEST, IT_LUCK, 2, 60, "I'm playing for a castle tonight. I intend to win it.", "Two jovial elixirs. Jupiter owes me a favour.", "The castle is as good as mine. I'll send a postcard.", "Then I'll win it on talent. How tiresome.", 0),
  V("Grizzlebeard", "Old ogre", OGRE, 3, VK_REQUEST, IT_LANTERN, 3, 30, "OGRE NOT AFRAID OF DARK. Ogre just asking.", "THREE SMUDGE LANTERN. For cave. Please.", "CAVE NOT SCARY NOW. OGRE HAPPY.", "Ogre sad. Ogre leave. Quickly.", 0),
  V("Wren of the Deep", "Moss golem", MOSS_GOLEM, 3, VK_REQUEST, IT_SAGE, 6, 20, "...stone... grinding... a long walk up...", "...six vervain... for the moss on me...", "...green... again...", "...grey... then...", 0),
  V("The Lantern Keeper", "Keeps lanterns", POTION_OLD, 3, VK_SPECIAL, IT_NONE, 0, 0, "Your lamps go out at night, don't they? I could see to that.", "", "", "", 10),
  // ---- tier 4: the otherworldly. Old powers, shopping ----
  V("Voidling", "Eldritch client", STARLIT_SHROUD, 4, VK_REQUEST, IT_ELIXIR, 1, 140, "The stars inside my coat are hungry. Hush, stars.", "Drinkable gold. The Great Work, in a bottle.", "Delicious. The stars approve. One of them winked.", "The stars will wait. They always wait.", 0),
  V("The Quiet Guest", "Unknown", VIOLET_WRAITH, 4, VK_REQUEST, IT_SLEEP, 1, 40, "May I stand by your fire a while? I won't take any of it.", "Something to let me sleep. It's been a very long time.", "Thank you. I'll close my eyes now. Don't wait up.", "I understand. I'll keep standing.", 0),
  V("Kaelor", "Crystal knight", CRYSTAL_KNIGHT, 4, VK_REQUEST, IT_AMETHYST, 2, 40, "My armour sings when I walk. Lately it's gone flat.", "Two amethysts, to retune the cuirass.", "Ah. A perfect fifth.", "I shall clank in a minor key.", 0),
  V("Sorrowind", "Tall wraith", TALL_WRAITH, 4, VK_REQUEST, IT_ECTO, 3, 40, "I keep what the night leaves behind. You have some.", "Three jars of ectoplasm. I'll know if it's last week's.", "Mm. A good year. Somebody's grandmother.", "The night will provide. It always does.", 0),
  V("Seraphine", "Sorceress", SORCERESS, 4, VK_QUEST, IT_NONE, 0, 0, "You've grown. Shall we find out how much?", "", "", "", 11),
  V("Whisker", "Purple cat", PURPLE_CAT, 4, VK_BUYER, IT_NONE, 1, 30, "Mrrp. I've come to judge your shop. Don't watch me.", "", "Mrrp. Acceptable. I'll knock it off a table later.", "Mrrp. Not today. Not any day.", 0),
  V("The Watcher's Child", "Eye of the deep", EYE_SPIDER, 4, VK_REQUEST, IT_EYE, 1, 50, "we see you. we are told that is rude. we see you anyway.", "one watching eye. for a sibling who lost theirs.", "now we all see. thank you, keeper.", "we will look elsewhere. we are good at looking.", 0),
  V("Gargolith", "Gargoyle, retired", GARGOYLE, 4, VK_REQUEST, IT_WING, 1, 50, "Six hundred years on a cathedral. Then the pigeons won.", "A gargoyle pinion. Any size. I'm not fussy.", "I shall perch again. Somewhere without pigeons.", "Ground-bound, then. Like a common statue.", 0),
  V("Old Ember", "Fire elemental", EMBER_ELEMENTAL, 4, VK_REQUEST, IT_FIRETONIC, 3, 60, "Don't mind the floor. I'm mostly contained.", "Three salamander tinctures. Snacks for the road.", "CRACKLE. Delicious. Your floor survived. Mostly.", "Then I'll eat a hedge on the way home.", 0),
  // ---- tier 5: from beyond. The door you keep is why they can come ----
  V("The Last Regular", "Familiar stranger", GREY_MAGUS, 5, VK_REQUEST, IT_ELIXIR, 1, 200, "You know me by now. You've always known me.", "The usual. You know the one.", "Exactly right. As always.", "Next time, then. There's always a next time.", 0),
  V("Vorthax the Unbound", "A dragon, visiting", PURPLE_DRAGON, 5, VK_REQUEST, IT_RUBY, 2, 160, "I come in peace. Today. Don't make me say 'today' again.", "Two draconites. They were my brother's. Don't ask.", "You may keep your tower. Another century.", "Pity. I was growing fond of this tower.", 0),
  V("Frostmother", "White dragon", WHITE_DRAGON, 5, VK_REQUEST, IT_FROSTSHARD, 3, 140, "Such a warm little shop. I could fix that.", "Three rime shards. My hoard is sweating.", "Cold. Perfect. You may live through the winter.", "Then I'll make it cold myself. Starting here.", 0),
  V("The Hollow Saint", "Starlit shroud", STARLIT_SHROUD, 5, VK_QUEST, IT_NONE, 0, 0, "The door you keep. Do you know what's on the other side?", "", "", "", 12),
  V("The Beholden", "Eye from beyond", EYE_TENTACLE, 5, VK_REQUEST, IT_STARSTONE, 2, 150, "WE HAVE COME A VERY LONG WAY. FURTHER THAN THE WORD.", "TWO PIECES OF STAR-IRON. FOR THE JOURNEY HOME.", "WE WILL TELL THE STARS OF YOU. THEY WILL BE POLITE.", "WE WILL WAIT. WE ARE VERY GOOD AT WAITING.", 0),
};
const int VISITOR_COUNT = sizeof(VISITORS) / sizeof(VISITORS[0]);

const QuestDef QUESTS[] = {
  {"", "", "", 0, 0, 0, 0, 0, 0, 0},
  // 1
  {"The Lantern Walk", "Every Allhallows the town walks the old road with lights. Last year, something walked home with us. Bring 2 smudge lanterns within 6 days.",
   "Nothing followed us home. The council's grateful: here's the deed to the old field by your garden.", IT_LANTERN, 2, 6, QR_PLOTS, 3, 40, 30},
  // 2
  {"Hubb's Knees", "My knees ache when the night things walk. Bring me 2 pots of balm in 3 days and I'll give you something better than balm.",
   "Now listen. St John's wort, an owl's feather, rock crystal, under Jupiter. That's luck. You didn't hear it from me.", IT_HEAL, 2, 3, QR_RECIPE, IT_LUCK, 20, 20},
  // 3 special: Hopwick's seeds
  {"Hopwick's Seed Cart", "Seeds from the far side of the hedge! Five for 30 gold. Don't ask which hedge.", "Plant them by moonlight. Or don't. They'll grow regardless!", IT_NONE, 0, 0, QR_SEEDS, 5, 30, 5},
  // 4
  {"A Witch's Wager", "Two doses of dwale by the day after tomorrow. Can't do it, and the wood is mine. Can, and I'll pay.",
   "Hm. Clean work. Your winnings. And some advice for free: a puffball censer by the door.", IT_SLEEP, 2, 2, QR_GOLD, 0, 60, 25},
  // 5
  {"The Fairy Ring", "The ring is hungry and the deep paths are shut. Lay four fly agarics in it within five days, and they'll open.",
   "The ring's fed. The deep wood will let you in now. Mind your manners in there.", IT_REDCAP, 4, 5, QR_GOLD, 0, 30, 40},
  // 6
  {"The Twin Retort", "Three rock crystals and I'll fit a second retort to your cauldron. Twice the brewing, half the waiting.",
   "Tick, whirr, clunk. Done! I wouldn't stand quite that close to it.", IT_QUARTZ, 3, 5, QR_GOLD, 0, 0, 30},
  // 7 special: the courier
  {"A Sealed Letter", "Keeper. On the fifth night something comes that is larger than the others. Build well. A friend.", "", IT_NONE, 0, 0, QR_GOLD, 0, 0, 5},
  // 8
  {"The Waking Wood", "The old wood stirs. Two mandrakes in four days will settle it, and I'll teach you the north wind's name.",
   "It sleeps. Here: the north wind's name. Say it gently, and only when you mean it.", IT_MANDRAKE, 2, 4, QR_SPELL, SP_FROST, 40, 50},
  // 9
  {"Patterns in the Dark", "Hoo. Bring me three skulls within four days. The raids keep a pattern, and the dead remember it.",
   "Hoo! As I thought: they come on the portal's tide. Take these plans. Your walls are too thin.", IT_SKULL, 3, 4, QR_KEEP, 1, 50, 50},
  // 10 special: lanterns
  {"The Lantern Keeper", "Eighty gold and I'll hang lamps round your keep. Night things walk slower in good light.", "There. Keep the wicks trimmed.", IT_NONE, 0, 0, QR_GOLD, 0, 80, 10},
  // 11
  {"Seraphine's Test", "A jovial elixir and a salamander tincture, within three days. Pass, and I'll show you Jupiter's own weapon.",
   "Not bad at all. Hold out your hand. Feel that? That's lightning, learning your name.", IT_LUCK, 1, 3, QR_SPELL, SP_LIGHTNING, 60, 80},
  // 12
  {"Behind the Door", "Bring me drinkable gold within six days. Then I'll tell you what you keep the door against.",
   "You guard the last door between this wood and what's outside it. Keep it shut, keeper. Keep it well.", IT_ELIXIR, 1, 6, QR_GOLD, 0, 500, 200},
};
const int QUEST_COUNT = sizeof(QUESTS) / sizeof(QUESTS[0]);

#define E(nm, sp, tier, hp, spd, dmg, ab, drop, dc, note, boss) {nm, SPR_CH_##sp, tier, hp, spd, dmg, ab, drop, dc, note, boss}
const EnemyDef ENEMIES[] = {
  // tier 0
  E("Ooze", SLIME, 0, 14, 22, 2, EA_SPLIT, IT_ECTO, 0.10f, "Cut it and you have two. Burn it and you have none.", false),
  E("Goblin", GOBLIN, 0, 16, 30, 3, EA_NONE, IT_BONE, 0.20f, "Small, greedy, and never alone. The first nuisance.", false),
  E("Pickpurse", GOBLIN_B, 0, 12, 44, 2, EA_THIEF, IT_NONE, 0, "Goes for your gold at the door, then runs for the road.", false),
  E("Carrion Crow", CROW, 0, 8, 52, 1, EA_FLY, IT_FEATHER, 0.35f, "Flies over snares and palisades. Carries tales home.", false),
  // tier 1
  E("Skeleton", SKELETON, 1, 30, 26, 4, EA_NONE, IT_BONE, 0.45f, "Bones that forgot to lie down. Sturdy, and rattles.", false),
  E("Bone Spearman", BONE_SPEAR, 1, 26, 24, 4, EA_RANGED, IT_BONE, 0.40f, "Throws spears from a distance. Never seems to run out.", false),
  E("Jack-o-Burst", PUMPKIN_HEAD, 1, 22, 28, 12, EA_EXPLODE, IT_PUMPKIN, 0.4f, "A lantern with a grudge. Bursts when it reaches you.", false),
  E("Bat Imp", BAT_IMP, 1, 14, 50, 3, EA_FLY, IT_EMBER, 0.15f, "A flying nuisance with a hot temper.", false),
  E("Hooded Saboteur", HOOD_GOBLIN, 1, 22, 34, 3, EA_SABOTEUR, IT_SKULL, 0.10f, "Jams traps as it passes. It has seen your tricks before.", false),
  // tier 2
  E("Wraith", WRAITH, 2, 34, 30, 5, EA_GHOST, IT_ECTO, 0.5f, "Passes through palisades. Snares cannot hold what has no ankles.", false),
  E("Walking Briar", BRAMBLE, 2, 70, 16, 6, EA_REGEN, IT_TWIGS, 0.6f, "Slow, tough, and it grows back between blows.", false),
  E("Ghoul", GHOUL, 2, 32, 46, 5, EA_NONE, IT_SKULL, 0.30f, "Fast and hungry. Was somebody's uncle.", false),
  E("Black Skeleton", DARK_SKELETON, 2, 60, 24, 6, EA_ARMOR, IT_SKULL, 0.30f, "Armoured. Traps do it half the harm.", false),
  E("Red Imp", RED_IMP, 2, 26, 46, 4, EA_FLY, IT_EMBER, 0.40f, "Flies, burns, laughs. In that order.", false),
  E("Wild Snapjaw", SNAP_PLANT, 2, 40, 20, 8, EA_NONE, IT_SEED_NIGHT, 0.25f, "The polite one's relations. Not polite.", false),
  // tier 3
  E("Gargoyle", GARGOYLE, 3, 80, 30, 8, EA_FLY, IT_WING, 0.30f, "A cathedral's worth of stone, flying.", false),
  E("Horned Demon", HORNED_DEMON, 3, 110, 24, 10, EA_NONE, IT_HORN, 0.25f, "Big, angry, and owed something by someone.", false),
  E("Salamander", EMBER_ELEMENTAL, 3, 70, 26, 8, EA_BURN, IT_EMBER, 0.6f, "Paracelsus' fire spirit. Burns out the traps it walks over.", false),
  E("Tall Wraith", TALL_WRAITH, 3, 60, 26, 6, EA_HEAL, IT_ECTO, 0.5f, "Mends the creatures around it. Kill it first.", false),
  E("Eye Spider", EYE_SPIDER, 3, 56, 36, 7, EA_RANGED, IT_EYE, 0.30f, "Spits from a distance. Never blinks.", false),
  // tier 4
  E("Red Demon", RED_DEMON, 4, 140, 26, 12, EA_SUMMON, IT_HORN, 0.4f, "Calls imps up out of the ground.", false),
  E("Bone Knight", BONE_KNIGHT, 4, 180, 22, 14, EA_ARMOR, IT_SKULL, 0.5f, "Heavily armoured. Was a knight. Still is, in its way.", false),
  E("Violet Ghost", VIOLET_GHOST, 4, 90, 34, 10, EA_GHOST, IT_ECTO, 0.6f, "Passes through everything, including good sense.", false),
  E("Rime Golem", ICE_GOLEM, 4, 220, 16, 16, EA_FREEZE, IT_FROST, 0.6f, "Freezes the defences it touches.", false),
  E("Crystal Knight", CRYSTAL_KNIGHT, 4, 200, 24, 14, EA_ARMOR, IT_AMETHYST, 0.5f, "Shining, armoured, and very sure of itself.", false),
  // bosses
  E("Grumbelly the Ogre", OGRE, 0, 260, 18, 18, EA_NONE, IT_RUBY, 0.0f, "BOSS. Eats doors. Then whatever was behind them.", true),
  E("The Mossback Colossus", MOSS_GOLEM, 1, 420, 14, 22, EA_REGEN, IT_MANDRAKE, 1.0f, "BOSS. A hill that walks. Regrows, and sheds briars.", true),
  E("Stonegrim", STONE_GOLEM, 2, 600, 15, 26, EA_ARMOR, IT_MOONSTONE, 1.0f, "BOSS. Armoured past reason. Traps barely scratch it.", true),
  E("Vorthax the Violet", PURPLE_DRAGON, 3, 800, 22, 30, EA_FLY, IT_RUBY, 1.0f, "BOSS. A dragon. It flies straight for the door.", true),
  E("The Watcher Beyond", EYE_TENTACLE, 4, 1000, 16, 34, EA_BEAM, IT_STARSTONE, 1.0f, "BOSS. Its gaze blinds your defences and burns the wizard.", true),
  E("Frostmother Unbound", WHITE_DRAGON, 4, 1300, 22, 36, EA_FREEZE, IT_STARSTONE, 1.0f, "BOSS. Winter itself, and it freezes everything you build.", true),
};
const int ENEMY_COUNT = sizeof(ENEMIES) / sizeof(ENEMIES[0]);

const DefenceDef DEFENCES[DF_COUNT] = {
  // name, charm, sprite, kind, essence, hp, range, damage, rate, level, what it does
  {"Blackthorn Snare", IT_SNARE, SPR_W_BUSH_SPIKY, DK_TRAP, 10, 0, 12, 4, 0.7f, 1, "On the path. Roots whatever steps in, and draws blood."},
  {"Kenaz Rune", IT_FIRERUNE, 0xFFFF, DK_TRAP, 25, 0, 30, 22, 2.4f, 2, "On the path. The torch-rune: it wakes in fire when trodden on."},
  {"Hermetic Ward", IT_WARD, SPR_W_STATUE_BLUE, DK_TOWER, 30, 0, 74, 8, 0.8f, 1, "Beside the path. A boundary herm. It strikes whatever's nearest the door."},
  {"Rime Shard", IT_FROSTSHARD, SPR_W_CRYSTAL_PURPLE, DK_TOWER, 30, 0, 48, 2, 0.5f, 3, "Beside the path. Everything near it slows to a crawl."},
  {"Rowan Palisade", IT_BARRICADE, SPR_W_CRATE_SMALL, DK_BLOCK, 15, 90, 0, 0, 0, 1, "On the path. They go round it if they can. Rebuilt each morning."},
  {"Puffball Censer", IT_SPOREMINE, SPR_W_TOADSTOOL, DK_TOWER, 35, 0, 46, 5, 3.0f, 2, "Beside the path. Breathes poison over a crowd."},
};

const SpellDef SPELLS[SP_COUNT] = {
  {"Salamander Fire", 20, 3.0f, "Tap a spot: a ball of fire bursts there.", SPR_I_EMBER},
  {"Boreas' Breath", 25, 6.0f, "The north wind: everything around you freezes.", SPR_I_RIMESTONE},
  {"Jove's Lightning", 30, 5.0f, "Tap a creature: lightning leaps between them.", SPR_I_STAR_IRON},
  {"Familiar", 35, 20.0f, "A black cat fights beside you for a while.", SPR_I_FAMILIAR},
};

const ResearchDef RESEARCH[RS_COUNT] = {
  {"The Physic Garden", "Turn the old ground for three more plots.", 60, IT_LOG, 4, 2, 255},
  {"Cabinet of Curiosities", "Two more shelves for the shop.", 80, IT_LOG, 3, 2, 255},
  {"Ashlar Walls", "Dressed stone: the keep door takes more.", 100, IT_QUARTZ, 2, 3, 255},
  {"The Twin Retort", "A second chamber: brews finish twice as fast.", 120, IT_AMBER, 2, 3, 255},
  {"Salamander Fire", "The fire spell. Ask the salamanders nicely.", 50, IT_EMBER, 2, 1, 255},
  {"Boreas' Breath", "The north wind's spell: freezes all around you.", 120, IT_FROST, 2, 4, RS_FIREBALL},
  {"Jove's Lightning", "Lightning that leaps from creature to creature.", 200, IT_AMETHYST, 2, 6, RS_FROST},
  {"Bind a Familiar", "A black cat who fights at your side.", 260, IT_FEATHER, 4, 7, RS_FIREBALL},
  {"The Sharpened Wand", "Your plain bolt hits harder.", 90, IT_QUARTZ, 2, 3, 255},
  {"The Deep Well", "More mana at night, and it refills faster.", 110, IT_MOONFLOWER, 3, 4, 255},
  {"Lamps of Hermes", "Lamps round the keep: night things slow near it.", 140, IT_AMBER, 3, 5, 255},
  {"The Briar Path", "Cut through the brambles into the deep wood.", 90, IT_TWIGS, 6, 3, 255},
  {"The Crystal Road", "Find the way into the crystal hollow.", 180, IT_LOG, 6, 6, RS_DEEPWOOD},
};

int renownForLevel(int level) {
  if (level <= 1) return 0;
  return 20 * (level - 1) * level;   // 40, 120, 240, 400, 600 ...
}
