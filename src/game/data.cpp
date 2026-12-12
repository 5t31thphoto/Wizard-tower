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
  // ---- 0.5: the barrow downs ----
  {"Earthstar", I(EARTHSTAR), CAT_MAT, 10, "A puffball that splits open into a star and sits on the leaf-mould, breathing."},
  {"Scarlet Elf Cup", I(ELF_CUP), CAT_MAT, 9, "A red cup of a mushroom. Elves drink the dew out of it, if you believe that."},
  {"Wolfsbane", I(WOLFSBANE), CAT_MAT, 12, "Aconite. Hooded blue flowers, deadly root. Hecate's own plant."},
  {"Black Hellebore", I(HELLEBORE), CAT_MAT, 12, "White flower, black root, blooms at midwinter. The old cure for madness."},
  {"Yew Sprig", I(YEW), CAT_MAT, 10, "From the churchyard tree that lives a thousand years. Poison, and protection."},
  {"Elf-Shot", I(ELF_SHOT), CAT_MAT, 16, "A flint arrowhead from the barrows. Fairies shot them at cattle, they say."},
  {"Wolfsbane Seed", I(SEED_WOLFSBANE), CAT_SEED, 4, "Plant it where nothing else will grow. Wash your hands after."},
  {"Hellebore Seed", I(SEED_HELLEBORE), CAT_SEED, 4, "Sown in the dark of the year. Flowers when it pleases."},
  // ---- 0.5: the later work ----
  {"Oak-Gall Ink", I(INK), CAT_BREW, 22, "Black ink that bites into the page and stays there a thousand years."},
  {"Wolfsbane Draught", I(WOLF_DRAUGHT), CAT_BREW, 46, "Keeps the wolf inside a man at the full moon. One spoon. Not two."},
  {"Hellebore Purge", I(PURGE), CAT_BREW, 52, "Clears the head of anything living in it. Sometimes including the owner."},
  {"Flying Ointment", I(OINTMENT), CAT_BREW, 64, "Rub it on and a witch can fly. Or thinks she did. Hard to tell from inside."},
  {"Elixir of Mars", I(MARS), CAT_BREW, 70, "Iron nerve, hot blood, short temper. Brewed on Tuesday, Mars's day."},
  {"Black Mirror", I(MIRROR), CAT_BREW, 88, "Dark polished stone. Dr Dee talked to angels through one. Mostly, they listened."},
  {"Stoneskin Draught", I(STONESKIN), CAT_BREW, 76, "Skin like a cathedral wall, for a day. Sitting down is difficult."},
  {"Alkahest", I(ALKAHEST), CAT_BREW, 110, "The universal solvent. Dissolves anything. Nobody knows what to keep it in."},
  {"The Red Stone", I(RED_STONE), CAT_BREW, 300, "The philosopher's stone, or near enough. Lead to gold. Use sparingly."},
  {"Lych Lantern", I(LYCH), CAT_CHARM, 48, "Night defence, beside the path. The light that walks before a funeral."},
  {"Barrow Sentinel", I(SENTINEL), CAT_CHARM, 60, "Night defence, beside the path. A tomb guardian: slow to wake, hits hard."},
  // ---- 0.6: the river, the fen, the mid-realm ----
  {"Willow Bark", I(WILLOW), CAT_MAT, 4, "Chew it for a headache. Every hedge doctor knows it. So do the willows."},
  {"Watermint", I(MINT), CAT_MAT, 3, "Grows with its feet in the river. Cools a fever and sweetens a breath."},
  {"River Pearl", I(PEARL), CAT_MAT, 18, "From the mussels in the gravel. Small, grey-pink, and patient as stone."},
  {"Kingfisher Feather", I(KINGFISHER), CAT_MAT, 12, "The halcyon's blue. While it nests, they say, the waters lie calm."},
  {"Sundew", I(SUNDEW), CAT_MAT, 14, "A little red bog plant that catches flies in dew. Sweet, and not to them."},
  {"Bog Myrtle", I(BOGMYRTLE), CAT_MAT, 8, "Sweet gale. Keeps the midges off and the ale bitter."},
  {"Bog Iron", I(BOGIRON), CAT_MAT, 16, "Iron the fen grows by itself, in rusty lumps under the peat."},
  {"Wisp-Light", I(WISPLIGHT), CAT_DROP, 24, "What's left of a will-o'-the-wisp: cold light in a jar. It sulks."},
  {"Bell Bronze", I(BELLBRONZE), CAT_DROP, 40, "From the drowned church's bell. Ring it and the whole fen goes quiet."},
  {"Nightglass", I(NIGHTGLASS), CAT_DROP, 30, "Dark glass from the Mid-Realm. It shows the room behind you, not in front."},
  {"Heart of Night", I(NIGHTHEART), CAT_DROP, 200, "It beats, slowly, when nobody is looking at it."},
  {"Willow-Bark Draught", I(WILLOW_DRAUGHT), CAT_BREW, 20, "For aches, fevers and the morning after. Tastes like a riverbank."},
  {"Halcyon Charm", I(HALCYON), CAT_CHARM, 44, "Kingfisher blue in amber, with a river pearl. Sailors pay well for calm seas."},
  {"Ros Solis", I(ROS_SOLIS), CAT_BREW, 66, "Sundew cordial: 'dew of the sun'. Old queens took it for the heart."},
  // ---- 0.7: the still-room, the lost and found, the keeper before ----
  // herbs, finds and the realm's own stuff
  {"Mugwort", I(MUGWORT), CAT_MAT, 3, "Roman soldiers put it in their sandals to march further. It works on wizards."},
  {"Wormwood", I(WORMWOOD), CAT_MAT, 6, "Bitter as anything on earth. Fleas hate it. So do worms, hence the name."},
  {"Henbane", I(HENBANE), CAT_MAT, 9, "Kills hens, numbs teeth, and once went into strong ale. The law had views."},
  {"Poppy Heads", I(POPPY), CAT_MAT, 8, "White poppy heads, dried till they rattle. Boiled down, they let pain sleep."},
  {"Mistletoe", I(MISTLETOE), CAT_MAT, 14, "Grows on the old oaks, now and then. The druids cut it with a golden sickle."},
  {"Fern Seed", I(FERN_SEED), CAT_MAT, 16, "Gather it on Midsummer Eve and you walk unseen. Ferns don't have seeds."},
  {"Elderberries", I(ELDERBERRIES), CAT_MAT, 4, "Ask the Elder Mother before you pick. Rob made from them cures a winter cough."},
  {"Amethyst Deceiver", I(DECEIVER), CAT_MAT, 12, "Bright violet when it's fresh. Grey when it dries. Hence the name."},
  {"Bog Oak", I(BOG_OAK), CAT_MAT, 20, "Oak that drowned in the fen three thousand years ago. Black, and hard as iron."},
  {"Hag Stone", I(HAG_STONE), CAT_MAT, 15, "A pebble the river wore a hole through. Look through the hole and see true."},
  {"Starcap", I(STARCAP), CAT_MAT, 26, "A mushroom of the Mid-Realm. The spots on its cap are lit from inside."},
  {"Golden Bough", I(GOLDEN_BOUGH), CAT_MAT, 90, "Mistletoe gone to gold. The old poets say it pays your way out of the dark."},
  {"Star Jelly", I(STAR_JELLY), CAT_MAT, 34, "Clear jelly found where a shooting star came down. Smells like a struck match."},
  {"Carbuncle", I(CARBUNCLE), CAT_MAT, 70, "A red stone that shines in the dark. Noah lit the ark with one, they say."},
  {"Emerald", I(EMERALD), CAT_MAT, 60, "Green as new leaves. Hermes wrote the whole secret of alchemy on one, they say."},
  // what the new creatures leave
  {"Wolf's Tooth", I(WOLF_TOOTH), CAT_DROP, 14, "From a winter wolf. Hung round a baby's neck, it helps the teeth come through."},
  {"Shaggy Pelt", I(PELT), CAT_DROP, 36, "Off the Grey Man of the fells. Grey at a distance. Brown up close. Warm through."},
  {"Dragon's Blood", I(DRAGONS_BLOOD), CAT_DROP, 30, "A wyrmling's blood, bottled before it sets. It dries to a red resin."},
  {"Grave Linen", I(GRAVE_LINEN), CAT_DROP, 22, "A winding-sheet from the drowned churchyard, stained green by the peat."},
  {"Mimic's Lock", I(MIMIC_LOCK), CAT_DROP, 40, "The lock off a hungry cache's lid. It still snaps at fingers."},
  // seed
  {"Mugwort Seed", I(SEED_MUGWORT), CAT_SEED, 6, "Two days, and it'll grow in any old corner."},
  {"Wormwood Seed", I(SEED_WORMWOOD), CAT_SEED, 10, "Three days. Give it a plot to itself; it sours the soil."},
  {"Poppy Seed", I(SEED_POPPY), CAT_SEED, 14, "White poppy. Three days to a nodding head."},
  {"Henbane Seed", I(SEED_HENBANE), CAT_SEED, 16, "Four days. Wear gloves when you pick it."},
  // lost things: they end up in the Mid-Realm, and somebody always comes asking
  {"Corn Dolly", I(CORN_DOLLY), CAT_DROP, 25, "Plaited from the last sheaf of harvest. A farm keeps one until spring."},
  {"Book of Hours", I(BOOK_OF_HOURS), CAT_DROP, 45, "A lady's prayer book, gilded, with hares running round the margins."},
  {"Little Brass Key", I(BRASS_KEY), CAT_DROP, 30, "A small key worn smooth. It belongs to something. Everything does."},
  {"Old Map", I(OLD_MAP), CAT_DROP, 35, "A map of the shire, a hundred years old. Something about it is odd."},
  {"Astrolabe", I(ASTROLABE), CAT_DROP, 70, "Brass rings for measuring the stars. Still set to one night, long ago."},
  {"Brass Spyglass", I(SPYGLASS), CAT_DROP, 55, "A beacon-watcher's glass, dented at the big end."},
  {"Hazel Rod", I(HAZEL_ROD), CAT_DROP, 20, "A forked hazel stick, black at the grip. It twitches over water."},
  {"Company Colours", I(COLOURS), CAT_DROP, 50, "A green banner with a gold device. Soldiers would die for it. Some did."},
  {"Armillary Sphere", I(ARMILLARY), CAT_DROP, 90, "Brass rings round a little earth: the heavens, made small."},
  // the cauldron's new work
  {"Traveller's Salve", I(TRAVELLERS_SALVE), CAT_BREW, 18, "Mugwort and vervain in goose fat, for the feet. A legion's worth of miles."},
  {"Dream Pillow", I(DREAM_PILLOW), CAT_BREW, 20, "A sachet of mugwort and myrtle. Sleep on it and see who you'll marry."},
  {"Elder Rob", I(ELDER_ROB), CAT_BREW, 18, "Elderberries boiled thick with watermint. For coughs, colds and grizzling."},
  {"Hag-Stone Charm", I(HAGSTONE_CHARM), CAT_CHARM, 30, "A holed stone on rowan and red thread. For the bedpost, or the stable door."},
  {"Wolf-Tooth Charm", I(WOLFTOOTH_CHARM), CAT_CHARM, 30, "A wolf's tooth and a bead of amber, on a cord. For teething babies."},
  {"Wormwood Bitters", I(BITTERS), CAT_BREW, 26, "Wormwood steeped in aqua vitae. Settles a stomach. Unsettles the tongue."},
  {"Syrup of Poppies", I(POPPY_SYRUP), CAT_BREW, 34, "Poppy heads boiled down with elderberry. For a cough that won't let you sleep."},
  {"Oil of Henbane", I(HENBANE_OIL), CAT_BREW, 36, "A drop on the gum and the tooth stops hurting. Two drops and so does everything."},
  {"Gruit", I(GRUIT), CAT_BREW, 40, "What went in ale before hops: bog myrtle, mugwort, and a pinch of henbane."},
  {"Glamour", I(GLAMOUR), CAT_BREW, 50, "Fairy glamour: you look like who you meant to be. For one evening."},
  {"All-Heal", I(ALL_HEAL), CAT_BREW, 58, "The druids' mistletoe cure. Mends you, and the keep door, all at once."},
  {"Fern-Seed Charm", I(FERNSEED_CHARM), CAT_CHARM, 46, "Fern seed and an owl's feather. Use it, and the creatures lose sight of you."},
  {"Dragon's-Blood Ink", I(DRAGON_INK), CAT_BREW, 60, "The reddest ink there is. For rubrics, sigils, and contracts that hold."},
  {"Witch Post", I(WITCH_POST), CAT_CHARM, 60, "Carved bog oak with a cross cut in. Set by the hearth, it bars the chimney."},
  {"Mummia", I(MUMMIA), CAT_BREW, 70, "Apothecaries sold mummia for bruises for four hundred years. Don't ask."},
  {"Laudanum", I(LAUDANUM), CAT_BREW, 90, "Paracelsus's own painkiller: poppy, pearl and amber. Measured by the drop."},
  {"Fell Mantle", I(MANTLE), CAT_CHARM, 110, "A cloak of the Grey Man's pelt, clasped in bog iron. No cold gets through."},
  {"Star Wormwood", I(STAR_WORMWOOD), CAT_BREW, 100, "'And the name of the star is called Wormwood.' Bitter, cold and bright."},
  {"Carbuncle Lamp", I(CARBUNCLE_LAMP), CAT_CHARM, 140, "Use in the Mid-Realm: for that trip it shows the way to the rift and the caches."},
  {"Mimic Strongbox", I(STRONGBOX), CAT_CHARM, 150, "A bog-oak box with a mimic's lock. It bites anyone without the key."},
  {"Emerald Tablet", I(EMERALD_TABLET), CAT_CHARM, 220, "'As above, so below.' Hermes' secret, cut in emerald and inked in red."},
  {"Quintessence", I(QUINTESSENCE), CAT_BREW, 180, "The fifth essence, distilled again. Starlight you can drink."},
  {"Homunculus", I(HOMUNCULUS), CAT_BREW, 260, "A little man grown in a flask from mandrake. Paracelsus said he'd done it."},
  {"Seal of Solomon", I(SEAL), CAT_CHARM, 200, "Use at night or in the wild: every creature in sight kneels for a while."},
  {"Elixir Vitae", I(ELIXIR_VITAE), CAT_BREW, 400, "The elixir of life. Fall in the Mid-Realm with one, and it picks you up. Once."},
  {"The Last Lamp", I(LAST_LAMP), CAT_CHARM, 600, "Lit in a tower window, it shows anyone lost in the Mid-Realm the way home."},
  // keepsake
  {"The Keeper's Keys", I(KEEPERS_KEYS), CAT_KEEP, 0, "Iron keys on a ring. One for every door in the keep, and one more."},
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
  "The old thinkers said there were four elements, plus a fifth that the stars are made of: aether. I catch it with foxfire for the light and moonwort for the moon. It refills my magic after dark.",
  "An old sleeping-drink surgeons gave before they cut. Two things go in: belladonna for the sleep, and a dreaming bolete for the dreams that come with it. It works too well, so I measure every spoon.",
  "Brewed while Jupiter, the planet of good fortune, is high. St John's wort for the sun, an owl feather for wisdom, rock crystal to hold it all. It doesn't make you lucky so much as make luck easier to find.",
  "A fire spirit, bottled: a salamander lily and a live ember, steeped in aqua vitae. A spoonful keeps a soldier warm in a blizzard. Uncork it at something nasty and it burns.",
  "A love potion, brewed on a Friday, Venus's day. Myrtle was her own plant; St John's wort and amber warm it up. It can't make anyone love anyone. It makes people notice what was already there.",
  "A collyrium is an eye-wash. Ectoplasm, moonwort and a ground knucklebone: a few drops and you can see the spirits around you. Some people find that comforting. Most don't.",
  "Drinkable gold. Alchemists spent their lives chasing it: it's said to turn back the years. It takes a mandrake, a moonstone and a dragon's stone. Only my oldest customers can pay for it.",
  "A hollow pumpkin with vervain smouldering inside. The smoke clears a room, and the glow tells small spirits the house is spoken for. Simple and honest. The village loves them.",
  "Latin for 'dead head': the black muck left in the pot when a brew goes wrong. Painters make a brown from it. Goblins and toads buy it. I try not to make too much.",
  "A cure-all against poison, famous since Roman times. The real recipe calls for sixty-odd ingredients. Mine uses three: mandrake root, a little belladonna, and aqua vitae to carry them. It works.",
  "The strangest cure I know: you rub it on the blade that cut you, not on the cut, and the wound heals. Vervain and amber, ground with dust from a skull. Doctors argued about it for a hundred years. Knights still buy it.",
  "Rowan twigs and hawthorn haws for the thorns, a knucklebone for the bone, all corked in a bottle and buried by the door. Curse the house and the curse snags in the thorns and goes home to whoever sent it.",
  "'Water of life'. Apple spirit run through the still three times, till it's strong enough to burn. On its own it warms you. In the cauldron it carries other things' power.",
  "In the old story, the god Hermes gave Odysseus a flower called moly, so the witch Circe's spells couldn't touch him. Mine is one sun herb and one moon herb: St John's wort and moonwort. It breaks charms the same way.",
  "A candle that burns blue and keeps sleepers asleep while it's lit. Amber for the wax, belladonna for the sleep, and a skull to stand it in. Burglars used to want them. I sell them only to people I trust. Mostly.",
  // ---- charms for the night ----
  "A night defence: set it on the creatures' path. Blackthorn and hawthorn wound together. Whatever steps in gets stuck, and scratched.",
  "A night defence, set on the path. Kenaz is the old torch-rune. Feed it a salamander ember and a bead of amber to hold the heat, and it bursts into flame under anything that steps on it.",
  "A night defence, set beside the path. A herm is a boundary marker, an old way of saying 'this land is guarded'. Mine is oak heartwood set with rock crystal and a moonstone. It strikes whatever is closest to the door.",
  "A night defence, set beside the path. A splinter of rimestone, woken up with foxfire so the cold spreads. Everything near it slows down, as if wading through snow.",
  "A night defence, set on the path. A fence of rowan stakes. Night creatures would rather walk round rowan than through it, so it bends their route. If there's no way round, they chew.",
  "A night defence, set beside the path. A censer is a bowl for burning incense. This one burns three mushrooms instead: fly agaric, a dreaming bolete and an inkcap. The cloud settles on anything passing.",
  "A sigil is a magic sign. This one is hammered out of star-iron, set with amethyst and bound with an owl feather. At night it calls the sky down on every creature in sight. Save it for the worst nights.",
  // ---- keepsakes ----
  "No name, black wax. It warns that something big comes on the fifth night. I wish I knew who sent it.",
  "It points to whatever you've lost. Lately it points at the portal.",
  "The sand runs upward on Tuesdays. I've stopped trying to understand it.",
  "A clockwork heart. It ticks. Sometimes it ticks in time with mine, and I don't care for that.",
  "Mostly blank, but pages fill themselves in as I learn things. This journal might be part of it.",
  // ---- 0.5: the barrow downs ----
  "A mushroom that splits open into a star and puffs out its spores when rain hits it. Old herbals called them stars fallen to earth. "
  "They grow on the barrows, and on a spawn log just as happily.",
  "A small red cup of a mushroom that grows on fallen sticks in winter. Country folk say the elves drink dew from them. "
  "Good for the blood, and for anything you want to look a bit more alive.",
  "Also called aconite, or monk's hood for the shape of the flower. Every bit of it is poison. "
  "The Greeks said it grew where Cerberus drooled. It's for wolves, and for things that only look like wolves.",
  "A white flower that blooms in the dead of winter, on a root as black as soot. "
  "The Greeks cured madness with it. It clears the head of anything that shouldn't be in there.",
  "Yews grow on barrows and in churchyards and can live for thousands of years. Every part is poison but the berry's flesh. "
  "Bows are made of it, and coffins. It stands between the living and the dead.",
  "Little flint arrowheads that turn up near the old barrows. People thought fairies shot them, and a sick cow was 'elf-shot'. "
  "They're older than any fairy story.",
  "Wolfsbane seed. It grows in poor ground and doesn't mind the shade. Give it four days.",
  "Black hellebore seed. Slow to wake, five days in the ground, but it comes up whatever the weather.",
  // ---- 0.5: the later work ----
  "Proper ink, the kind that bites into the page and stays for a thousand years. "
  "Mine is two inkcaps melted down and thickened with oak heartwood. Scholars and spell-writers never have enough.",
  "For people who change at the full moon, and the people who live with them. "
  "Wolfsbane holds the wolf back, vervain keeps the drinker calm, and moonwort knows when the moon is due.",
  "The Greeks sent madmen to an island where hellebore grew. My purge is black hellebore and St John's wort, carried in aqua vitae. "
  "It shifts fits, fevers, and things that have moved into someone's head.",
  "The witches' salve from the old trial records: belladonna, wolfsbane, and an owl feather to show it the way. "
  "Rub it on at night and you fly to the sabbat. The scholars say you only dream it.",
  "Brewed on a Tuesday, Mars's day. A demon's horn for nerve, a salamander ember for heat, a scarlet elf cup for blood. "
  "Soldiers love it. Their sergeants don't.",
  "Dr Dee, the old Queen's astrologer, talked to angels through a black stone mirror. "
  "Mine is elf-shot flint ground dark, with a moonstone and a watching eye in the backing. It shows what's coming.",
  "A gargoyle's pinion, a yew sprig and aqua vitae. For a day your skin goes hard as church stone. "
  "Arrows bounce off. So do hugs. Knights drink it before tournaments.",
  "Paracelsus wrote of a liquid that dissolves anything at all: the alkahest. "
  "It takes draconite, black hellebore and aqua vitae. The trouble is finding a bottle it won't eat.",
  "The end of the Great Work: the philosopher's stone. Drinkable gold, star-iron, and an earthstar to tie heaven to the ground. "
  "Every alchemist who ever lived wanted one.",
  "A night defence. The lantern at a churchyard gate lights the dead on their way. "
  "Mine is yew and foxfire round a knucklebone. When it flares, everything near it stops dead for a moment.",
  "A night defence. The barrow-builders set guardians at their tombs. "
  "This one is oak heartwood and rock crystal, with elf-shot for arrows. Slow, but it reaches a long way.",
  // ---- 0.6: the river, the fen, the mid-realm ----
  "The bark of the white willow, which grows along every river. Chewed or steeped, it takes away pain and fever. "
  "Doctors found what's in it much later and put it in pills.",
  "Mint that grows with its feet in the river. Steep it for a fever, chew it before a long talk. It spreads like gossip.",
  "Freshwater mussels in the river gravel sometimes grow a pearl. It takes years and most are lumpy. "
  "A round one is worth a lot, and a lumpy one is still worth something.",
  "The Greeks called the kingfisher the halcyon. They said that while it nested, the gods kept the sea calm. "
  "That's where 'halcyon days' comes from. Its feathers keep a little of that calm.",
  "A tiny red plant in the fen that catches flies with drops of sticky dew. The old name was ros solis, 'dew of the sun'. "
  "Made into a cordial, it was good for the heart.",
  "Sweet gale, a shrub that grows in wet ground. It smells of resin and keeps midges away. "
  "Brewers put it in ale before anyone used hops.",
  "Iron that collects in fen water and settles into rusty lumps under the peat. People were smelting it before anyone dug a mine. "
  "Good for tools, nails, and anything that has to bite.",
  "A will-o'-the-wisp is a marsh light that leads travellers into the bog. Beat one and a little of its light stays behind. "
  "It's cold and steady, and it never quite stops sulking.",
  "The fen church sank one winter with its bell still in the tower. The creatures there carry pieces of it. "
  "Bell metal keeps its ring for ever, and evil things don't like the sound.",
  "Glass from the Mid-Realm, beyond the portal. Look into it and you see what's behind you. "
  "Useful in lenses, and in charms against being followed.",
  "The great creatures of the Mid-Realm carry these. It's warm, and it beats very slowly. "
  "I've decided not to ask whose it is.",
  "Willow bark for the pain, watermint for the fever, vervain for the nerves. "
  "The plainest remedy in my book and the one I sell most of. It works.",
  "A kingfisher feather and a river pearl, set in amber. Sailors and ferrymen buy it for calm water. "
  "It also calms a house, which is more use most days.",
  "Ros solis: sundew steeped in aqua vitae, with a wisp's light to make it shine. "
  "Old courts drank it for the heart and for courage. It's sweet, and much stronger than it tastes.",
  // ---- 0.7 ----
  // herbs, finds and the realm's own stuff
  "A grey-green weed that grows on every roadside. Romans marching to the edge of the world tucked it in their sandals against tired feet. "
  "It's the dream herb, too: under a pillow it makes dreams vivid. Brewers used it in ale before anyone grew hops.",
  "The bitterest plant there is. Strewn on a floor it drives out fleas, steeped in a cordial it drives out worms, and it keeps moths out of a linen chest. "
  "In the Bible a falling star is called Wormwood, because it turned the waters bitter.",
  "A sticky, foul-smelling plant with pale flowers veined in purple. The name means 'bane of hens'. "
  "A drop of its oil numbs a toothache. Brewers once put it in strong ale, until laws were passed about that. Treat it the way you treat belladonna.",
  "The seed heads of the white poppy, dried until they rattle. Boiled into a syrup they quiet a cough and bring sleep. "
  "Paracelsus made his laudanum from them. Physicians have leaned on the poppy for three thousand years, and it still earns its place.",
  "A green parasite that lives high in trees, with sticky white berries. On an oak it's rare, and the druids held that kind sacred: they cut it with a golden sickle and called it all-heal. "
  "A mistletoe dart killed the god Balder, so it isn't all kindness.",
  "Ferns have no seeds, which puzzled the old herbalists. They decided the seed must be invisible, so whoever carried it would be too. "
  "It's really the brown dust on the backs of the hart's-tongue ferns in the hollow. It still works on the creatures, oddly.",
  "The elder grows by water and by old cottages. Country folk say an old woman lives in it, the Elder Mother, and you ask her leave before taking anything. "
  "The berries cook down into rob, the thick syrup every grandmother keeps for coughs.",
  "A small, bright violet mushroom that goes dull and grey as it dries, so it fools collectors who come back for it later. "
  "Harmless to eat. In a brew it lends whatever you're making the knack of looking like something else.",
  "When the fen was forest, oaks fell into the water and the peat kept them. "
  "Thousands of years later they come up black as coal and hard as iron. Carvers make jewellery of it. I make posts and boxes that nothing gets through.",
  "A stone the river has worn a hole through. Look through the hole, they say, and you see fairies as they really are. "
  "Hung by a bed it keeps off the night-hag, who sits on sleepers' chests. Hung in a stable it stops witches riding the horses at night.",
  "A mushroom from the Mid-Realm, where there's no sun to grow toward. "
  "It feeds on light instead and keeps a little in its cap. It will grow on a spawn log here, which surprised us both.",
  "In the old Roman poem, the hero Aeneas couldn't go down into the land of the dead, or come back up, without a golden bough from a sacred tree. "
  "I'd thought it was poetry. Then I found one in the Mid-Realm, gold to the last leaf.",
  "Country people find clear jelly on the grass after a night of shooting stars, and call it star jelly, or rot of the stars. "
  "It comes, I can now tell you, from the skyjellies of the Mid-Realm. It holds starlight the way a sponge holds water.",
  "The old name for a deep red garnet, and the old books swear it glows in the dark. "
  "This one does. They form where the cinder giants of the Mid-Realm cool. One story has Noah hanging one in the ark to see by.",
  "A stone the colour of spring. The legend goes that Hermes Trismegistus, the father of alchemy, cut the whole secret of the Work into a tablet of emerald. "
  "They turn up in the Mid-Realm's caches, among the things people have lost.",
  // what the new creatures leave
  "Winter wolves come down off the fells in a hard frost, and their teeth are what's left after. "
  "Mothers once hung a wolf's tooth round a teething baby's neck: a wolf's teeth are the strongest there are, so the child's would come through strong.",
  "The Grey Man is a tall shape seen in mist on the high fells. "
  "Walkers who hear his footsteps run without knowing why. His coat looks grey from far off and brown up close, and no cold gets through it.",
  "Apothecaries sell a red resin called dragon's blood. Usually it comes from a tree. "
  "Mine comes from a wyrmling and dries to the same red. It makes the reddest ink there is, and contracts written in it are very hard to wriggle out of.",
  "The fen church buried its dead in linen winding-sheets, and the peat kept them. "
  "Now the sheets walk at night, with the dead still in them. What's left after is old, strong linen, stained green. Apothecaries want it. I don't ask what for.",
  "Some of the chests in the Mid-Realm aren't chests. When one of those is beaten, its lock is all that keeps its temper. "
  "Fit it to a box and the box bites anyone who opens it without the key.",
  // seed
  "Mugwort grows anywhere, so it hardly needs a garden. Two days to a crop.",
  "Three days in the ground. Wormwood puts something bitter into the soil, so it's happiest on its own.",
  "Three days to flowers, and the heads follow. Hopwick sells the seed and doesn't ask what for.",
  "Four days. Every part of henbane is poison, so I handle the heads with gloves on.",
  // lost things: they end up in the Mid-Realm, and somebody always comes asking
  "At harvest the last sheaf is plaited into a doll, so the spirit of the corn has somewhere to live over winter. "
  "In spring it goes into the first furrow. A farm that loses its corn dolly worries about the next harvest.",
  "A book of prayers for each hour of the day, painted by hand for somebody rich. "
  "This one has a blue cover and hares running round the margins. Someone said these prayers every night for a very long time.",
  "A small brass key, the kind for a box rather than a door. "
  "It turned up in the Mid-Realm, where lost things go. Somewhere there's a box it opens, and somebody wondering.",
  "A map of the shire drawn a century ago, rolled tight. The village is there, and the wood, and the river. "
  "Where the keep should be there's no tower. Somebody drew a door, standing on its own in a field.",
  "An astrolabe measures how high the stars stand, to tell the time and where in the world you are. "
  "This one is Flemish work, set to one particular night. It fell out of somebody's window and never hit the ground.",
  "A brass telescope, the kind beacon-watchers use to spot fires on far hills. Somebody dropped it on a hillside, and it went wherever lost things go.",
  "A dowser walks with a forked hazel stick until it twitches, then digs there for water. "
  "This one is worn black at the grip from years of use. It still twitches. Sometimes over water.",
  "A company's colours are its flag: what the soldiers rally to, and the worst thing to lose. "
  "These are green with a gold device, river-stained. Somebody lost them holding a bridge.",
  "Rings of brass that show how the heavens turn round the earth. "
  "Scholars teach the stars with them. This one went missing from a rooftop, and its rings have been turned since. Something's been using it.",
  // the cauldron's new work
  "For feet that have walked too far. Two sprigs of mugwort for the old Roman trick, vervain to heal, worked into goose fat. "
  "Drovers, pilgrims and pedlars buy it by the pot.",
  "A little linen bag of mugwort, the dream herb, and myrtle, Venus's plant. "
  "Slept on, it brings clear dreams, and on St Agnes' Eve a girl dreams of the man she'll marry. I make no promises about who turns up.",
  "Rob is an old word for a fruit syrup boiled thick. "
  "Elderberries for the cough, watermint to cool the fever. Every house with children wants a jar of it by November.",
  "A hag stone threaded on rowan with red thread. By a bed it keeps the night-hag off sleepers' chests. "
  "By a stable door it stops whatever has been riding the horses all night and leaving them lathered.",
  "Two old teething cures on one cord: a wolf's tooth so the teeth come through strong, and a bead of amber to chew on. "
  "It's what grandmothers ask for. Grandmothers are usually right.",
  "Wormwood steeped in apple spirit. A spoonful before dinner settles the stomach and shifts anything living in it. "
  "It tastes like regret. That's how you know it's working.",
  "Poppy heads boiled with elderberries for sweetness, the way the old physicians made it. "
  "A spoon at bedtime quiets a cough and brings sleep. Doctors ask for it, and I sell it to doctors.",
  "Henbane and willow bark steeped in oil. The barbers who pulled teeth used it to numb the gum: willow for the ache, henbane for the numbness. "
  "It's poison by the spoonful, so it goes out by the drop.",
  "Before hops, ale was flavoured with gruit, a mix of herbs: bog myrtle for the bitter, mugwort for the 'mug', and a careful pinch of henbane, which made strong ale a good deal stronger. "
  "The new brewers use hops. The old ones miss gruit.",
  "Glamour is fairy magic: it doesn't change a thing, only how it looks. Amethyst deceiver because it fools the eye, moonwort for the moonlight, myrtle so people like what they see. "
  "It wears off at dawn, like most things done by candlelight.",
  "The druids called mistletoe all-heal. Mine is one sprig with two of vervain. "
  "At night or out in the wild it mends me completely, and at night it puts the keep door back together too. By day it mends the lame.",
  "'We have the receipt of fern-seed, we walk invisible,' says a thief in an old play. "
  "Fern seed, and an owl feather for silence. Used at night or out in the wild, the creatures lose sight of me for a little while.",
  "Dragon's blood worked into oak-gall ink. Monks paint the red letters in prayer books with it, sorcerers draw sigils, and certain parties insist on it for contracts, because a clause in dragon's blood can't be got round.",
  "In old moorland farmhouses a carved oak post stood by the hearth with a cross cut into it, so no witch could come down the chimney. "
  "Mine is bog oak three thousand years old, bound with rowan. Nothing comes down that chimney.",
  "For centuries apothecaries sold mummia, a black powder meant to come from ancient tombs. "
  "Mostly it was boiled pitch and lies. Mine is grave linen from the fen and a shaving of bog oak. It does heal bruises. I'd rather not think about why.",
  "Paracelsus called it laudanum, 'a thing to be praised', and claimed it could bring back the nearly dead. "
  "Poppy heads, a river pearl and amber, steeped a long time. It's the strongest painkiller I make, and I make it carefully.",
  "The Grey Man's pelt, with a salamander ember stitched into the lining and a bog-iron clasp. "
  "Fell guides and hill shepherds wear them through the worst winters. The Grey Man, I'm told, takes it as a compliment.",
  "Wormwood and star jelly in aqua vitae: the bitterest thing on earth with the sweetest thing from the sky. "
  "Folk from the Mid-Realm have never tasted bitter. It shocks them. They keep coming back for more.",
  "A carbuncle, a wisp's cold light and a ring of bell bronze, in a lantern. "
  "Lit in the Mid-Realm it does what wisps only pretend to: shows the true way. For that trip I can see where the rift is, and every cache.",
  "Bog oak that won't split, bog iron that won't bend, and a mimic's lock that still has its temper. "
  "Whoever opens it without the key loses a fingertip and learns something. Treasurers love them.",
  "The Emerald Tablet is the oldest text in alchemy: fourteen lines said to hold the whole secret of the Work, beginning 'as above, so below'. "
  "I cut them into an emerald, with a moonstone for the heavens and dragon's-blood ink in the letters.",
  "The philosophers' fifth element, purer than any aether tincture: aether, a starcap's light and star jelly, distilled together. "
  "The creatures of the Mid-Realm, who have no stars, would give a great deal for a bottle.",
  "Paracelsus wrote that a little man could be grown in a sealed flask in forty days. "
  "Most people assumed he was drunk. With a mandrake, aqua vitae and a heart of night to keep it warm, it works. It waves at me. I wave back.",
  "King Solomon, the stories say, wore a ring with a seal that commanded every demon and spirit. "
  "Mine is star-iron set with a carbuncle, the sign drawn in dragon's-blood ink. Raised, it makes everything out there stop and kneel.",
  "Every alchemist who chased gold was really chasing this. Drinkable gold, a starcap, and the golden bough that brings the living back out of the dark. "
  "Carry one into the Mid-Realm, and if I fall in there, I get up again instead of being thrown out.",
  "The lamp a keeper keeps in the tower window. A carbuncle lamp, a golden bough and a heart of night, lit together, give a light that reaches all the way into the Mid-Realm, so whatever is lost in there can find its way out.",
  // keepsake
  "Edmund Wyvil's keys, handed over at last. One for every door in the keep, and one I haven't found a lock for. "
  "I think I know which door it's for. I think I'll leave it where it is.",
};

