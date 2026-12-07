#include "data.h"

#define I(n) SPR_I_##n
const ItemDef ITEMS[IT_COUNT] = {
  {"nothing", 0, CAT_MAT, 0, ""},
  {"Twigs", I(TWIGS), CAT_MAT, 1, "Dry sticks from the forest floor."},
  {"Oak Log", I(LOG), CAT_MAT, 3, "Good solid wood."},
  {"Sage", I(SAGE), CAT_MAT, 2, "Soft grey leaves. Calms most things."},
  {"Redcap", I(REDCAP), CAT_MAT, 2, "A cheerful red mushroom. Do not eat raw."},
  {"Tancap", I(TANCAP), CAT_MAT, 2, "A plain brown mushroom. Earthy."},
  {"Glowcap", I(GLOWCAP), CAT_MAT, 6, "Glows faintly when nobody looks at it."},
  {"Violetcap", I(VIOLETCAP), CAT_MAT, 5, "Smells of sleep and old velvet."},
  {"Redberry", I(REDBERRY), CAT_MAT, 2, "Sweet and a little sharp."},
  {"Nightberry", I(NIGHTBERRY), CAT_MAT, 5, "Only ripens in moonlight."},
  {"Apple", I(APPLE), CAT_MAT, 2, "Crisp. Someone always wants one."},
  {"Mandrake", I(MANDRAKE), CAT_MAT, 12, "It screamed. You will get used to it."},
  {"Moonflower", I(HERB_SPRIG), CAT_MAT, 7, "Petals that hold a little silver light."},
  {"Firebloom", I(FIREBLOOM), CAT_MAT, 8, "Warm to the touch. Do not pocket it."},
  {"Sunbloom", I(SUNBLOOM), CAT_MAT, 8, "A flower that turns toward luck."},
  {"Feather", I(FEATHER), CAT_MAT, 4, "Dropped by something that flew away."},
  {"Amber", I(AMBER), CAT_MAT, 9, "Old sap with a tiny bug inside."},
  {"Quartz", I(QUARTZ), CAT_MAT, 8, "A clear crystal that hums."},
  {"Amethyst", I(AMETHYST), CAT_MAT, 14, "Purple crystal from the hollow."},
  {"Frost Crystal", I(FROST_CRYSTAL), CAT_MAT, 14, "Always cold. Always."},
  {"Moonstone", I(MOONSTONE), CAT_MAT, 18, "A pale stone that remembers the moon."},
  {"Pumpkin", I(PUMPKIN), CAT_MAT, 6, "Round, orange, full of autumn."},
  {"Grapes", I(GRAPES), CAT_MAT, 4, "A bunch of dusky grapes."},
  {"Bone", I(BONE), CAT_DROP, 3, "From something that walked at night."},
  {"Skull", I(SKULL), CAT_DROP, 9, "It grins. They always grin."},
  {"Ectoplasm", I(JAR_GREEN), CAT_DROP, 12, "Ghost leftovers in a jar."},
  {"Ember", I(EMBER), CAT_DROP, 10, "A coal that will not go out."},
  {"Watching Eye", I(EYE), CAT_DROP, 16, "Still watching."},
  {"Starstone", I(STARSTONE), CAT_DROP, 30, "A piece of sky that fell."},
  {"Dragon Ruby", I(RUBY), CAT_DROP, 60, "Warm as a heartbeat."},
  {"Gargoyle Wing", I(WING), CAT_DROP, 20, "Stone feathers. Heavy."},
  {"Demon Horn", I(HORNED_SKULL), CAT_DROP, 24, "Smells of brimstone and bad ideas."},
  {"Sage Seeds", I(POUCH), CAT_SEED, 3, "Plant in a garden plot."},
  {"Pumpkin Seeds", I(POUCH), CAT_SEED, 5, "Plant in a garden plot."},
  {"Moonflower Seeds", I(POUCH_B), CAT_SEED, 8, "Plant in a garden plot."},
  {"Nightberry Seeds", I(POUCH_B), CAT_SEED, 7, "Plant in a garden plot."},
  {"Glowcap Spores", I(POUCH_B), CAT_SEED, 8, "Plant in a garden plot."},
  {"Firebloom Seeds", I(POUCH), CAT_SEED, 10, "Plant in a garden plot."},
  {"Healing Draught", I(POTION_PINK), CAT_BREW, 22, "Mends cuts, colds and hurt feelings."},
  {"Mana Tonic", I(POTION_TEAL), CAT_BREW, 30, "Fizzes with blue sparks. Refills your mana at night."},
  {"Sleep Syrup", I(POTION_VIOLET), CAT_BREW, 26, "One spoon. Never two."},
  {"Luck Elixir", I(POTION_GREEN), CAT_BREW, 48, "Things simply go better."},
  {"Fire Tonic", I(POTION_AMBER), CAT_BREW, 40, "Warms you to the bones. Literally."},
  {"Love Philter", I(JAR_STARS), CAT_BREW, 55, "Ethically questionable. Popular."},
  {"Ghost Brew", I(JAR_MOSS), CAT_BREW, 62, "Lets the living see the dead, briefly."},
  {"Elixir of Ages", I(ORB), CAT_BREW, 150, "The rarest thing you can make."},
  {"Pumpkin Pie", I(PUMPKIN_B), CAT_BREW, 24, "Not alchemy, strictly. Everyone loves it."},
  {"Murky Sludge", I(JAR_MOSS), CAT_BREW, 1, "An experiment. A goblin might buy it."},
  {"Thorn Snare", I(CAGE), CAT_CHARM, 14, "A defence: slows and scratches whatever steps in."},
  {"Fire Rune", I(SCROLL_C), CAT_CHARM, 24, "A defence: bursts into flame when stepped on."},
  {"Ward Totem", I(AMULET_GREEN), CAT_CHARM, 40, "A defence: shoots bolts at anything hostile."},
  {"Frost Shard", I(STAR_CHARM), CAT_CHARM, 32, "A defence: everything near it slows to a crawl."},
  {"Barricade", I(BARREL_I), CAT_CHARM, 10, "A defence: blocks the path. They must break it."},
  {"Spore Mine", I(PINKCAP), CAT_CHARM, 20, "A defence: a cloud of choking spores."},
  {"Starfall Charm", I(AMULET), CAT_CHARM, 90, "Use at night: the sky falls on every enemy."},
  {"Sealed Letter", I(SCROLL), CAT_KEEP, 0, "For someone else's eyes."},
  {"Old Compass", I(COMPASS), CAT_KEEP, 0, "Points at whatever you lost."},
  {"Odd Hourglass", I(HOURGLASS_V), CAT_KEEP, 0, "The sand falls upward on Tuesdays."},
  {"Clockwork Heart", I(CLOCKWORK), CAT_KEEP, 0, "Ticks. Sometimes in rhythm with yours."},
  {"Violet Tome", I(BOOK_VIOLET), CAT_KEEP, 0, "Most of the pages are still being written."},
};