// The cauldron. Ingredients follow the old associations: vervain and hawthorn for healing, the
// nightshades for sleep, Jupiter's herbs for luck, Venus's for love, and the tria prima of the
// Great Work at the top.
const Recipe RECIPES[] = {
  // out, n, ingredients, counts, level, minutes
  {IT_HEAL, 1, {IT_SAGE, IT_REDBERRY, 0}, {2, 1, 0}, 1, 30, ST_CAULDRON},                       // Vulnerary Balm
  {IT_LANTERN, 1, {IT_PUMPKIN, IT_SAGE, 0}, {1, 1, 0}, 1, 40, ST_BENCH},                     // Smudge Lantern
  {IT_SNARE, 1, {IT_TWIGS, IT_REDBERRY, 0}, {2, 1, 0}, 1, 20, ST_BENCH},                     // Blackthorn Snare
  {IT_BARRICADE, 1, {IT_LOG, IT_TWIGS, 0}, {2, 1, 0}, 1, 20, ST_BENCH},                      // Rowan Palisade
  {IT_AQUAVITAE, 1, {IT_APPLE, 0, 0}, {2, 0, 0}, 2, 30, ST_STILL},                           // Aqua Vitae
  {IT_WITCHBOTTLE, 1, {IT_TWIGS, IT_BONE, IT_REDBERRY}, {1, 1, 1}, 2, 30, ST_BENCH},         // Witch Bottle
  {IT_SLEEP, 1, {IT_VIOLETCAP, IT_NIGHTBERRY, 0}, {1, 1, 0}, 2, 30, ST_CAULDRON},               // Dwale
  {IT_MANA, 1, {IT_GLOWCAP, IT_MOONFLOWER, 0}, {1, 1, 0}, 2, 30, ST_STILL},                  // Aether Tincture
  {IT_SPOREMINE, 1, {IT_REDCAP, IT_VIOLETCAP, IT_TANCAP}, {1, 1, 1}, 2, 25, ST_BENCH},       // Puffball Censer
  {IT_WEAPONSALVE, 1, {IT_SKULL, IT_SAGE, IT_AMBER}, {1, 1, 1}, 3, 35, ST_CAULDRON},            // Weapon-Salve
  {IT_THERIAC, 1, {IT_MANDRAKE, IT_NIGHTBERRY, IT_AQUAVITAE}, {1, 1, 1}, 3, 45, ST_CAULDRON},  // Theriac
  {IT_FIRERUNE, 1, {IT_EMBER, IT_AMBER, 0}, {1, 1, 0}, 3, 30, ST_BENCH},                     // Kenaz Rune
  {IT_FIRETONIC, 1, {IT_FIREBLOOM, IT_EMBER, IT_AQUAVITAE}, {1, 1, 1}, 3, 35, ST_STILL},     // Salamander Tincture
  {IT_WARD, 1, {IT_QUARTZ, IT_MOONSTONE, IT_LOG}, {1, 1, 1}, 4, 45, ST_BENCH},               // Hermetic Ward
  {IT_LUCK, 1, {IT_SUNBLOOM, IT_FEATHER, IT_QUARTZ}, {1, 1, 1}, 4, 40, ST_CAULDRON},            // Jovial Elixir
  {IT_MOLY, 1, {IT_SUNBLOOM, IT_MOONFLOWER, 0}, {1, 1, 0}, 4, 35, ST_CAULDRON},                 // Moly
  {IT_FROSTSHARD, 1, {IT_FROST, IT_GLOWCAP, 0}, {1, 1, 0}, 5, 35, ST_BENCH},                 // Rime Shard
  {IT_LOVE, 1, {IT_GRAPES, IT_SUNBLOOM, IT_AMBER}, {1, 1, 1}, 5, 45, ST_CAULDRON},              // Philtre of Venus
  {IT_CORPSECANDLE, 1, {IT_SKULL, IT_AMBER, IT_NIGHTBERRY}, {1, 1, 1}, 5, 40, ST_BENCH},     // Corpse Candle
  {IT_GHOSTBREW, 1, {IT_ECTO, IT_MOONFLOWER, IT_BONE}, {1, 1, 1}, 6, 50, ST_CAULDRON},          // Ghostsight Collyrium
  {IT_STARFALL, 1, {IT_STARSTONE, IT_AMETHYST, IT_FEATHER}, {1, 1, 1}, 8, 60, ST_ATHANOR},     // Star-Iron Sigil
  {IT_ELIXIR, 1, {IT_MANDRAKE, IT_MOONSTONE, IT_RUBY}, {1, 1, 1}, 9, 90, ST_ATHANOR},          // Aurum Potabile
  // ---- 0.5 ----
  {IT_INK, 1, {IT_TANCAP, IT_LOG, 0}, {2, 1, 0}, 7, 30, ST_CAULDRON},                           // Oak-Gall Ink
  {IT_WOLFDRAUGHT, 1, {IT_WOLFSBANE, IT_SAGE, IT_MOONFLOWER}, {1, 1, 1}, 10, 45, ST_CAULDRON},  // Wolfsbane Draught
  {IT_LYCH, 1, {IT_YEW, IT_GLOWCAP, IT_BONE}, {1, 1, 1}, 11, 40, ST_BENCH},                  // Lych Lantern
  {IT_PURGE, 1, {IT_HELLEBORE, IT_SUNBLOOM, IT_AQUAVITAE}, {1, 1, 1}, 12, 50, ST_CAULDRON},    // Hellebore Purge
  {IT_SENTINEL, 1, {IT_ELFSHOT, IT_LOG, IT_QUARTZ}, {1, 1, 1}, 13, 50, ST_BENCH},             // Barrow Sentinel
  {IT_OINTMENT, 1, {IT_NIGHTBERRY, IT_WOLFSBANE, IT_FEATHER}, {1, 1, 1}, 14, 55, ST_CAULDRON},  // Flying Ointment
  {IT_MARS, 1, {IT_HORN, IT_EMBER, IT_ELFCUP}, {1, 1, 1}, 15, 55, ST_CAULDRON},                 // Elixir of Mars
  {IT_MIRROR, 1, {IT_ELFSHOT, IT_MOONSTONE, IT_EYE}, {1, 1, 1}, 16, 70, ST_ATHANOR},          // Black Mirror
  {IT_STONESKIN, 1, {IT_WING, IT_YEW, IT_AQUAVITAE}, {1, 1, 1}, 17, 60, ST_CAULDRON},          // Stoneskin Draught
  {IT_ALKAHEST, 1, {IT_RUBY, IT_HELLEBORE, IT_AQUAVITAE}, {1, 1, 1}, 18, 80, ST_STILL},     // Alkahest
  {IT_REDSTONE, 1, {IT_ELIXIR, IT_STARSTONE, IT_EARTHSTAR}, {1, 1, 1}, 20, 120, ST_ATHANOR},  // The Red Stone
  // ---- 0.6 ----
  {IT_WILLOWDRAUGHT, 1, {IT_WILLOW, IT_MINT, IT_SAGE}, {1, 1, 1}, 4, 30, ST_CAULDRON},         // Willow-Bark Draught
  {IT_HALCYON, 1, {IT_KINGFISHER, IT_PEARL, IT_AMBER}, {1, 1, 1}, 5, 40, ST_BENCH},        // Halcyon Charm
  {IT_ROSSOLIS, 1, {IT_SUNDEW, IT_AQUAVITAE, IT_WISPLIGHT}, {1, 1, 1}, 12, 50, ST_STILL},  // Ros Solis
  // ---- 0.7 ----
  {IT_TRAVELSALVE, 1, {IT_MUGWORT, IT_SAGE, 0}, {2, 1, 0}, 2, 25, ST_CAULDRON},
  {IT_DREAMPILLOW, 1, {IT_MUGWORT, IT_GRAPES, 0}, {1, 1, 0}, 3, 20, ST_BENCH},
  {IT_ELDERROB, 1, {IT_ELDERBERRY, IT_MINT, 0}, {2, 1, 0}, 4, 30, ST_CAULDRON},
  {IT_HAGCHARM, 1, {IT_HAGSTONE, IT_TWIGS, 0}, {1, 1, 0}, 5, 20, ST_BENCH},
  {IT_BITTERS, 1, {IT_WORMWOOD, IT_AQUAVITAE, 0}, {2, 1, 0}, 7, 35, ST_STILL},
  {IT_TOOTHCHARM, 1, {IT_WOLFTOOTH, IT_AMBER, 0}, {1, 1, 0}, 7, 25, ST_BENCH},
  {IT_POPPYSYRUP, 1, {IT_POPPY, IT_ELDERBERRY, 0}, {2, 1, 0}, 8, 40, ST_CAULDRON},
  {IT_HENBANEOIL, 1, {IT_HENBANE, IT_WILLOW, 0}, {1, 1, 0}, 9, 40, ST_CAULDRON},
  {IT_GLAMOUR, 1, {IT_DECEIVER, IT_MOONFLOWER, IT_GRAPES}, {1, 1, 1}, 10, 45, ST_CAULDRON},
  {IT_ALLHEAL, 1, {IT_MISTLETOE, IT_SAGE, 0}, {1, 2, 0}, 11, 45, ST_CAULDRON},
  {IT_FERNCHARM, 1, {IT_FERNSEED, IT_FEATHER, 0}, {1, 1, 0}, 12, 40, ST_BENCH},
  {IT_GRUIT, 1, {IT_BOGMYRTLE, IT_MUGWORT, IT_HENBANE}, {1, 1, 1}, 12, 40, ST_BENCH},
  {IT_REDINK, 1, {IT_DRAGONBLOOD, IT_INK, 0}, {1, 1, 0}, 13, 40, ST_CAULDRON},
  {IT_WITCHPOST, 1, {IT_BOGOAK, IT_TWIGS, 0}, {1, 2, 0}, 15, 50, ST_BENCH},
  {IT_MUMMIA, 1, {IT_GRAVELINEN, IT_BOGOAK, 0}, {2, 1, 0}, 16, 55, ST_CAULDRON},
  {IT_LAUDANUM, 1, {IT_POPPY, IT_PEARL, IT_AMBER}, {2, 1, 1}, 19, 60, ST_STILL},
  {IT_MANTLE, 1, {IT_PELT, IT_EMBER, IT_BOGIRON}, {1, 1, 1}, 20, 60, ST_BENCH},
  {IT_STARWORMWOOD, 1, {IT_WORMWOOD, IT_STARJELLY, IT_AQUAVITAE}, {1, 1, 1}, 21, 60, ST_STILL},
  {IT_CARBLAMP, 1, {IT_CARBUNCLE, IT_WISPLIGHT, IT_BELLBRONZE}, {1, 1, 1}, 22, 70, ST_BENCH},
  {IT_STRONGBOX, 1, {IT_MIMICLOCK, IT_BOGOAK, IT_BOGIRON}, {1, 1, 1}, 23, 70, ST_BENCH},
  {IT_TABLET, 1, {IT_EMERALD, IT_REDINK, IT_MOONSTONE}, {1, 1, 1}, 24, 80, ST_BENCH},
  {IT_QUINTESSENCE, 1, {IT_STARJELLY, IT_MANA, IT_STARCAP}, {1, 1, 1}, 25, 80, ST_STILL},
  {IT_HOMUNCULUS, 1, {IT_MANDRAKE, IT_NIGHTHEART, IT_AQUAVITAE}, {1, 1, 1}, 26, 100, ST_ATHANOR},
  {IT_SEAL, 1, {IT_STARSTONE, IT_CARBUNCLE, IT_REDINK}, {1, 1, 1}, 27, 90, ST_ATHANOR},
  {IT_ELIXIRVITAE, 1, {IT_GOLDENBOUGH, IT_ELIXIR, IT_STARCAP}, {1, 1, 1}, 28, 120, ST_ATHANOR},
  {IT_LASTLAMP, 1, {IT_CARBLAMP, IT_GOLDENBOUGH, IT_NIGHTHEART}, {1, 1, 1}, 30, 150, ST_ATHANOR},
};
const int RECIPE_COUNT = sizeof(RECIPES) / sizeof(RECIPES[0]);

const LogCrop LOG_CROPS[] = {
  {IT_REDCAP, SPR_W_MUSHROOM_RED_S, 2}, {IT_TANCAP, SPR_W_MUSHROOM_TAN, 2}, {IT_GLOWCAP, SPR_W_MUSHROOM_PURPLE, 3},
  {IT_VIOLETCAP, SPR_W_MUSHROOM_GREY, 3}, {IT_EARTHSTAR, SPR_W_MUSHROOM_PALE, 3}, {IT_ELFCUP, SPR_W_MUSHROOM_RED2, 3},
  {IT_DECEIVER, SPR_W_MUSHROOM_LILAC, 3}, {IT_STARCAP, SPR_W_CRYSTAL_FLOWER, 4},   // 0.7
};
const int LOG_CROP_COUNT = sizeof(LOG_CROPS) / sizeof(LOG_CROPS[0]);

const CropDef CROPS[] = {
  {IT_SEED_SAGE, IT_SAGE, 2, SPR_W_HERB_LEAFY, 3},
  {IT_SEED_PUMPKIN, IT_PUMPKIN, 4, SPR_W_PUMPKIN_LANTERN, 2},
  {IT_SEED_MOON, IT_MOONFLOWER, 3, SPR_W_HERB_WHITE, 2},
  {IT_SEED_NIGHT, IT_NIGHTBERRY, 3, SPR_W_BUSH_TEALBERRY, 3},
  {IT_SEED_GLOW, IT_GLOWCAP, 3, SPR_W_MUSHROOM_PURPLE, 2},
  {IT_SEED_FIRE, IT_FIREBLOOM, 4, SPR_W_FLOWER_PINK, 2},
  {IT_SEED_WOLF, IT_WOLFSBANE, 4, SPR_W_HERB_BLUE, 2},
  {IT_SEED_HELL, IT_HELLEBORE, 5, SPR_W_FLOWER_WHITE, 2},
  // 0.7: the still-room herbs
  {IT_SEED_MUGWORT, IT_MUGWORT, 2, SPR_W_HERB_TALL, 3},
  {IT_SEED_WORMWOOD, IT_WORMWOOD, 3, SPR_W_HERB_TALL_B, 2},
  {IT_SEED_POPPY, IT_POPPY, 3, SPR_W_FLOWER_S, 2},
  {IT_SEED_HENBANE, IT_HENBANE, 4, SPR_W_HERB_FLOWER, 2},
};
const int CROP_COUNT = sizeof(CROPS) / sizeof(CROPS[0]);
int cropForSeed(int seed) { for (int i = 0; i < CROP_COUNT; i++) if (CROPS[i].seed == seed) return i; return 0; }