const Recipe RECIPES[] = {
  // out, n, ingredients, counts, level, minutes
  {IT_HEAL, 1, {IT_SAGE, IT_REDBERRY, 0}, {2, 1, 0}, 1, 30},
  {IT_PIE, 1, {IT_PUMPKIN, IT_APPLE, 0}, {1, 1, 0}, 1, 40},
  {IT_SNARE, 1, {IT_TWIGS, IT_SAGE, 0}, {2, 1, 0}, 1, 20},
  {IT_BARRICADE, 1, {IT_LOG, IT_TWIGS, 0}, {2, 1, 0}, 1, 20},
  {IT_SLEEP, 1, {IT_VIOLETCAP, IT_NIGHTBERRY, 0}, {1, 1, 0}, 2, 30},
  {IT_MANA, 1, {IT_GLOWCAP, IT_MOONFLOWER, 0}, {1, 1, 0}, 2, 30},
  {IT_SPOREMINE, 1, {IT_REDCAP, IT_VIOLETCAP, IT_TANCAP}, {1, 1, 1}, 2, 25},
  {IT_FIRERUNE, 1, {IT_EMBER, IT_AMBER, 0}, {1, 1, 0}, 3, 30},
  {IT_FIRETONIC, 1, {IT_FIREBLOOM, IT_EMBER, 0}, {1, 1, 0}, 3, 35},
  {IT_WARD, 1, {IT_QUARTZ, IT_MOONSTONE, IT_LOG}, {1, 1, 1}, 4, 45},
  {IT_LUCK, 1, {IT_SUNBLOOM, IT_FEATHER, IT_QUARTZ}, {1, 1, 1}, 4, 40},
  {IT_FROSTSHARD, 1, {IT_FROST, IT_GLOWCAP, 0}, {1, 1, 0}, 5, 35},
  {IT_LOVE, 1, {IT_GRAPES, IT_SUNBLOOM, IT_AMBER}, {1, 1, 1}, 5, 45},
  {IT_GHOSTBREW, 1, {IT_ECTO, IT_MOONFLOWER, IT_BONE}, {1, 1, 1}, 6, 50},
  {IT_STARFALL, 1, {IT_STARSTONE, IT_AMETHYST, IT_FEATHER}, {1, 1, 1}, 8, 60},
  {IT_ELIXIR, 1, {IT_MANDRAKE, IT_MOONSTONE, IT_RUBY}, {1, 1, 1}, 9, 90},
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
int cropForSeed(int seed) { for (int i = 0; i < CROP_COUNT; i++) if (CROPS[i].seed == seed) return i; return -1; }

const NodeDef NODES[] = {
  // name, sprite, item, min, max, extra item, extra chance, zone, chop
  {"Fallen branches", SPR_W_STUMP, IT_TWIGS, 2, 3, IT_AMBER, 0.08f, 0, false},
  {"Old oak", SPR_W_TREE_OAK, IT_LOG, 1, 2, IT_FEATHER, 0.20f, 0, true},
  {"Sage patch", SPR_W_HERB_LEAFY, IT_SAGE, 1, 3, IT_SEED_SAGE, 0.25f, 0, false},
  {"Redcaps", SPR_W_MUSHROOM_RED_S, IT_REDCAP, 1, 2, IT_TANCAP, 0.4f, 0, false},
  {"Tancaps", SPR_W_MUSHROOM_TAN, IT_TANCAP, 1, 3, IT_NONE, 0, 0, false},
  {"Redberry bush", SPR_W_BUSH_REDBERRY, IT_REDBERRY, 2, 3, IT_NONE, 0, 0, false},
  {"Apple bush", SPR_W_BUSH_APPLE, IT_APPLE, 1, 2, IT_SEED_PUMPKIN, 0.15f, 0, false},
  {"Grapevine", SPR_W_BUSH_BERRY, IT_GRAPES, 1, 2, IT_NONE, 0, 0, false},
  {"Glowcaps", SPR_W_MUSHROOM_PURPLE, IT_GLOWCAP, 1, 2, IT_SEED_GLOW, 0.2f, 1, false},
  {"Violetcaps", SPR_W_MUSHROOM_GREY, IT_VIOLETCAP, 1, 2, IT_NONE, 0, 1, false},
  {"Nightberry bush", SPR_W_BUSH_TEALBERRY, IT_NIGHTBERRY, 1, 2, IT_SEED_NIGHT, 0.2f, 1, false},
  {"Moonflowers", SPR_W_HERB_WHITE, IT_MOONFLOWER, 1, 2, IT_SEED_MOON, 0.2f, 1, false},
  {"Mandrake mound", SPR_W_HERB_REED, IT_MANDRAKE, 1, 1, IT_NONE, 0, 1, false},
  {"Mossy rock", SPR_W_ROCK_MOSS, IT_QUARTZ, 1, 1, IT_AMBER, 0.2f, 1, true},
  {"Amber stump", SPR_W_STUMP_B, IT_AMBER, 1, 1, IT_TWIGS, 0.5f, 1, true},
  {"Amethyst cluster", SPR_W_CRYSTAL_PURPLE, IT_AMETHYST, 1, 1, IT_QUARTZ, 0.3f, 2, true},
  {"Moonstone spire", SPR_W_CRYSTAL_BLUE, IT_MOONSTONE, 1, 1, IT_NONE, 0, 2, true},
  {"Frost crystal", SPR_W_CRYSTAL_GREEN, IT_FROST, 1, 1, IT_NONE, 0, 2, true},
  {"Sunblooms", SPR_W_HERB_YELLOW, IT_SUNBLOOM, 1, 2, IT_NONE, 0, 2, false},
  {"Fireblooms", SPR_W_FLOWER_PINK, IT_FIREBLOOM, 1, 2, IT_SEED_FIRE, 0.2f, 2, false},
};
const int NODE_COUNT = sizeof(NODES) / sizeof(NODES[0]);

// ------------------------------------------------------------------------------------------
// The cast. Tier 0 are the village; each tier is a little further from ordinary.
// ------------------------------------------------------------------------------------------
#define V(nm, ti, sp, tier, kind, want, wn, pay, a, b, c, d, q) {nm, ti, SPR_CH_##sp, SPR_PT_##sp, tier, kind, want, wn, pay, a, b, c, d, q}
const VisitorDef VISITORS[] = {
  // ---- tier 0: the village ----
  V("Nell Thistle", "Baker", NELL, 0, VK_REQUEST, IT_APPLE, 2, 6, "Morning! The oven's been sulking.", "Two apples for a pie? I'll pay fair.", "You're a treasure. Pie on Sunday!", "Oh well. Plain bread again.", 0),
  V("Mara Moss", "Herbalist", MARA, 0, VK_REQUEST, IT_SAGE, 2, 6, "Smells like rain today. Lovely.", "Could you spare two sprigs of sage?", "Perfect leaves. You have a green hand.", "No matter, I'll look by the river.", 0),
  V("Rosa Wren", "Seamstress", ROSA, 0, VK_BUYER, IT_HEAL, 1, 4, "I pricked my thumb a hundred times.", "", "That'll do nicely.", "Nothing for me today.", 0),
  V("Old Tobin", "Woodcutter", WOODCUTTER, 0, VK_REQUEST, IT_HEAL, 1, 12, "Axe slipped. It's fine. Mostly fine.", "A healing draught, before my wife sees.", "Ah. Like new. Don't tell her.", "I'll wrap it in a sock then.", 0),
  V("Brann", "Blacksmith", SMITH, 0, VK_BUYER, IT_NONE, 1, 4, "Hot work. What've you got that's cool?", "", "Good trade.", "Hm. Next time.", 0),
  V("Hollis Fenn", "Farmer", FARMER, 0, VK_REQUEST, IT_SNARE, 1, 10, "Something's been at my turnips.", "Got a snare? A thorny one.", "That'll learn 'em.", "Turnips it is, for the rabbits.", 0),
  V("Pip", "Village lad", CAP_LAD, 0, VK_BUYER, IT_PIE, 1, 2, "Mum says not to touch anything.", "", "Wicked!", "Aww.", 0),
  V("Granny Bell", "Knows everybody", GRANNY, 0, VK_REQUEST, IT_SLEEP, 1, 10, "These old bones don't sleep, dear.", "Just a spoon of sleep syrup?", "Bless you. I'll sleep like a stone.", "Counting sheep again, then.", 0),
  V("Fennick", "Bard", BARD, 0, VK_BUYER, IT_LOVE, 1, 10, "I'm writing a ballad about your tower!", "", "A verse for you, I promise.", "My lute weeps.", 0),
  V("Captain Dorne", "Village watch", KNIGHT, 0, VK_REQUEST, IT_HEAL, 2, 16, "Quiet nights. Too quiet.", "Two healing draughts for the watch.", "The lads will be grateful.", "We'll manage. Probably.", 0),
  V("Tamsin", "Shepherd's girl", LITTLE_LASS, 0, VK_REQUEST, IT_REDBERRY, 3, 4, "A sheep ate my lunch!", "Do you have redberries? Three?", "Yay! Thank you, wizard!", "I'll eat grass like Bessie.", 0),
  V("Wenna", "Washerwoman", VILLAGE_WIFE, 0, VK_BUYER, IT_NONE, 1, 3, "Laundry day. Every day is laundry day.", "", "A treat for me.", "Just looking, love.", 0),
  V("Ottilie", "Farmwife", FARMWIFE, 0, VK_REQUEST, IT_PUMPKIN, 2, 8, "The harvest fair is coming!", "Two pumpkins for the contest?", "First prize, I can feel it.", "Hmph. Marrows again.", 0),
  V("Gilly", "Little sister", BLUE_GIRL, 0, VK_BUYER, IT_APPLE, 1, 1, "Is it true you can turn into a frog?", "", "Thank you!", "Okay bye!", 0),
  V("Hamish", "Miner", PROSPECTOR, 0, VK_REQUEST, IT_LOG, 2, 6, "The old shaft needs props.", "Two good oak logs?", "Solid timber. Ta.", "I'll borrow a door.", 0),
  V("Corin", "Baker's boy", BOY, 0, VK_BUYER, IT_PIE, 1, 2, "Nell sent me. Or maybe she didn't.", "", "Mmm.", "Okay.", 0),
  V("Mayor Pottle", "The mayor", TOP_HAT, 0, VK_QUEST, IT_NONE, 0, 0, "Ahem. A word, wizard, on civic matters.", "", "", "", 1),
  V("Beatrix", "Cook", BAKER, 0, VK_REQUEST, IT_TANCAP, 3, 6, "Mushroom soup tonight!", "Three tancaps, if you please.", "Lovely and earthy.", "Leek soup then.", 0),
  V("Old Mother Hubb", "Wise woman", POTION_OLD, 0, VK_QUEST, IT_NONE, 0, 0, "Sit, child. I've a task for young hands.", "", "", "", 2),
  // ---- tier 1: travellers and the forest folk ----
  V("Sir Rowan", "Retired adventurer", MACE_KNIGHT, 1, VK_REQUEST, IT_HEAL, 2, 18, "Your tower has quite a reputation.", "Two healing draughts. Old wounds.", "Ah. The knee thanks you.", "I'll limp on.", 0),
  V("Lysa Quill", "Wandering ranger", RANGER, 1, VK_REQUEST, IT_SNARE, 2, 14, "Wolves on the north road.", "Two thorn snares?", "Good. That'll slow them.", "I'll make do with rope.", 0),
  V("Bramble", "Mushroom gatherer", MUSHROOM_KID, 1, VK_REQUEST, IT_REDCAP, 3, 8, "The little ones are singing again.", "Three redcaps for my collection?", "They'll be happy with me.", "The little ones will wait.", 0),
  V("Hopwick", "Rabbit merchant", RABBIT_FOLK, 1, VK_SPECIAL, IT_NONE, 0, 0, "Seeds! Rare seeds! Ears up, wizard!", "", "", "", 3),
  V("Reynard", "Fox of fortune", FOX_FOLK, 1, VK_REQUEST, IT_LUCK, 1, 30, "A fox makes his own luck. Usually.", "One luck elixir. For a card game.", "The cards will love me.", "I'll cheat the old way.", 0),
  V("Grumph", "Toad merchant", TOAD_MERCHANT, 1, VK_BUYER, IT_SLUDGE, 1, 6, "Croak. Business, wizard. Business.", "", "Croak! Excellent sludge.", "Croak.", 0),
  V("Mossbeard", "Forest dwarf", MOSS_DWARF, 1, VK_REQUEST, IT_LOG, 3, 10, "Me house fell down. Again.", "Three oak logs, quick-like.", "Back up by supper!", "I'll sleep in a hollow.", 0),
  V("Tilda Cask", "Pack dwarf", PACK_DWARF, 1, VK_BUYER, IT_NONE, 2, 8, "Everything's for sale. Even me pack.", "", "A fair price.", "Too rich for me.", 0),
  V("Wynn", "Archer of the wood", ARCHER, 1, VK_REQUEST, IT_FEATHER, 2, 10, "Fletching. Always fletching.", "Two feathers for arrows?", "True flight, thank you.", "Pigeons it is.", 0),
  V("Brother Ash", "Travelling monk", HOOD_VILLAGER, 1, VK_BUYER, IT_HEAL, 1, 6, "I walk. That is the whole of it.", "", "Peace to your tower.", "Peace anyway.", 0),
  V("Ffion", "Twig sprite", TWIG_KID, 1, VK_REQUEST, IT_SAGE, 2, 6, "The trees told me about you!", "Can I have two sage? For my nest.", "So soft! So green!", "I'll use moss.", 0),
  V("Puddleglum", "Frog-folk fisher", FROG_FOLK, 1, VK_REQUEST, IT_SLEEP, 1, 14, "The fish won't bite. Or they bite me.", "Sleep syrup. For the fish. Mostly.", "Hee. Sleepy fishies.", "Ribbit. Fine.", 0),
  V("Captain Thrae", "Red blade", RED_BLADE, 1, VK_REQUEST, IT_FIRETONIC, 1, 26, "My company winters in the hills.", "A fire tonic. It's very cold up there.", "Warm as summer. Good.", "We'll huddle.", 0),
  V("Mistress Hesper", "Hedge witch", HEDGE_WITCH, 1, VK_QUEST, IT_NONE, 0, 0, "Another witch in the woods? Hm.", "", "", "", 4),
  V("Bertram Bloom", "Garden enthusiast", MONOCLE, 1, VK_BUYER, IT_NONE, 2, 6, "Splendid plots out there, splendid!", "", "Capital!", "Another day!", 0),
  V("Ruth Tallow", "Candle maker", LANTERN_MAN, 1, VK_REQUEST, IT_AMBER, 1, 12, "My candles want to glow a bit longer.", "A piece of amber, please.", "Oh, that's a good one.", "Tallow it is.", 0),
  V("The Bear", "Is a bear", BEAR_FOLK, 1, VK_REQUEST, IT_APPLE, 4, 10, "...", "...apples. Four.", "Grrr. (happy)", "Grrr. (sad)", 0),
  V("Odo", "Cat burglar", CAT_FOLK, 1, VK_BUYER, IT_NONE, 1, 10, "I'm not here. You didn't see me.", "", "Pleasure.", "Never mind.", 0),
  // ---- tier 2: the uncanny ----
  V("Madame Moth", "Wandering witch", MOTH_WITCH, 2, VK_REQUEST, IT_MANA, 1, 30, "Darling, your aura looks slightly flammable.", "Show me your finest mana tonic.", "Mm. Adequate. Delicious, even.", "How disappointing, darling.", 0),
  V("The Plague Doctor", "Physician", PLAGUE_DOCTOR, 2, VK_REQUEST, IT_HEAL, 3, 30, "The fever moves west. I follow.", "Three healing draughts. Quickly.", "You have saved a village.", "Then I shall have to be faster.", 0),
  V("Greenwatch", "Hooded stranger", GREEN_EYE, 2, VK_BUYER, IT_VIOLETCAP, 1, 12, "Your door does not creak. Remarkable.", "", "We will remember this.", "We will remember this too.", 0),
  V("Lady Pale", "Ghostly noble", LADY_PALE, 2, VK_REQUEST, IT_GHOSTBREW, 1, 40, "I still remember the taste of tea.", "Something that lets me be seen.", "Oh! A mirror shows me again!", "I'll haunt more politely.", 0),
  V("Wicker Jack", "Woven man", WICKER_MAN, 2, VK_REQUEST, IT_TWIGS, 6, 14, "I am unravelling, a little.", "Six twigs, to mend myself.", "Rewoven. Thank you, weaver.", "I shall creak along.", 0),
  V("Mother Morel", "Mushroom elder", CAP_ELDER, 2, VK_QUEST, IT_NONE, 0, 0, "The ring calls you, little tall one.", "", "", "", 5),
  V("Sprout", "Very small", SPROUT, 2, VK_REQUEST, IT_GLOWCAP, 1, 10, "!!!", "!! (points at glowcaps)", "!!!!!", "...", 0),
  V("Ilsa", "Night apprentice", VIOLET_APPRENTICE, 2, VK_REQUEST, IT_MANA, 2, 26, "My master is very demanding.", "Two mana tonics. For practice.", "He'll never know I didn't make them.", "I'll be turned into a newt.", 0),
  V("Gearleaf", "Tinkerer", TINKERER, 2, VK_QUEST, IT_NONE, 0, 0, "Your cauldron rattles. Let me fix it!", "", "", "", 6),
  V("Snapjaw", "Polite plant", SNAP_PLANT, 2, VK_REQUEST, IT_BONE, 2, 12, "I promise I'm vegetarian now.", "Two bones. For... fertiliser.", "Crunch. I mean. Thank you.", "Snap.", 0),
  V("Lord Velvetine", "Gentleman", LADY_VIOLET, 2, VK_BUYER, IT_LOVE, 1, 24, "One has a dinner. One must impress.", "", "Splendid. Utterly.", "One shall dine alone.", 0),
  V("Squire Bones", "Skeleton, friendly", SKELETON, 2, VK_REQUEST, IT_BONE, 1, 10, "Lost a finger. Seen it?", "Any bone will do, really.", "Perfect fit! Rattle rattle.", "I'll point with my elbow.", 0),
  V("Nightingale", "Shadow courier", NIGHT_GIRL, 2, VK_SPECIAL, IT_NONE, 0, 0, "A letter, for the wizard. Sign here.", "", "", "", 7),
  V("The Fogling", "Blue ghost", BLUE_GHOST, 2, VK_BUYER, IT_ECTO, 1, 14, "Ooo. Is this the shop?", "", "Oooo!", "Ooo...", 0),
  V("Archivist Corm", "Crow scholar", CROW, 2, VK_REQUEST, IT_FEATHER, 1, 8, "Caw. Research. Caw.", "A feather. Not mine. Caw.", "Caw caw!", "Caw.", 0),
  V("Sister Antlered", "Forest druid", ANTLER_DRUID, 2, VK_QUEST, IT_NONE, 0, 0, "The old wood is waking. It needs you.", "", "", "", 8),
  // ---- tier 3: the strange ----
  V("Bonewhisper", "Skeleton mage", BONE_SPEAR, 3, VK_REQUEST, IT_GHOSTBREW, 1, 50, "The bones remember your wards.", "A ghost brew strong enough for the dead.", "The dead will speak kindly of you.", "Then the dead will gossip.", 0),
  V("Mossback", "Young treant", BARK_DRUID, 3, VK_REQUEST, IT_LOG, 4, 20, "The roots are restless tonight.", "Four logs. To mend my brothers.", "Creeeak. (grateful)", "Creeeak. (patient)", 0),
  V("Vesper", "Violet ghost", VIOLET_GHOST, 3, VK_REQUEST, IT_MOONFLOWER, 3, 24, "I drift. You don't mind?", "Three moonflowers, for my grave.", "They're beautiful. Thank you.", "Bare stone, then.", 0),
  V("Grimble Gourd", "Pumpkin head", PUMPKIN_HEAD, 3, VK_REQUEST, IT_PUMPKIN, 3, 20, "I'm looking for my brothers.", "Three pumpkins. Family reunion.", "We'll carve each other! Ha!", "Lonely patch.", 0),
  V("The Ghoul Next Door", "Neighbour", GHOUL, 3, VK_BUYER, IT_SKULL, 1, 20, "Hello neighbour! Borrow a cup of skull?", "", "Delightful!", "Next time!", 0),
  V("Imperia", "Imp, tiny", BAT_IMP, 3, VK_REQUEST, IT_EMBER, 2, 22, "Hot! Hot! Need hot things!", "Two embers! For my hearth!", "Ahhh. Toasty.", "Brrrr.", 0),
  V("Silent Sister", "Hooded rogue", HOOD_ROGUE, 3, VK_BUYER, IT_SLEEP, 2, 20, "...", "", "...(a nod)", "...", 0),
  V("Professor Hollowell", "Owl scholar", WHITE_OWL, 3, VK_QUEST, IT_NONE, 0, 0, "Hoo. I study the patterns of your raids.", "", "", "", 9),
  V("Duchess Gloam", "Lady of shadows", LADY_GOLD, 3, VK_REQUEST, IT_LUCK, 2, 60, "Fortune favours the bold. I am bold.", "Two luck elixirs. The stakes are high.", "Then I shall win everything.", "Fortune is fickle.", 0),
  V("Grizzlebeard", "Old ogre", OGRE, 3, VK_REQUEST, IT_PIE, 3, 30, "OGRE HUNGRY. Ogre also polite.", "THREE PIE. Please.", "OGRE HAPPY.", "Ogre sad. Ogre leave.", 0),
  V("Wren of the Deep", "Moss golem", MOSS_GOLEM, 3, VK_REQUEST, IT_SAGE, 6, 20, "...grinding stone...", "...six sage... for my moss...", "...green... again...", "...grey...", 0),
  V("The Lantern Keeper", "Keeps lanterns", POTION_OLD, 3, VK_SPECIAL, IT_NONE, 0, 0, "Your lights go out at night, don't they?", "", "", "", 10),
  // ---- tier 4: the otherworldly ----
  V("Voidling", "Eldritch client", STARLIT_SHROUD, 4, VK_REQUEST, IT_ELIXIR, 1, 140, "The stars inside my coat are hungry.", "Your rarest creation.", "Delicious. The stars approve.", "The stars will wait. They always wait.", 0),
  V("The Quiet Guest", "Unknown", VIOLET_WRAITH, 4, VK_REQUEST, IT_SLEEP, 1, 40, "May I stand by the fire a moment?", "Something to help me rest.", "Thank you. It has been so long.", "I understand.", 0),
  V("Kaelor", "Crystal knight", CRYSTAL_KNIGHT, 4, VK_REQUEST, IT_AMETHYST, 2, 40, "My armour sings. It has gone flat.", "Two amethysts, to retune it.", "Ah. A perfect fifth.", "I shall clank off-key.", 0),
  V("Sorrowind", "Tall wraith", TALL_WRAITH, 4, VK_REQUEST, IT_ECTO, 3, 40, "I collect what the night leaves behind.", "Three jars of ectoplasm.", "Mmm. Vintage.", "The night will provide.", 0),
  V("Seraphine", "Sorceress", SORCERESS, 4, VK_QUEST, IT_NONE, 0, 0, "You've grown powerful. Let's see how much.", "", "", "", 11),
  V("Whisker", "Purple cat", PURPLE_CAT, 4, VK_BUYER, IT_NONE, 1, 30, "Mrrp. I've come to judge your shop.", "", "Mrrp. Acceptable.", "Mrrp. Not today.", 0),
  V("The Watcher's Child", "Eye of the deep", EYE_SPIDER, 4, VK_REQUEST, IT_EYE, 1, 50, "We see you. We like what we see.", "One watching eye. For a sibling.", "Now we all see.", "We will look elsewhere.", 0),
  V("Gargolith", "Gargoyle, retired", GARGOYLE, 4, VK_REQUEST, IT_WING, 1, 50, "Lost a wing in the war. Long story.", "A gargoyle wing. Any size.", "I shall perch again!", "Ground-bound, then.", 0),
  V("Old Ember", "Fire elemental", EMBER_ELEMENTAL, 4, VK_REQUEST, IT_FIRETONIC, 3, 60, "Don't worry. I'm mostly contained.", "Three fire tonics. Snacks.", "CRACKLE. Delicious.", "I'll eat a forest.", 0),
  // ---- tier 5: from beyond ----
  V("The Last Regular", "Familiar stranger", GREY_MAGUS, 5, VK_REQUEST, IT_ELIXIR, 1, 200, "You know me by now.", "Whatever you think I need.", "Exactly right. As always.", "Next time, then. There's always a next time.", 0),
  V("Vorthax the Unbound", "A dragon, visiting", PURPLE_DRAGON, 5, VK_REQUEST, IT_RUBY, 2, 160, "I come in peace. Mostly. Today.", "Two dragon rubies. Do not ask.", "You may keep your tower. For now.", "Pity. I liked this tower.", 0),
  V("Frostmother", "White dragon", WHITE_DRAGON, 5, VK_REQUEST, IT_FROSTSHARD, 3, 140, "Such a warm little shop.", "Three frost shards. My hoard is melting.", "Cold. Perfect. Thank you.", "Then I will make it cold myself.", 0),
  V("The Hollow Saint", "Starlit shroud", STARLIT_SHROUD, 5, VK_QUEST, IT_NONE, 0, 0, "The door you keep. Do you know what's behind it?", "", "", "", 12),
  V("The Beholden", "Eye from beyond", EYE_TENTACLE, 5, VK_REQUEST, IT_STARSTONE, 2, 150, "WE HAVE TRAVELLED VERY FAR.", "TWO STARSTONES. FOR THE JOURNEY HOME.", "WE WILL TELL THE STARS OF YOU.", "WE WILL WAIT. WE ARE GOOD AT WAITING.", 0),
};
const int VISITOR_COUNT = sizeof(VISITORS) / sizeof(VISITORS[0]);

const QuestDef QUESTS[] = {
  {"", "", "", 0, 0, 0, 0, 0, 0, 0},
  // 1
  {"The Harvest Fair", "The fair needs a centrepiece. Bring 3 pumpkin pies within 4 days and the town will remember.",
   "Splendid! The town is in your debt. Here, the deed to the old field beside your garden.", IT_PIE, 3, 4, QR_PLOTS, 3, 40, 30},
  // 2
  {"Hubb's Remedy", "My knees, child. Bring me 2 healing draughts in 3 days and I'll teach you a better brew.",
   "There. Now listen close: a feather, a sunbloom, a bit of quartz. That's luck, bottled.", IT_HEAL, 2, 3, QR_RECIPE, IT_LUCK, 20, 20},
  // 3 special: Hopwick's seeds
  {"Hopwick's Seed Cart", "Seeds from far away! Five rare seeds for 30 gold?", "Pleasure! Ears up!", IT_NONE, 0, 0, QR_SEEDS, 5, 30, 5},
  // 4
  {"A Witch's Wager", "Bet you can't brew me 2 sleep syrups by the day after tomorrow. Loser pays.",
   "Hmph. Fine brewing. Here's your winnings, and a tip: keep a spore mine by your door.", IT_SLEEP, 2, 2, QR_GOLD, 0, 60, 25},
  // 5
  {"The Fairy Ring", "The ring needs feeding: 4 glowcaps in 5 days, and the deep wood will open its paths to you.",
   "The ring hums. The deep paths are open, little tall one.", IT_GLOWCAP, 4, 5, QR_GOLD, 0, 30, 40},
  // 6
  {"Cauldron Upgrade", "Bring me 3 quartz and I'll fit your cauldron with a second chamber. Brews twice as fast!",
   "Tick, tick, whirr. Done! Faster than you can say 'explosion'.", IT_QUARTZ, 3, 5, QR_GOLD, 0, 0, 30},
  // 7 special: the courier
  {"A Sealed Letter", "A letter: 'Wizard - something big comes on the fifth night. Prepare. - A friend.'", "", IT_NONE, 0, 0, QR_GOLD, 0, 0, 5},
  // 8
  {"The Waking Wood", "The old wood stirs. Bring 2 mandrakes in 4 days to quiet it, and I'll teach you frost.",
   "The wood sleeps again. Take this - the cold is a friend if you know its name.", IT_MANDRAKE, 2, 4, QR_SPELL, SP_FROST, 40, 50},
  // 9
  {"Patterns in the Dark", "Hoo. Bring me 3 skulls within 4 days. I will study them, and tell you where the raids come from.",
   "Hoo! Fascinating. The raids follow the portal's pulse. Have this: a stronger wall design.", IT_SKULL, 3, 4, QR_KEEP, 1, 50, 50},
  // 10 special: lanterns
  {"The Lantern Keeper", "For 80 gold I'll light lanterns around your keep. Monsters hate a well-lit path.", "Let there be light.", IT_NONE, 0, 0, QR_GOLD, 0, 80, 10},
  // 11
  {"Seraphine's Test", "Bring me a luck elixir and a fire tonic in 3 days. Pass, and I'll show you lightning.",
   "Not bad. Hold out your hand - feel that? That's lightning, learning your name.", IT_LUCK, 1, 3, QR_SPELL, SP_LIGHTNING, 60, 80},
  // 12
  {"Behind the Door", "Bring me an Elixir of Ages within 6 days. Then I will tell you what you guard.",
   "You guard the last door between the woods and what's beyond. Keep it well, keeper.", IT_ELIXIR, 1, 6, QR_GOLD, 0, 500, 200},
};
const int QUEST_COUNT = sizeof(QUESTS) / sizeof(QUESTS[0]);

#define E(nm, sp, tier, hp, spd, dmg, ab, drop, dc, note, boss) {nm, SPR_CH_##sp, tier, hp, spd, dmg, ab, drop, dc, note, boss}
const EnemyDef ENEMIES[] = {
  // tier 0
  E("Slime", SLIME, 0, 14, 22, 2, EA_SPLIT, IT_ECTO, 0.10f, "Splits in two when it pops.", false),
  E("Goblin", GOBLIN, 0, 16, 30, 3, EA_NONE, IT_BONE, 0.20f, "Pointy, greedy, plentiful.", false),
  E("Sneak Goblin", GOBLIN_B, 0, 12, 44, 2, EA_THIEF, IT_NONE, 0, "Goes for your gold, then runs.", false),
  E("Crow", CROW, 0, 8, 52, 1, EA_FLY, IT_FEATHER, 0.35f, "Flies over walls and snares.", false),
  // tier 1
  E("Skeleton", SKELETON, 1, 30, 26, 4, EA_NONE, IT_BONE, 0.45f, "Sturdy. Rattles.", false),
  E("Bone Spearman", BONE_SPEAR, 1, 26, 24, 4, EA_RANGED, IT_BONE, 0.40f, "Throws spears at you from range.", false),
  E("Pumpkin Head", PUMPKIN_HEAD, 1, 22, 28, 12, EA_EXPLODE, IT_PUMPKIN, 0.4f, "Explodes. Keep it away from the door.", false),
  E("Bat Imp", BAT_IMP, 1, 14, 50, 3, EA_FLY, IT_EMBER, 0.15f, "A flying nuisance.", false),
  E("Hooded Goblin", HOOD_GOBLIN, 1, 22, 34, 3, EA_SABOTEUR, IT_SKULL, 0.10f, "Disarms traps as it passes.", false),
  // tier 2
  E("Wraith", WRAITH, 2, 34, 30, 5, EA_GHOST, IT_ECTO, 0.5f, "Drifts through barricades. Snares can't hold it.", false),
  E("Bramble", BRAMBLE, 2, 70, 16, 6, EA_REGEN, IT_TWIGS, 0.6f, "Slow, tough, and it grows back.", false),
  E("Ghoul", GHOUL, 2, 32, 46, 5, EA_NONE, IT_SKULL, 0.30f, "Fast and hungry.", false),
  E("Dark Skeleton", DARK_SKELETON, 2, 60, 24, 6, EA_ARMOR, IT_SKULL, 0.30f, "Armoured: half damage from traps.", false),
  E("Red Imp", RED_IMP, 2, 26, 46, 4, EA_FLY, IT_EMBER, 0.40f, "Flies, burns.", false),
  E("Snapjaw Wild", SNAP_PLANT, 2, 40, 20, 8, EA_NONE, IT_SEED_NIGHT, 0.25f, "The impolite cousins.", false),
  // tier 3
  E("Gargoyle", GARGOYLE, 3, 80, 30, 8, EA_FLY, IT_WING, 0.30f, "A flying stone tank.", false),
  E("Horned Demon", HORNED_DEMON, 3, 110, 24, 10, EA_NONE, IT_HORN, 0.25f, "Big, angry, horned.", false),
  E("Ember Elemental", EMBER_ELEMENTAL, 3, 70, 26, 8, EA_BURN, IT_EMBER, 0.6f, "Burns traps it walks over.", false),
  E("Tall Wraith", TALL_WRAITH, 3, 60, 26, 6, EA_HEAL, IT_ECTO, 0.5f, "Heals the creatures near it.", false),
  E("Eye Spider", EYE_SPIDER, 3, 56, 36, 7, EA_RANGED, IT_EYE, 0.30f, "Spits from a distance.", false),
  // tier 4
  E("Red Demon", RED_DEMON, 4, 140, 26, 12, EA_SUMMON, IT_HORN, 0.4f, "Calls imps out of the ground.", false),
  E("Bone Knight", BONE_KNIGHT, 4, 180, 22, 14, EA_ARMOR, IT_SKULL, 0.5f, "Heavily armoured.", false),
  E("Violet Ghost", VIOLET_GHOST, 4, 90, 34, 10, EA_GHOST, IT_ECTO, 0.6f, "Passes through everything.", false),
  E("Ice Golem", ICE_GOLEM, 4, 220, 16, 16, EA_FREEZE, IT_FROST, 0.6f, "Freezes defences it touches.", false),
  E("Crystal Knight", CRYSTAL_KNIGHT, 4, 200, 24, 14, EA_ARMOR, IT_AMETHYST, 0.5f, "Shining, relentless.", false),
  // bosses
  E("Grumbelly the Ogre", OGRE, 0, 260, 18, 18, EA_NONE, IT_RUBY, 0.0f, "BOSS: smashes everything in its path.", true),
  E("The Mossback Colossus", MOSS_GOLEM, 1, 420, 14, 22, EA_REGEN, IT_MANDRAKE, 1.0f, "BOSS: regrows, summons brambles.", true),
  E("Stonegrim", STONE_GOLEM, 2, 600, 15, 26, EA_ARMOR, IT_MOONSTONE, 1.0f, "BOSS: armoured, slams the ground.", true),
  E("Vorthax the Violet", PURPLE_DRAGON, 3, 800, 22, 30, EA_FLY, IT_RUBY, 1.0f, "BOSS: a dragon. Flies, breathes fire.", true),
  E("The Watcher Beyond", EYE_TENTACLE, 4, 1000, 16, 34, EA_BEAM, IT_STARSTONE, 1.0f, "BOSS: its gaze burns lines across the ground.", true),
  E("Frostmother Unbound", WHITE_DRAGON, 4, 1300, 22, 36, EA_FREEZE, IT_STARSTONE, 1.0f, "BOSS: freezes the keep itself.", true),
};
const int ENEMY_COUNT = sizeof(ENEMIES) / sizeof(ENEMIES[0]);

const DefenceDef DEFENCES[DF_COUNT] = {
  {"Thorn Snare", IT_SNARE, SPR_W_BUSH_SPIKY, 0, 12, "Slows and scratches. 12 uses."},
  {"Fire Rune", IT_FIRERUNE, SPR_W_RUG_PURPLE, 0, 3, "A burst of fire when stepped on. 3 uses."},
  {"Ward Totem", IT_WARD, SPR_W_STATUE_BLUE, 60, 0, "Shoots arcane bolts. Can be broken."},
  {"Frost Shard", IT_FROSTSHARD, SPR_W_CRYSTAL_TINY, 50, 0, "Slows everything near it."},
  {"Barricade", IT_BARRICADE, SPR_W_CRATE_SMALL, 80, 0, "Blocks the path until broken."},
  {"Spore Mine", IT_SPOREMINE, SPR_W_TOADSTOOL, 0, 1, "A poison cloud. Single use."},
};

const SpellDef SPELLS[SP_COUNT] = {
  {"Fireball", 20, 3.0f, "Tap a spot: it explodes there.", SPR_I_EMBER},
  {"Frost Nova", 25, 6.0f, "Freezes everything around you.", SPR_I_FROST_CRYSTAL},
  {"Chain Lightning", 30, 5.0f, "Tap a creature: lightning leaps between them.", SPR_I_STAR_CHARM},
  {"Familiar", 35, 20.0f, "A black cat fights beside you for a while.", SPR_I_VOODOO},
};

const ResearchDef RESEARCH[RS_COUNT] = {
  {"More garden plots", "Clear ground for three more plots.", 60, IT_LOG, 4, 2, 255},
  {"More shelves", "Two more shelves in the shop.", 80, IT_LOG, 3, 2, 255},
  {"Stone walls", "The keep door takes more punishment.", 100, IT_QUARTZ, 2, 3, 255},
  {"Twin cauldron", "Brews finish twice as fast.", 120, IT_AMBER, 2, 3, 255},
  {"Fireball", "Learn the fireball spell.", 50, IT_EMBER, 2, 1, 255},
  {"Frost Nova", "Learn the frost nova spell.", 120, IT_FROST, 2, 4, RS_FIREBALL},
  {"Chain Lightning", "Learn chain lightning.", 200, IT_AMETHYST, 2, 6, RS_FROST},
  {"Summon Familiar", "A black cat who fights for you.", 260, IT_FEATHER, 4, 7, RS_FIREBALL},
  {"Sharper bolts", "Your basic bolt hits harder.", 90, IT_QUARTZ, 2, 3, 255},
  {"Deeper well", "More mana, and it refills faster.", 110, IT_MOONFLOWER, 3, 4, 255},
  {"Keep lanterns", "Lit paths: creatures move slower near the keep.", 140, IT_AMBER, 3, 5, 255},
  {"Path to the deep wood", "Clear the overgrown path deeper into the forest.", 90, IT_TWIGS, 6, 3, 255},
  {"Path to the crystal hollow", "Find the way to the hollow where crystals grow.", 180, IT_LOG, 6, 6, RS_DEEPWOOD},
};

int renownForLevel(int level) {
  if (level <= 1) return 0;
  return 20 * (level - 1) * level;   // 40, 120, 240, 400, 600 ...
}