const NodeDef NODES[] = {
  // name, sprite, item, min, max, extra item, extra chance, zone, chop, days to regrow
  // Every kind gets at least two spots in its zone (world.cpp deals them out evenly).
  {"Fallen rowan", SPR_W_STUMP, IT_TWIGS, 2, 3, IT_AMBER, 0.08f, 0, false, 2},
  {"Old oak", SPR_W_TREE_OAK, IT_LOG, 1, 2, IT_FEATHER, 0.20f, 0, true, 3, IT_MISTLETOE, 0.10f},
  {"Vervain", SPR_W_HERB_LEAFY, IT_SAGE, 1, 3, IT_SEED_SAGE, 0.25f, 0, false, 2},
  {"Fly agarics", SPR_W_MUSHROOM_RED_S, IT_REDCAP, 1, 3, IT_TANCAP, 0.4f, 0, false, 2},
  {"Inkcaps", SPR_W_MUSHROOM_TAN, IT_TANCAP, 1, 3, IT_REDCAP, 0.25f, 0, false, 2},
  {"Fairy thorn", SPR_W_BUSH_REDBERRY, IT_REDBERRY, 2, 3, IT_NONE, 0, 0, false, 2},
  {"Old apple tree", SPR_W_BUSH_APPLE, IT_APPLE, 1, 3, IT_SEED_PUMPKIN, 0.15f, 0, false, 2},
  {"Myrtle", SPR_W_BUSH_BERRY, IT_GRAPES, 1, 2, IT_NONE, 0, 0, false, 2},
  {"Foxfire log", SPR_W_MUSHROOM_PURPLE, IT_GLOWCAP, 1, 2, IT_SEED_GLOW, 0.2f, 1, false, 2},
  {"Dreaming boletes", SPR_W_MUSHROOM_GREY, IT_VIOLETCAP, 1, 2, IT_GLOWCAP, 0.15f, 1, false, 2},
  {"Belladonna", SPR_W_BUSH_TEALBERRY, IT_NIGHTBERRY, 1, 2, IT_SEED_NIGHT, 0.2f, 1, false, 2},
  {"Moonwort", SPR_W_HERB_WHITE, IT_MOONFLOWER, 1, 2, IT_SEED_MOON, 0.2f, 1, false, 2},
  {"Mandrake mound", SPR_W_HERB_REED, IT_MANDRAKE, 1, 1, IT_NONE, 0, 1, false, 3},
  {"Mossy rock", SPR_W_ROCK_MOSS, IT_QUARTZ, 1, 1, IT_AMBER, 0.2f, 1, true, 3},
  {"Amber stump", SPR_W_STUMP_B, IT_AMBER, 1, 1, IT_TWIGS, 0.5f, 1, true, 3},
  {"Amethyst cluster", SPR_W_CRYSTAL_PURPLE, IT_AMETHYST, 1, 1, IT_QUARTZ, 0.3f, 2, true, 3},
  {"Moonstone spire", SPR_W_CRYSTAL_BLUE, IT_MOONSTONE, 1, 1, IT_NONE, 0, 2, true, 3},
  {"Rimestone", SPR_W_CRYSTAL_GREEN, IT_FROST, 1, 1, IT_NONE, 0, 2, true, 3},
  {"St John's wort", SPR_W_HERB_YELLOW, IT_SUNBLOOM, 1, 2, IT_NONE, 0, 2, false, 2},
  {"Salamander lilies", SPR_W_FLOWER_PINK, IT_FIREBLOOM, 1, 2, IT_SEED_FIRE, 0.2f, 2, false, 2},
  // the barrow downs (RS_BARROW)
  {"Earthstars", SPR_W_MUSHROOM_PALE, IT_EARTHSTAR, 1, 2, IT_NONE, 0, 3, false, 2},
  {"Scarlet elf cups", SPR_W_MUSHROOM_RED2, IT_ELFCUP, 1, 2, IT_NONE, 0, 3, false, 2},
  {"Wolfsbane", SPR_W_HERB_BLUE, IT_WOLFSBANE, 1, 2, IT_SEED_WOLF, 0.2f, 3, false, 2},
  {"Black hellebore", SPR_W_FLOWER_WHITE, IT_HELLEBORE, 1, 2, IT_SEED_HELL, 0.2f, 3, false, 2},
  {"Barrow yew", SPR_W_PINE_SMALL, IT_YEW, 1, 2, IT_NONE, 0, 3, true, 3},
  {"Barrow stones", SPR_W_ROCK_E, IT_ELFSHOT, 1, 1, IT_QUARTZ, 0.3f, 3, true, 3},
  {"Fallen star", SPR_W_CRYSTAL_TINY, IT_STARSTONE, 1, 1, IT_RUBY, 0.12f, 3, true, 6},
  // the river (0.6)
  {"White willow", SPR_W_TREE_ROUND, IT_WILLOW, 1, 2, IT_NONE, 0, 4, true, 3},
  {"Watermint", SPR_W_HERB_GREEN, IT_MINT, 1, 3, IT_NONE, 0, 4, false, 2},
  {"Mussel bed", SPR_W_ROCK_S, IT_PEARL, 1, 1, IT_NONE, 0, 4, false, 4},
  {"Kingfisher bank", SPR_W_ROCK_C, IT_KINGFISHER, 1, 1, IT_MINT, 0.3f, 4, false, 3},
  // the fen (0.6)
  {"Sundew", SPR_W_HERB_TEAL, IT_SUNDEW, 1, 2, IT_NONE, 0, 5, false, 2},
  {"Bog myrtle", SPR_W_BUSH_C, IT_BOGMYRTLE, 1, 3, IT_NONE, 0, 5, false, 2},
  {"Bog iron", SPR_W_ROCK_D, IT_BOGIRON, 1, 1, IT_NONE, 0, 5, true, 3},
  // 0.7: ferns in the hollow, the elder and the shingle by the ford, drowned oak in the fen
  {"Hart's-tongue ferns", SPR_W_HERB_STAR, IT_FERNSEED, 1, 1, IT_MOONFLOWER, 0.15f, 2, false, 3},
  {"Elder by the ford", SPR_W_BUSH_PURPLE, IT_ELDERBERRY, 2, 3, IT_NONE, 0, 4, false, 2},
  {"Shingle bank", SPR_W_ROCK_B, IT_HAGSTONE, 1, 1, IT_PEARL, 0.10f, 4, false, 4},
  {"Bog oak", SPR_W_STUMP_BOG, IT_BOGOAK, 1, 1, IT_BOGIRON, 0.2f, 5, true, 4},
};const int NODE_COUNT = sizeof(NODES) / sizeof(NODES[0]);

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
  V("Reynard", "Fox of fortune", FOX_FOLK, 2, VK_REQUEST, IT_LUCK, 1, 30, "A fox makes his own luck. Tonight he'd like a little help.", "One jovial elixir. There's a card game. There's a goose.", "The goose won't know what hit it.", "Then I'll cheat the honest way.", 0),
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
  // ---- 0.5: more of the village's scholars, for the ink ----
  V("Scrivener Pike", "Copyist", MONOCLE, 3, VK_REQUEST, IT_INK, 2, 30, "The abbey wants forty psalters by Lent and my ink's gone to tea.", "Two bottles of your oak-gall ink?", "Black as a crow's eye. God bless your oak.", "Tea it is. God will have to squint.", 0),
  V("Sister Ermengarde", "Illuminator", APRON_GIRL, 3, VK_BUYER, IT_INK, 1, 12, "I paint the gold letters. Somebody has to do the black ones.", "", "Lovely. It'll outlast the abbey.", "I'll ask the crows for some.", 0),
  // ---- tier 5 (0.5): the barrow downs are open, and word gets around ----
  V("Ulric Grey", "Shepherd", HUNTER, 5, VK_REQUEST, IT_WOLFDRAUGHT, 1, 70, "Lost six ewes this month. Found them. Most of them.", "A wolfsbane draught. It's not for the wolf. It's for my brother.", "He'll sleep in the barn tonight. Locked in. His idea.", "Then I'll sit up with him again. Him and the shears.", 0),
  V("Hob Underhill", "Barrow-digger", SMALL_DWARF, 5, VK_REQUEST, IT_EARTHSTAR, 3, 40, "Dug into the long barrow on the hill. Wish I hadn't.", "Three earthstars, for the toll. You don't dig there without paying.", "They'll let me out the other end now. Probably.", "In I go with empty pockets, then. Tell my wife.", 0),
  V("Gethin", "Fletcher", YOUNG_HERO, 5, VK_REQUEST, IT_YEW, 4, 40, "Longbows want yew, and every churchyard I ask says no.", "Four sprigs of barrow yew? It grows straighter on the dead.", "Good wood. I won't ask what it's been drinking.", "Ash bows, then. They'll do. They won't do well.", 0),
  V("Old Puckle", "Mushroom-folk", BROWNCAP, 5, VK_BUYER, IT_ELFCUP, 1, 30, "Don't look at me like that. We're cousins, more or less.", "", "Ooh, a red one. Don't tell my mother.", "Back under the leaves, then.", 0),
  V("Widow Harrow", "Sheep farmer", BRAID_RANGER, 5, VK_QUEST, IT_NONE, 0, 0, "It's my boy, wizard. And it's the moon.", "", "", "", 13),
  // ---- tier 6: the downs' own people come up the road ----
  V("Brother Caddoc", "Exorcist", BEAK_MASK, 6, VK_REQUEST, IT_PURGE, 2, 90, "Three possessions this week. One of them was a goose.", "Two hellebore purges. The goose won't take it. The farmer will.", "Out it comes. Mind your shoes.", "Prayer, then. It takes longer and they bite.", 0),
  V("Sabine", "Witch of the hill", GREEN_WITCH, 6, VK_REQUEST, IT_OINTMENT, 1, 90, "We meet on the hill at the dark of the moon. My broom's gone soft.", "A pot of flying ointment? The real stuff, not the Ludlow muck.", "Look up on Friday night. Wave, if you like.", "Walking, then. Uphill. In the dark. Again.", 0),
  V("Captain Ysolde", "Sellsword", SPEAR_KNIGHT, 6, VK_REQUEST, IT_MARS, 1, 90, "My company's been paid to hold a bridge against something big.", "An elixir of Mars. Just the one. For me, not the lads.", "Tuesday's my lucky day now.", "We'll hold it the usual way. Badly.", 0),
  V("Amanita", "Ring dancer", MUSHROOM_GIRL, 6, VK_BUYER, IT_EARTHSTAR, 1, 30, "We dance in the ring till sunrise. I only stopped by for the shoes.", "", "Star-shaped! You know how to treat a girl.", "I'll dance without, then.", 0),
  V("Mother Agnes", "Abbess", PALE_TRAVELER, 6, VK_QUEST, IT_NONE, 0, 0, "I've walked from the abbey, wizard. Our abbot's in the bell tower.", "", "", "", 14),
  V("The Barrow Herald", "Of the hollow hill", DEER_SPIRIT, 6, VK_QUEST, IT_NONE, 0, 0, "The hollow hill sends greetings. And a bill.", "", "", "", 15),
  // ---- tier 7: the last of the road. The masters come to the master ----
  V("Doctor Mortlake", "Scryer", BLUE_MAGE, 7, VK_REQUEST, IT_MIRROR, 1, 140, "I've been talking to an angel through a soup spoon. It isn't ideal.", "A black mirror. The angel's asked me to get a proper one.", "Ah. Much clearer. It says hello.", "Spoon it is. The angel sighs a lot.", 0),
  V("Old Gawen", "Champion of the lists", BIG_BEARD, 7, VK_REQUEST, IT_STONESKIN, 1, 120, "Forty years in the lists. My bones have opinions now.", "A stoneskin draught. Just the one joust, and I'm done.", "I'll lose gracefully. And in one piece.", "One more black eye won't show.", 0),
  V("Magister Vell", "Imperial alchemist", CRYSTAL_SAGE, 7, VK_REQUEST, IT_ALKAHEST, 1, 180, "The Emperor wants the alkahest. The Emperor's flasks have stopped answering.", "A dose of alkahest, and whatever you keep it in.", "Remarkable. My guild will be sick with envy.", "I'll tell him it was stolen. Again.", 0),
  V("Grimalkin", "Queen of cats", BLACK_CAT_BIG, 7, VK_REQUEST, IT_WOLFDRAUGHT, 2, 90, "The village dogs have got ideas above their station.", "Two wolfsbane draughts. Not to cure them. To remind them.", "Good. They'll sit when they're told.", "Then I'll remind them myself.", 0),
  V("Nettle", "Goblin ambassador", GOBLIN_C, 7, VK_BUYER, IT_STONESKIN, 1, 40, "The Goblin King sends regards, and a long list of complaints.", "", "The King will be delighted. Or bite someone.", "The King will hear of this.", 0),
  V("The Red Bird", "Herald of the Work", CARDINAL, 7, VK_QUEST, IT_NONE, 0, 0, "Black, white, yellow, red. You're nearly there, keeper.", "", "", "", 16),
  // ---- 0.7: the Plough, the turnip field, the drove road, the lane ----
  V("Dilly Rudd", "Brews for the Plough", DILLY, 0, VK_REQUEST, IT_MUGWORT, 3, 8, "The Plough's new brewer has gone over to hops. Hops!", "Three bunches of mugwort? It's what the mug in mugwort is for.", "Proper ale by Friday. First jug's yours if you come down.", "Hops it is, then. God help the lot of us.", 0),
  V("Old Neeps", "What Hollis saw", NEEPS, 1, VK_REQUEST, IT_HEAL, 1, 10, "Somebody set a snare in Fenn's turnips. My cousin's still in it.", "A pot of balm, for his leg? He's got six. Five and a bit, now.", "He'll be walking by Sunday. On all the legs he's got left.", "We'll carry him. Turnips are good at sitting still.", 0),
  V("Dunstan", "Drover", DUNSTAN, 1, VK_REQUEST, IT_TRAVELSALVE, 2, 12, "Forty head of cattle to Marrowby market. My feet are walking me.", "Two pots of traveller's salve? Mugwort in the boots, they say.", "Like walking on moss. The cows are jealous.", "Then I'll ride the slowest cow and hope nobody sees.", 0),
  V("Jenny Ladd", "Hopeful", JENNY, 1, VK_REQUEST, IT_DREAMPILLOW, 1, 10, "It's St Agnes' Eve. Whoever you dream of tonight, you marry.", "A dream pillow? I want a proper look at him this time.", "If it's the miller's boy again, I'm bringing it back.", "I'll stay awake and choose one myself, then.", 0),
  V("Molly Coker", "Mother of seven", MOLLY, 1, VK_BUYER, IT_ELDERROB, 1, 6, "Seven children in one cottage, and every one barking like a fox.", "", "Quiet as a church. I'd forgotten what that sounds like.", "I'll put them out in the yard to cough at the hens.", 0),
  V("Ned Tranter", "Carter", CARTER, 1, VK_REQUEST, IT_HAGCHARM, 1, 14, "Every morning my horses are lathered and their manes are plaited.", "Something rides them at night. A hag-stone charm for the stable?", "Dry this morning, manes all loose. And the cat looks guilty.", "I'll sleep in the stable, then. With the pitchfork.", 0),
  V("A Knocker", "From Hamish's shaft", KNOCKER, 2, VK_REQUEST, IT_LANTERN, 2, 16, "Knock knock. Sorry. Habit. We're the ones down Hamish's shaft.", "Two lanterns? The lads up top get lamps. We'd like lamps.", "We'll knock three times tonight. Quietly. That means thank you.", "Dark again. We're used to it. We'd rather not be.", 0),
  V("The Elder Mother", "Lives in the elder by the ford", ELDER_MOTHER, 2, VK_REQUEST, IT_APPLE, 3, 12, "You've had my berries. You didn't ask first. They used to ask.", "An old woman's owed a gift. Three good apples will do.", "Take what you like, then. But ask. It's only manners.", "Then mind your fingers next time you're under my branches.", 0),
  V("Gaffer Hume", "Has a stomach", GAFFER, 3, VK_BUYER, IT_BITTERS, 1, 10, "Sixty years of bacon, and my stomach's finally fighting back.", "", "That's vile. Thank you. It's working already.", "More bacon, then. Fight fire with fire.", 0),
  V("Agnes Pell", "New mother", AGNES, 3, VK_REQUEST, IT_TOOTHCHARM, 1, 16, "She's cutting her first tooth, and the whole lane knows about it.", "A wolf-tooth charm? My gran swore by one. And amber, she said.", "She's chewing it already. Bless her. Bless you.", "Brandy on the gums, like Gran did. Don't tell the vicar.", 0),
  V("Bess Turvey", "Keeps the Plough", BESS, 3, VK_REQUEST, IT_WORMWOOD, 3, 10, "Fleas in the rushes. Two guests left this morning, scratching.", "Three bunches of wormwood? Strew it on the floor and fleas move out.", "Not a flea in the house. The cat's bored stiff.", "I'll put the guests in the barn. They won't notice the difference.", 0),
  V("Doctor Quayle", "Physician", QUAYLE, 4, VK_REQUEST, IT_POPPYSYRUP, 2, 24, "Half the village has the cough. The other half has me.", "Two syrups of poppies? Coughs are worse at night. So am I.", "Sleep, at last. Theirs and mine.", "Hot water and honey, then. And patience, which nobody has.", 0),
  V("Barber Shanks", "Draws teeth", BARBER, 4, VK_REQUEST, IT_HENBANEOIL, 1, 26, "I pull teeth. People scream. It's bad for trade.", "Oil of henbane? A drop on the gum and they hardly feel the pliers.", "Not a squeak. One of them thanked me. Unheard of.", "Back to having a lad bang a drum while I pull, then.", 0),
  V("Prince Florian", "A frog, and happy", FLORIAN, 4, VK_REQUEST, IT_BITTERS, 1, 30, "Every princess in the kingdom wants to kiss me. I like being a frog.", "Something bitter? If I taste foul enough, they'll stop trying.", "Ugh. Revolting. Perfect. No princess will come near me.", "Then it's the bottom of the pond till they've all gone home.", 0),
  V("Lettice Vane", "Of the travelling players", LETTICE, 5, VK_REQUEST, IT_GLAMOUR, 1, 30, "The players open at Marrowby on Friday. I'm the Fairy Queen.", "A glamour? My costume is two bedsheets and a colander.", "They threw flowers. The colander is a crown now. It shines.", "Then I'll act harder. That's what the colander's for.", 0),
  V("Old Owain", "Begs at the abbey gate", OWAIN, 5, VK_REQUEST, IT_ALLHEAL, 1, 36, "Twenty years I've begged at the abbey gate. My leg's the reason.", "They say the druids' all-heal mends anything. Is it true?", "Look at that. Both feet. I'll have to find a job.", "Back to the gate, then. It's a good gate.", 0),
  V("Will Scarlock", "Poacher", SCARLOCK, 6, VK_REQUEST, IT_FERNCHARM, 1, 40, "There's a gamekeeper on the Ferrars estate who never sleeps.", "A fern-seed charm? I hear a man can walk about unseen with one.", "Venison on Sunday. I'll not say where from. Nor will you.", "Rabbits, then. Rabbits don't have gamekeepers.", 0),
  V("Josiah Platt", "Brewer at the Plough", PLATT, 6, VK_BUYER, IT_GRUIT, 1, 20, "Hops were a mistake. Don't tell Dilly I said so.", "", "Gruit. Proper ale again. Don't tell Dilly where I got it.", "Hops it is. I'll drink it with my eyes shut.", 0),
  V("Mr Scrope", "Notary, of no fixed parish", SCROPE, 6, VK_REQUEST, IT_REDINK, 1, 50, "I draw up contracts for certain parties. They insist on red ink.", "Dragon's-blood ink, if you please. Black won't hold the clauses.", "Splendid. Would you care to sign something? No? There's time.", "Pity. We'll use the other red. It's messier.", 0),
  V("Parson Gurney", "Of the drowned church", GURNEY, 6, VK_QUEST, IT_NONE, 0, 0, "Forgive the damp.", "", "", "", 20),
  V("Widow Pudsey", "Lonely farm on the moor", PUDSEY, 7, VK_REQUEST, IT_WITCHPOST, 1, 50, "Since my Harry died, something's been coming down the chimney.", "A witch post? Carved oak, by the hearth. My nan's house had one.", "Nothing's come down the chimney since but soot. Thank you, love.", "I'll keep the fire high and the poker handy.", 0),
  V("Apothecary Gall", "Sells everything", GALL, 7, VK_REQUEST, IT_MUMMIA, 1, 50, "My customers want mummia. I don't ask why. I'd rather you didn't.", "One pot of mummia. Proper stuff, not boiled pitch and lies.", "Lovely. That'll be gone by lunchtime. People are strange.", "Boiled pitch and lies it is, then. They never know.", 0),
  // ---- tier 8 (0.7): the door is open, and folk come asking after what they've lost ----
  V("Jory Ashdown", "The third lad", JORY, 8, VK_REQUEST, IT_SLEEP, 1, 60, "Captain says I've been gone two months. I was gone an afternoon.", "Something to sleep on? I shut my eyes and I'm back on that road.", "Thank you. If I dream, I'll dream of the watch house.", "I'll walk the walls, then. Plenty of practice.", 0),
  V("Marjory Fenn", "Hollis's mother", MARJORY, 8, VK_REQUEST, IT_CORNDOLLY, 1, 60, "Our corn dolly's gone off the mantel. Fenns have kept one since the old king.", "Hollis says you go where lost things end up. Would you look?", "There she is. Bit singed. The harvest will be right now.", "We'll plough without her, then, and hope she doesn't mind.", 0),
  V("Lady Ferrars", "Prays in the chapel ruins", FERRARS, 8, VK_REQUEST, IT_HOURSBOOK, 1, 70, "I've said the same prayer every night for ninety years. I lost my page.", "My book of hours. A blue cover, gold leaf, hares in the margins.", "Compline, at last. Goodnight, keeper. Truly, good night.", "Then I'll begin again at the top. I know it rather well.", 0),
  V("Tom Penhallow", "Has a tin box", TOM, 8, VK_REQUEST, IT_BRASSKEY, 1, 50, "Dad left me his tin box. Said the key would turn up. That was last year.", "A little brass key? Everyone says you find things that are lost.", "It's full of buttons. Every button he ever lost. He said they'd turn up.", "I'll keep the box shut. Maybe that's what he meant.", 0),
  V("Ralph Agas", "Surveyor's apprentice", AGAS, 8, VK_REQUEST, IT_OLDMAP, 1, 60, "I'm mapping the shire. Somebody did it a century ago and lost the map.", "An old map, brown, rolled? It'd save me walking every hedge twice.", "Look: no tower here. Just a door, in a field. Odd thing to draw.", "Every hedge twice, then. My boots will hate you.", 0),
  V("Master Dyce", "Measures the stars", DYCE, 8, VK_REQUEST, IT_ASTROLABE, 1, 80, "My astrolabe fell out of the window the night of the comet. Never landed.", "A brass astrolabe, Flemish work. If it turns up where you go.", "Still set for the comet's night. Not a degree out. Remarkable.", "I'll measure the stars with my thumb, like the ancients.", 0),
  V("Gil Marten", "Watches for beacons", MARTEN, 8, VK_REQUEST, IT_SPYGLASS, 1, 60, "I watch the hills for beacon fires. Lost my glass. Now I watch blurs.", "A brass spyglass, dented at the end? It went missing on the hill.", "There's the abbey. There's a goat on the abbey. Clear as day.", "Squinting it is. If a blur catches fire, I'll shout.", 0),
  V("Diggory Pask", "Well-dowser", DIGGORY, 8, VK_REQUEST, IT_HAZELROD, 1, 50, "Forty wells I found with my hazel rod. Then I lost the rod.", "A forked hazel stick, black at the grip? Couldn't find it. Ironic.", "It's twitching already. There's water under your floor. And something else.", "I'll dig where it looks damp, like any fool.", 0),
  V("Sergeant Mabb", "Of Ysolde's company", MABB, 8, VK_REQUEST, IT_COLOURS, 1, 80, "We held the bridge. We lost the colours in the river doing it.", "A green banner, gold device. The captain won't speak of it.", "She'll cry. She'll deny it. Thank you, keeper.", "We'll sew another. It won't be the same.", 0),
  V("Brother Roger", "Watches the sky", ROGER, 8, VK_REQUEST, IT_ARMILLARY, 1, 90, "My armillary sphere went missing off the abbey roof. Rings and all.", "Brass rings round a little earth. If you see it, I'd be grateful.", "The rings have turned since I lost it. Something's been using it.", "I'll teach the novices with apples on strings.", 0),
  V("Sister Hild", "Keeps the abbey infirmary", HILD, 8, VK_REQUEST, IT_LAUDANUM, 2, 90, "The infirmary's full of Ysolde's men from the bridge. None of them sleep.", "Two bottles of laudanum? I'll measure it carefully.", "Quiet on the ward tonight. God keep you, and Paracelsus, wherever he is.", "Then I'll sit up with them. Somebody should.", 0),
  V("Aud", "Guides folk over the fells", AUD, 8, VK_REQUEST, IT_MANTLE, 1, 90, "I guide folk over the high fells. This winter the Grey Man follows us.", "A mantle of his own pelt? Then he'll take me for family.", "Warm right through. If he follows me now, it's to say hello.", "Over the tops at a run, then, and no looking back.", 0),
  V("Grizzle", "Goblin King's treasurer", GRIZZLE, 8, VK_REQUEST, IT_STRONGBOX, 1, 90, "There are goblins in the King's treasury. The wrong goblins.", "A strongbox that bites? Our goblins are used to boxes that don't.", "Three bitten already. The King's laughing. It's dreadful.", "Then I'll sit on the gold myself. Again.", 0),
  // ---- tier 9 (0.7): from the far side of the door, and the keeper before you ----
  V("Edmund Wyvil", "The keeper before you", WYVIL, 9, VK_QUEST, IT_NONE, 0, 0, "Hello, keeper. You've kept my tower well.", "", "", "", 17),
  V("Ysmay", "Lost since Lammas", YSMAY, 9, VK_REQUEST, IT_CARBLAMP, 1, 140, "There are four more of us in there. I came out for a light.", "A carbuncle lamp, to lead the others out? Please. It's so dark.", "I'll go back in for them. Keep your lamp lit up here.", "I'll go back in anyway. Somebody has to.", 0),
  V("Mote", "Fell through the door", MOTE, 9, VK_REQUEST, IT_STARWORMWOOD, 1, 110, "Your world tastes of something. We haven't a word. Bitter?", "Star wormwood, please. Everyone back home wants to try bitter.", "Oh. Oh, that's horrible. I love it. I'm taking some home.", "I'll lick a nettle. I'm told it's much the same.", 0),
  V("The Glass Hart", "Of the Mid-Realm", GLASS_HART, 9, VK_REQUEST, IT_HALCYON, 2, 120, "Nothing in the Mid-Realm is ever still. I heard your rivers lie calm.", "Two halcyon charms? For the herd. We have never once stood still.", "So this is still. The herd will want to stand in it for a century.", "We'll keep walking, then. We're very good at it.", 0),
  V("Flitter", "Drinks starlight", FLITTER, 9, VK_REQUEST, IT_QUINTESSENCE, 1, 140, "Where I come from there's no light. Only a memory of it. I'm hungry.", "Quintessence? The stuff stars are made of. Just the one bottle.", "Oh, warm. I'll glow for a year. Look away when I'm happy.", "I'll sit under your lamp a while. It's nearly enough.", 0),
  V("The Copyist", "Has copied everything once", COPYIST, 9, VK_REQUEST, IT_TABLET, 1, 160, "I've copied every book that matters. One tablet is still missing.", "The Emerald Tablet. As above, so below. You know the one.", "Fourteen lines. It'll take a lifetime. Luckily I have several.", "I'll copy the gap where it should be. Very carefully.", 0),
  V("The Homunculus", "Made by Paracelsus", HOMUNCULUS, 9, VK_REQUEST, IT_HOMUNCULUS, 1, 150, "Paracelsus grew me in a flask. He was very pleased. Then he died.", "Could you make me a brother? Mandrake and a warm night. It's not hard.", "Hello, brother. You're very small. So am I.", "I'll keep talking to the flask. It doesn't answer.", 0),
  V("Asmodel", "On parole", ASMODEL, 9, VK_REQUEST, IT_SEAL, 1, 160, "I've been good for three hundred years. It's harder every Tuesday.", "A Seal of Solomon? Bind me with it. I'd like to stay good.", "Ah. Snug. I won't so much as curdle milk now. Thank you.", "I'll take up knitting. It's almost as binding.", 0),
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
   "Hm. Clean work. Your winnings. And some advice for free: a puffball censer by the door.", IT_SLEEP, 2, 2, QR_GOLD, 0, 60, 25, 3},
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
  {"Seraphine's Test", "A jovial elixir, within three days. Brew it well and I'll show you Jupiter's own weapon.",
   "Not bad at all. Hold out your hand. Feel that? That's lightning, learning your name.", IT_LUCK, 1, 3, QR_SPELL, SP_LIGHTNING, 60, 80},
  // 12
  {"Behind the Door", "Bring me drinkable gold within six days. Then I'll tell you what you keep the door against.",
   "You guard the last door between this wood and what's outside it. Keep it shut, keeper. Keep it well.", IT_ELIXIR, 1, 6, QR_GOLD, 0, 500, 200},
  // 13
  {"The Wolf at Harrow Farm", "Something takes a ewe every full moon, and my son comes home muddy to the knees. Two wolfsbane draughts within five days. Please.",
   "He slept, and nothing was taken. I don't want to know more than that. Take this, with my thanks.", IT_WOLFDRAUGHT, 2, 5, QR_GOLD, 0, 220, 40},
  // 14
  {"The Mad Abbot", "He climbed the bell tower and has been preaching to the crows for three days. One hellebore purge, within four days.",
   "He's down, and ashamed. He'd been copying a witches' book. Take it away from the abbey. Burn it or use it.", IT_PURGE, 1, 4, QR_RECIPE, IT_OINTMENT, 120, 50},
  // 15
  {"The Barrow Toll", "The hill remembers what was taken from it. Bring back five elf-shot arrows within six days, and it will owe you.",
   "The toll is paid. The hill gives you this in return: the way of looking it once taught Dr Dee.", IT_ELFSHOT, 5, 6, QR_RECIPE, IT_MIRROR, 150, 60},
  // 16
  {"The Great Work", "You've done the black, the white and the yellow without noticing. Bring me the Red Stone within ten days.",
   "There it is. Every alchemist who ever lived would weep. Keep the shop open, keeper. The Work is never finished.", IT_REDSTONE, 1, 10, QR_GOLD, 0, 2000, 400, 19},
  // 17
  {"The Keeper Before",
   "I kept it before you, forty years ago, then went through the door. The realm wants a golden bough to let me out. Ten days?",
   "Out. Forty years, and the rowan by the door has grown. That warning letter was mine: I left it with a courier. Here, the old way of binding. Solomon's.", IT_GOLDENBOUGH, 1, 10, QR_RECIPE, IT_SEAL, 800, 200, 25, 18, true},
  // 18
  {"Forty Years at Once",
   "Time's noticed I'm back, and it's collecting forty years at once. One elixir vitae within eight days, if you'd be so kind.",
   "Better. Not young: I'd not want that again. Just enough time to do one more thing properly. Thank you, keeper.", IT_ELIXIRVITAE, 1, 8, QR_GOLD, 0, 1500, 300, 28, 19, true},
  // 19
  {"The Last Lamp",
   "You kept the tower lamp lit; it's how I found my way out. Make a proper one, to show anyone lost in there the way home. Ten days.",
   "There. Everything lost in the realm can see that now. Here are the keys; they were always yours, really. Ambrose says he'll teach me to fish.", IT_LASTLAMP, 1, 10, QR_ITEM, IT_KEYS, 3000, 600, 30, 0, true},
  // 20
  {"The Drowned Choir",
   "My church sank into the fen two hundred years ago. The choir still sings under the peat. Bring three shards of bell bronze in six days, and we'll ring them home.",
   "Hear that? One clear note, then quiet. Tell your baker her oven can stop singing: those bricks came out of our nave. Take the carvers' way with oak.", IT_BELLBRONZE, 3, 6, QR_RECIPE, IT_WITCHPOST, 300, 80, 13, 0, true},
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
  // tier 5 (0.5): they come up out of the barrow downs. After the bosses so old saves' "seen" bits line up
  E("Redcap", REDCAP, 5, 150, 44, 16, EA_NONE, IT_ELFCUP, 0.5f, "A border goblin who dips his cap in blood to keep it red. Fast, and hungry.", false),
  E("Will-o'-the-Wisp", JELLY_GHOST, 5, 110, 48, 10, EA_FLY, IT_GLOWCAP, 0.6f, "Leads travellers off the path. Flies over everything you build.", false),
  E("Barrow Wight", SHADOW_ROGUE, 5, 170, 28, 14, EA_GHOST, IT_ELFSHOT, 0.4f, "A dead lord out of his mound. Walks through walls, and kings.", false),
  E("Barrow Troll", ROCK_GOLEM, 5, 340, 18, 20, EA_ARMOR, IT_RUBY, 0.12f, "Sat on a hoard for a thousand years. Armoured, and sore about it.", false),
  // 0.7: the fells, the fen's dead, and (tier 6) the Mid-Realm's own, which come to the keep once the door is open
  E("Winter Wolf", WINTER_WOLF, 3, 60, 50, 7, EA_NONE, IT_WOLFTOOTH, 0.45f, "Comes down off the fells in a hard frost. The grass it runs over stays white.", false),
  E("Bog Oak", BOG_OAK, 4, 230, 14, 14, EA_REGEN, IT_BOGOAK, 0.50f, "Black oak out of the peat, three thousand years drowned. It's come up for air.", false),
  E("The Grey Man", GREY_MAN, 4, 240, 20, 16, EA_ARMOR, IT_PELT, 0.35f, "A tall grey shape off the high fells. Walkers who hear him run, and can't say why.", false),
  E("Wyrmling", WYRMLING, 4, 110, 40, 11, EA_FLY, IT_DRAGONBLOOD, 0.40f, "A young dragon, all temper and no hoard yet. Its blood dries to red resin.", false),
  E("Winding-Sheet", WINDING_SHEET, 5, 200, 22, 15, EA_REGEN, IT_GRAVELINEN, 0.50f, "The drowned church's dead, still in their shrouds. They mend as they walk.", false),
  E("Jenny Greenteeth", GREENTEETH, 5, 160, 26, 14, EA_RANGED, IT_PEARL, 0.40f, "Lives under the duckweed, pulls in children who lean too far. Spits.", false),
  E("Skyjelly", SKYJELLY, 6, 150, 30, 12, EA_FLY, IT_STARJELLY, 0.50f, "Drifts in the Mid-Realm's air. Leaves the star jelly folk find after meteors.", false),
  E("Hungry Cache", MIMIC, 6, 300, 18, 22, EA_ARMOR, IT_MIMICLOCK, 0.50f, "Sits among the realm's caches with its lid shut. Count the teeth first.", false),
  E("Night-Hart", NIGHT_HART, 6, 180, 46, 14, EA_GHOST, IT_NIGHTGLASS, 0.50f, "A black stag that walks through walls. Nobody's sure who's hunting whom.", false),
  E("Cinder Colossus", CINDER, 6, 380, 16, 24, EA_BURN, IT_CARBUNCLE, 0.30f, "Slag and heat, walking. Carbuncles form where it cools.", false),
  E("Shade", SHADE, 6, 160, 28, 12, EA_HEAL, IT_NIGHTGLASS, 0.40f, "Someone who stayed in the realm too long and forgot their name. Mends the rest.", false),
  // 0.7 bosses: they join the round after the first six
  E("The King Under the Hill", BARROW_KING, 5, 1500, 18, 38, EA_SUMMON, IT_CARBUNCLE, 1.00f, "BOSS. The barrows' oldest lord, crowned and patient. His dead rise with him.", true),
  E("The Warden of the Ways", WARDEN, 6, 1800, 20, 40, EA_ARMOR, IT_GOLDENBOUGH, 1.00f, "BOSS. Bull-headed keeper of the realm's crossings. It decides who passes.", true),
};
const int ENEMY_COUNT = sizeof(ENEMIES) / sizeof(ENEMIES[0]);

const DefenceDef DEFENCES[DF_COUNT] = {
  // name, charm, sprite, kind, essence, hp, range, damage, rate, level, what it does
  {"Blackthorn Snare", IT_SNARE, 0xFFFF, DK_TRAP, 10, 0, 12, 4, 0.7f, 1, "On the path. Roots whatever steps in, and draws blood."},
  {"Kenaz Rune", IT_FIRERUNE, 0xFFFF, DK_TRAP, 25, 0, 30, 22, 2.4f, 2, "On the path. The torch-rune: it wakes in fire when trodden on."},
  {"Hermetic Ward", IT_WARD, SPR_W_STATUE_BLUE, DK_TOWER, 30, 0, 74, 8, 0.8f, 1, "Beside the path. A boundary herm. It strikes whatever's nearest the door."},
  {"Rime Shard", IT_FROSTSHARD, SPR_W_CRYSTAL_PURPLE, DK_TOWER, 30, 0, 48, 2, 0.5f, 3, "Beside the path. Everything near it slows to a crawl."},
  {"Rowan Palisade", IT_BARRICADE, SPR_W_PALISADE, DK_BLOCK, 15, 90, 0, 0, 0, 1, "On the path. They go round it if they can. Rebuilt each morning."},
  {"Puffball Censer", IT_SPOREMINE, SPR_W_TOADSTOOL, DK_TOWER, 35, 0, 46, 5, 3.0f, 2, "Beside the path. Breathes poison over a crowd."},
  {"Lych Lantern", IT_LYCH, SPR_W_LANTERN_JAR, DK_TOWER, 45, 0, 54, 3, 4.0f, 11, "Beside the path. Flares now and then: all near it stand stock still."},
  {"Barrow Sentinel", IT_SENTINEL, SPR_W_STATUE_PURPLE, DK_TOWER, 55, 0, 120, 40, 2.6f, 13, "Beside the path. Long reach, heavy blows, slow to reload."},
};

// three of a kind, fully raised, fused into one: stronger, wider, and one tile instead of three
const char *const GREATER_NAME[DF_COUNT] = {"Blackthorn Tangle", "Kenaz Circle", "The Great Herm", "Rime Spire",
                                            "Rowan Hedge", "Fairy Ring", "Lych Gate", "Barrow Captain"};

// the spire's ranks: what the tower's lightning does, and what it costs to charge it further
const SpireRank SPIRE[6] = {
  {"", "", 0, 0, 0, 0, 0, 0, false, 0},
  {"Spire Bolt", "Every few breaths, a bolt from the tower top at whatever's nearest the door.", 0, 0, 0, 10, 1, 4.5f, false, 1},
  {"Forked Bolt", "The bolt forks: it leaps on to two more.", 400, IT_BELLBRONZE, 2, 12, 3, 4.0f, false, 1},
  {"Chain Lightning", "It leaps on to five more, and comes quicker.", 800, IT_WISPLIGHT, 2, 15, 6, 3.4f, false, 1},
  {"Thunderclap", "Everything it touches is stunned for a breath.", 1400, IT_NIGHTGLASS, 3, 20, 6, 3.2f, true, 1},
  {"Storm Crown", "Two bolts at once, from both sides of the roof.", 2400, IT_CARBUNCLE, 1, 24, 6, 3.0f, true, 2},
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
  {"The Twin Retort", "Set up Wyvil's old still: distil, and brew twice as fast.", 80, IT_AMBER, 2, 2, 255},
  {"Salamander Fire", "The fire spell. Ask the salamanders nicely.", 50, IT_EMBER, 2, 1, 255},
  {"Boreas' Breath", "The north wind's spell: freezes all around you.", 120, IT_FROST, 2, 5, RS_FIREBALL},
  {"Jove's Lightning", "Lightning that leaps from creature to creature.", 200, IT_AMETHYST, 2, 6, RS_FROST},
  {"Bind a Familiar", "A black cat who fights at your side.", 260, IT_FEATHER, 4, 7, RS_FIREBALL},
  {"The Sharpened Wand", "Your plain bolt hits harder.", 90, IT_QUARTZ, 2, 3, 255},
  {"The Deep Well", "More mana at night, and it refills faster.", 110, IT_MOONFLOWER, 3, 4, 255},
  {"Lamps of Hermes", "Lamps round the keep: night things slow near it.", 140, IT_AMBER, 3, 5, 255},
  {"The Briar Path", "Cut through the brambles into the deep wood.", 90, IT_TWIGS, 6, 3, 255},
  {"The Crystal Road", "Find the way into the crystal hollow.", 180, IT_LOG, 6, 6, RS_DEEPWOOD},
  // 0.5
  {"The Spawn Logs", "Three logs by the garden to grow mushrooms on.", 70, IT_LOG, 4, 3, 255},
  {"The Mushroom Cellar", "Three more logs, and every log fruits more.", 200, IT_TANCAP, 6, 9, RS_LOGS},
  {"The Walled Garden", "Three more garden plots, behind a good wall.", 220, IT_QUARTZ, 4, 8, RS_PLOTS},
  {"The Barrow Road", "Open the old way west, into the barrow downs.", 300, IT_MOONSTONE, 3, 10, RS_HOLLOW},
  {"The Wardwright's Art", "Defences can be raised to a fourth level.", 350, IT_ELFSHOT, 3, 12, 255},
  {"The Ossuary", "Night creatures leave things behind twice as often.", 380, IT_SKULL, 6, 13, 255},
  {"The Slow Fire", "Bank the athanor overnight: every brew makes one more.", 420, IT_EMBER, 5, 14, RS_FURNACE},
  {"The Curtain Wall", "A second wall: the keep door takes far more.", 450, IT_ELFSHOT, 4, 15, RS_WALLS},
  {"The Star-Glass", "More mana at night, and spells cost a third less.", 520, IT_EARTHSTAR, 6, 17, RS_MANA},
  // the studies you can keep taking (cost rises each rank)
  {"Refine the Wand", "Your bolt hits harder, rank by rank.", 150, IT_QUARTZ, 1, 12, 255},
  {"Thicken the Walls", "The keep door takes more, rank by rank.", 150, IT_LOG, 2, 12, 255},
  {"Spread Your Name", "Everything in the shop sells for a little more.", 200, IT_INK, 1, 12, 255},
  // 0.6
  {"Halcyon Days", "Calm weather in the house: visitors wait longer.", 160, IT_KINGFISHER, 3, 6, 255},
  {"The Bog-Iron Forge", "Iron teeth for your traps: they hit a third harder.", 400, IT_BOGIRON, 5, 13, 255},
  {"The Sanctus Bell", "A bell over the keep door: its lamp strikes harder and further.", 450, IT_BELLBRONZE, 2, 14, 255},
  {"The Nightglass Lens", "Mid-Realm creatures and caches give up more.", 800, IT_NIGHTGLASS, 6, 21, 255},
  {"Heart of the Night", "More health and mana, everywhere you fight.", 1500, IT_NIGHTHEART, 1, 24, 255},
  // 0.7
  {"The Still-Room", "A room to dry herbs in: every garden crop yields one more.", 180, IT_MUGWORT, 6, 9, 255},
  {"Lost Property", "Pin up the old map: realm caches give more, and more lost things.", 600, IT_OLDMAP, 1, 22, 255},
  {"The Orrery", "Brass heavens on the roof: spells cost less, mana returns faster.", 1800, IT_ARMILLARY, 1, 29, 255},
  {"Send a Fetch", "Your double minds the counter: the queue keeps its patience.", 150, IT_ECTO, 2, 5, 255},
  {"The Athanor", "Light Wyvil's tower furnace: sigils, seals, drinkable gold.", 220, IT_EMBER, 2, 8, RS_CAULDRON},
  {"The Spire", "Wake the focus at the top of the tower: it throws lightning.", 300, IT_STARSTONE, 1, 10, 255},
  {"Greater Works", "Three of a kind, fully raised, fuse into one stronger work.", 350, IT_QUARTZ, 4, 11, 255},
};

int renownForLevel(int level) {
  if (level <= 1) return 0;
  return 20 * (level - 1) * level;   // 40, 120, 240, 400, 600 ...
}

// Hopwick's market stall by the road: what it stocks, the price, and the renown level it opens at.
const MarketGood MARKET[] = {
  {IT_SEED_SAGE, 6, 1}, {IT_SEED_PUMPKIN, 10, 1}, {IT_TWIGS, 3, 1}, {IT_LOG, 6, 1}, {IT_REDBERRY, 5, 1}, {IT_APPLE, 4, 1},
  {IT_SAGE, 5, 1}, {IT_TANCAP, 7, 1}, {IT_REDCAP, 8, 2}, {IT_SEED_MOON, 18, 2}, {IT_SEED_NIGHT, 18, 2}, {IT_SEED_GLOW, 24, 3},
  {IT_VIOLETCAP, 16, 3}, {IT_AMBER, 22, 3}, {IT_QUARTZ, 26, 3}, {IT_FEATHER, 20, 3},
  {IT_SEED_FIRE, 30, 4}, {IT_MOONSTONE, 34, 4}, {IT_SUNBLOOM, 26, 4}, {IT_MANDRAKE, 36, 5}, {IT_FROST, 40, 5},
  {IT_SEED_WOLF, 30, 10}, {IT_SEED_HELL, 32, 11}, {IT_EARTHSTAR, 34, 11}, {IT_ELFCUP, 30, 11},
  // 0.7
  {IT_SEED_MUGWORT, 8, 2}, {IT_MUGWORT, 6, 2}, {IT_ELDERBERRY, 7, 5}, {IT_SEED_WORMWOOD, 16, 6}, {IT_SEED_POPPY, 22, 8},
  {IT_DECEIVER, 22, 8}, {IT_SEED_HENBANE, 26, 9},
};
const int MARKET_COUNT = sizeof(MARKET) / sizeof(MARKET[0]);
