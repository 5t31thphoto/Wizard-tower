"""What the game uses from the art, and at what size.

CHARS: index in art/extracted/chars (cut from the raw character sheet) -> sprite name.
WORLD: index in art/extracted/world (cut from the raw world sheet) -> name, scale.
RECTS: things cut straight from the raw world sheet by rectangle (the buildings).
ITEMS: index in the pack's sprites/items folder -> icon name (24x24).
TILES: ground textures made tileable from swatches on the world sheet.
"""
CHAR_SCALE = 0.21       # world size: the wizard stands ~35 px tall
PORTRAIT_SCALE = 0.42   # dialogue portraits

CHARS = {
    0: 'starlit_shroud', 1: 'violet_wraith', 2: 'bark_druid', 3: 'wizard', 4: 'hedge_witch', 5: 'grey_magus',
    6: 'lady_pale', 7: 'crystal_sage', 8: 'hermit_staff', 9: 'toad_merchant', 10: 'cap_elder', 11: 'green_witch',
    12: 'moth_witch', 13: 'black_cat_big', 14: 'nell', 15: 'mara', 16: 'apron_girl', 17: 'rosa', 18: 'cap_lad',
    19: 'woodcutter', 20: 'smith', 21: 'farmer', 22: 'hunter', 23: 'prospector', 24: 'baker', 25: 'bard',
    26: 'violet_apprentice', 27: 'ranger', 28: 'braid_ranger', 29: 'shadow_rogue', 30: 'lady_violet', 31: 'lady_gold',
    32: 'knight', 33: 'mace_knight', 34: 'spear_knight', 35: 'red_blade', 36: 'cutthroat', 37: 'young_hero',
    38: 'archer', 39: 'night_girl', 40: 'antler_druid', 41: 'green_eye', 42: 'plague_doctor', 43: 'ogre',
    44: 'pale_traveler', 45: 'moss_dwarf', 46: 'pack_dwarf', 47: 'blue_mage', 48: 'potion_old', 49: 'little_lass',
    50: 'hood_child', 51: 'cat_folk', 52: 'rabbit_folk', 53: 'fox_folk', 54: 'bear_folk', 55: 'frog_folk',
    56: 'twig_kid', 57: 'mushroom_kid', 58: 'slime', 59: 'goblin', 60: 'goblin_b', 61: 'hood_goblin',
    62: 'wicker_man', 63: 'skeleton', 64: 'dark_skeleton', 65: 'wraith', 66: 'snap_plant', 67: 'moss_golem',
    68: 'bramble', 69: 'violet_ghost', 70: 'blue_ghost', 71: 'horned_demon', 72: 'red_demon', 73: 'purple_dragon',
    74: 'gargoyle', 75: 'red_imp', 76: 'white_dragon', 77: 'ice_golem', 78: 'stone_golem', 79: 'ember_elemental',
    80: 'ghoul', 81: 'bone_knight', 82: 'eye_spider', 83: 'hood_villager', 84: 'farmwife', 85: 'small_dwarf',
    86: 'beak_mask', 87: 'big_toad', 88: 'mushroom_girl', 89: 'lantern_man', 90: 'big_beard', 91: 'sorceress',
    92: 'top_hat', 93: 'monocle', 94: 'tinkerer', 95: 'village_wife', 96: 'blue_girl', 97: 'boy', 98: 'granny',
    99: 'goblin_c', 100: 'deer_spirit', 101: 'pumpkin_head', 102: 'bone_spear', 103: 'tall_wraith', 104: 'crystal_knight',
    105: 'hood_rogue', 106: 'rock_golem', 107: 'eye_tentacle', 108: 'jelly_ghost', 109: 'bat_imp', 110: 'purple_cat',
    111: 'black_cat', 112: 'white_owl', 113: 'crow', 114: 'cardinal', 115: 'sprout', 116: 'redcap', 117: 'browncap',
}
BIG = {'purple_dragon': 0.30, 'white_dragon': 0.30, 'ogre': 0.24, 'rock_golem': 0.26, 'stone_golem': 0.26,
       'ice_golem': 0.26, 'ember_elemental': 0.24, 'eye_tentacle': 0.24, 'moss_golem': 0.24}

# world sheet objects: index -> (name, scale)
T, B, F = 0.46, 0.40, 0.40   # trees, small flora, furniture
WORLD = {
    1: ('tree_oak', T), 2: ('tree_teal', T), 3: ('tree_pink', T), 4: ('pine', T), 5: ('tree_plum', T),
    6: ('tree_young', T), 7: ('pine_b', T), 8: ('tree_teal_b', T), 9: ('tree_oak_b', T), 10: ('tree_dead', T),
    11: ('flower_pink', B), 12: ('flower_white', B), 13: ('rock_a', B), 14: ('rock_b', B), 15: ('rock_moss', B),
    16: ('flower_patch', B), 17: ('bush_small', B), 18: ('rock_c', B), 19: ('sprout_bush', B), 20: ('flower_blue', B),
    21: ('bush_green', B), 22: ('herb_star', B), 23: ('bush_redberry', B), 24: ('bush_tealberry', B), 25: ('stump', B),
    26: ('bush_round', B), 27: ('bush_apple', B), 28: ('bush_berry', B), 29: ('mushroom_pale', B), 30: ('bush_pine', B),
    31: ('toadstool', B), 32: ('bush_spiky', B), 33: ('wall_bit', F), 34: ('wall_long', F), 35: ('banner_purple', F),
    36: ('gate', F), 37: ('lantern_post', F), 38: ('banner_blue', F), 39: ('bush_teal', B), 40: ('bush_round2', B),
    42: ('stump_b', B), 43: ('vine_herb', B), 45: ('bush_c', B), 46: ('bush_flower', B), 47: ('well', F),
    49: ('shelf_potions', F), 50: ('crystal_cluster', F), 51: ('herb_tall', B), 52: ('fence_short', F),
    53: ('market_stall', F), 55: ('chest_purple', F), 56: ('chest_purple_big', F), 57: ('chair', F), 59: ('lantern', F),
    60: ('cabinet_purple', F), 61: ('chair_purple', F), 62: ('chest_wood', F), 63: ('chest_wood_b', F),
    64: ('alchemy_station', F), 65: ('fountain', F), 66: ('barrel', F), 67: ('bed_wood', F), 68: ('bed_purple', F),
    69: ('chair_wood', F), 70: ('lamp_small', F), 74: ('tree_pink_small', T), 75: ('wardrobe', F), 76: ('tree_oak_small', T),
    77: ('tree_teal_small', T), 78: ('bookcase', F), 79: ('desk_potion', F), 80: ('side_table', F), 81: ('pot', F),
    82: ('herb_tall_b', B), 84: ('sign_a', F), 85: ('sign_b', F), 86: ('bed_royal', F), 87: ('lamp_stand', F),
    88: ('pine_small', T), 89: ('rug_purple', F), 90: ('banner_orange', F), 91: ('lamp_post_b', F), 92: ('cabinet_small', F),
    96: ('mushroom_red_s', B), 97: ('herb_leafy', B), 98: ('herb_blue', B), 99: ('herb_teal', B), 100: ('herb_bush', B),
    101: ('lantern_post_c', F), 102: ('herb_reed', B), 103: ('bookshelf_plants', F), 104: ('table_purple', F),
    105: ('table_wood', F), 106: ('rock_d', B), 107: ('toadstool_big', B), 108: ('bush_flowers', B), 109: ('flower_s', B),
    110: ('flower_s2', B), 111: ('rug_green', F), 112: ('hourglass', F), 113: ('chest_big', F), 114: ('fence_long', F),
    117: ('pond', 0.46), 118: ('mushroom_tan', B), 119: ('mushroom_red_t', B), 120: ('mushroom_purple', B),
    121: ('bush_purpleflower', B), 122: ('herb_yellow', B), 123: ('tree_round', T), 124: ('cabinet_double', F),
    125: ('stool', F), 128: ('crystal_flower', B), 129: ('mushroom_red2', B), 130: ('mushroom_grey', B),
    131: ('bush_flowering', B), 132: ('sprout_tiny', B), 133: ('crystal_blue', F), 134: ('scrying_cauldron', F),
    135: ('crystal_purple', F), 136: ('crystal_green', F), 137: ('potion_jar', F), 138: ('frames', F), 139: ('cabinet_tall', F),
    140: ('lantern_jar', F), 141: ('sign_lamp', F), 144: ('herb_white', B), 145: ('rock_e', B), 146: ('herb_flower', B),
    147: ('bush_big', B), 148: ('bush_purple', B), 149: ('shelf_ladder', F), 150: ('post_lamp', F), 151: ('sign_board', F),
    153: ('fence_post', F), 154: ('banner_purple_b', F), 155: ('portal_arch', 0.42), 156: ('herb_green', B),
    157: ('tree_dead_b', T), 160: ('bridge', 0.46), 161: ('potted_plant', F), 162: ('orb_purple', F), 163: ('hourglass_b', F),
    164: ('skull_jar', F), 165: ('lantern_potion', F), 166: ('crystal_tiny', B), 168: ('fence_long_b', F),
    169: ('statue_purple', F), 170: ('statue_blue', F), 171: ('candelabra', F), 172: ('pumpkin_lantern', F),
    173: ('obelisk', F), 174: ('crate', F), 175: ('crate_small', F), 176: ('chair_tall', F), 177: ('skull_flowers', B),
    178: ('bush_s', B), 179: ('rock_s', B),
}
# cut by rectangle on the raw world sheet (x0, y0, x1, y1), scale
RECTS = {
    'tower': ((0, 8, 302, 452), 0.42),
    'cottage': ((365, 150, 548, 452), 0.42),
    'greenhouse': ((548, 150, 730, 458), 0.42),
}
# the pack's items folder (16x16 icons)
ITEMS = {
    # gathered and grown
    121: 'rowan', 136: 'oak', 135: 'vervain', 105: 'fly_agaric', 128: 'inkcap', 258: 'foxfire', 203: 'bolete',
    137: 'hawthorn', 115: 'belladonna', 133: 'apple', 101: 'mandrake', 211: 'moonwort', 270: 'salamander_lily',
    271: 'st_johns_wort', 104: 'owl_feather', 89: 'amber', 147: 'rock_crystal', 92: 'amethyst', 146: 'rimestone',
    97: 'moonstone', 114: 'pumpkin', 208: 'myrtle',
    # the night's leavings
    38: 'knucklebone', 253: 'skull', 126: 'ectoplasm', 22: 'ember', 106: 'eye', 125: 'star_iron', 189: 'draconite',
    169: 'pinion', 267: 'horn',
    # seed
    75: 'seed_vervain', 110: 'seed_pumpkin', 140: 'seed_moonwort', 186: 'seed_belladonna', 223: 'seed_foxfire', 262: 'seed_lily',
    # the cauldron's work
    245: 'balm', 236: 'aether', 224: 'dwale', 193: 'jovial', 241: 'salamander_tincture', 195: 'philtre', 225: 'collyrium',
    164: 'aurum', 178: 'lantern', 151: 'caput', 220: 'theriac', 273: 'weapon_salve', 250: 'witch_bottle', 243: 'aqua_vitae',
    235: 'moly', 268: 'corpse_candle',
    # charms
    72: 'snare', 214: 'kenaz', 163: 'herm', 90: 'rime_shard', 33: 'palisade', 47: 'censer', 85: 'sigil',
    # keepsakes and the spell familiar
    117: 'letter', 27: 'compass', 4: 'hourglass', 82: 'clockwork', 62: 'tome', 132: 'familiar',
    # 0.5: the barrow downs and the later work
    276: 'earthstar', 259: 'elf_cup', 209: 'wolfsbane', 285: 'hellebore', 251: 'yew', 299: 'elf_shot',
    99: 'seed_wolfsbane', 274: 'seed_hellebore',
    293: 'ink', 167: 'wolf_draught', 194: 'purge', 257: 'ointment', 165: 'mars', 45: 'mirror', 227: 'stoneskin',
    238: 'alkahest', 145: 'red_stone', 43: 'lych', 179: 'sentinel',
    # 0.6: the river, the fen, the mid-realm
    204: 'willow', 175: 'mint', 25: 'pearl', 111: 'kingfisher', 252: 'sundew', 221: 'bogmyrtle', 217: 'bogiron',
    95: 'wisplight', 154: 'bellbronze', 190: 'nightglass', 196: 'nightheart',
    129: 'willow_draught', 160: 'halcyon', 131: 'ros_solis',
    # 0.7: herbs, finds and the realm's own stuff
    70: 'mugwort', 183: 'wormwood', 182: 'henbane', 288: 'poppy', 263: 'mistletoe', 277: 'fern_seed', 290: 'elderberries',
    212: 'deceiver', 64: 'bog_oak', 202: 'hag_stone', 113: 'starcap', 168: 'golden_bough', 16: 'star_jelly',
    123: 'carbuncle', 192: 'emerald',
    177: 'wolf_tooth', 207: 'pelt', 294: 'dragons_blood', 289: 'grave_linen', 247: 'mimic_lock',
    261: 'seed_mugwort', 228: 'seed_wormwood', 287: 'seed_poppy', 286: 'seed_henbane',
    # 0.7: lost things
    71: 'corn_dolly', 39: 'book_of_hours', 218: 'brass_key', 59: 'old_map', 87: 'astrolabe', 205: 'spyglass',
    96: 'hazel_rod', 197: 'colours', 2: 'armillary',
    # 0.7: the cauldron's new work
    256: 'travellers_salve', 79: 'dream_pillow', 244: 'elder_rob', 156: 'hagstone_charm', 185: 'wolftooth_charm',
    130: 'bitters', 149: 'poppy_syrup', 127: 'henbane_oil', 275: 'gruit', 166: 'glamour', 150: 'all_heal',
    198: 'fernseed_charm', 237: 'dragon_ink', 141: 'witch_post', 246: 'mummia', 234: 'laudanum', 281: 'mantle',
    242: 'star_wormwood', 3: 'carbuncle_lamp', 15: 'strongbox', 144: 'emerald_tablet', 0: 'quintessence',
    219: 'homunculus', 139: 'seal', 240: 'elixir_vitae', 6: 'last_lamp', 248: 'keepers_keys',
}
# 0.7: characters from the pack's own character folders: (folder, index) -> (sprite name, world scale)
PACK_CHARS = {
    ('chars_people', 3): ('wyvil', 0.20), ('chars_people', 7): ('bess', 0.20), ('chars_people', 9): ('dyce', 0.20),
    ('chars_people', 10): ('aud', 0.20), ('chars_people', 13): ('roger', 0.20), ('chars_people', 18): ('mabb', 0.20),
    ('chars_people', 19): ('jory', 0.20), ('chars_people', 20): ('hild', 0.20), ('chars_people', 24): ('dunstan', 0.20),
    ('chars_people', 25): ('barber', 0.20), ('chars_people', 26): ('scarlock', 0.20), ('chars_people', 27): ('owain', 0.20),
    ('chars_people', 28): ('jenny', 0.20), ('chars_people', 31): ('grizzle', 0.17), ('chars_people', 32): ('ysmay', 0.20),
    ('chars_creatures', 1): ('copyist', 0.20), ('chars_creatures', 2): ('barrow_king', 0.30), ('chars_creatures', 3): ('bog_oak', 0.25),
    ('chars_creatures', 11): ('cinder', 0.27), ('chars_creatures', 12): ('flitter', 0.16), ('chars_creatures', 14): ('gaffer', 0.18),
    ('chars_creatures', 19): ('grey_man', 0.27), ('chars_creatures', 21): ('asmodel', 0.18), ('chars_creatures', 23): ('quayle', 0.20),
    ('chars_creatures', 25): ('winter_wolf', 0.20), ('chars_creatures', 26): ('elder_mother', 0.20), ('chars_creatures', 28): ('warden', 0.31),
    ('chars_creatures', 32): ('gall', 0.18), ('chars_creatures', 35): ('night_hart', 0.24), ('chars_creatures', 43): ('platt', 0.20),
    ('chars_creatures', 45): ('pudsey', 0.20), ('chars_creatures', 49): ('ferrars', 0.21), ('chars_creatures', 51): ('gurney', 0.21),
    ('chars_creatures', 52): ('scrope', 0.20), ('chars_creatures', 53): ('homunculus', 0.14), ('chars_creatures', 56): ('wyrmling', 0.21),
    ('chars_creatures', 59): ('greenteeth', 0.22), ('chars_creatures', 61): ('glass_hart', 0.23), ('chars_creatures', 63): ('mimic', 0.18),
    ('chars_creatures', 65): ('shade', 0.21), ('chars_creatures', 68): ('carter', 0.20), ('chars_creatures', 70): ('diggory', 0.20),
    ('chars_creatures', 73): ('mote', 0.13), ('chars_creatures', 74): ('lettice', 0.20), ('chars_creatures', 76): ('marten', 0.20),
    ('chars_creatures', 80): ('agnes', 0.20), ('chars_creatures', 81): ('molly', 0.20), ('chars_creatures', 84): ('skyjelly', 0.20),
    ('chars_creatures', 85): ('tom', 0.17), ('chars_creatures', 86): ('agas', 0.19), ('chars_creatures', 87): ('marjory', 0.19),
    ('chars_creatures', 89): ('neeps', 0.13), ('chars_creatures', 90): ('dilly', 0.20), ('chars_creatures', 91): ('winding_sheet', 0.21),
    ('chars_creatures', 99): ('florian', 0.13), ('chars_creatures', 100): ('knocker', 0.15),
}
# 0.7.1: furniture for the tower's rooms, from the pack's interior folder: (folder, index) -> (name, width in px)
PACK_PROPS = {
    ('env_interior', 8): ('hearth', 58), ('env_interior', 9): ('shelf_jars', 40), ('env_interior', 11): ('cauldron_bench', 66),
    ('env_interior', 12): ('desk_book', 54), ('env_interior', 13): ('spire_focus', 34), ('env_interior', 17): ('armillary', 46),
    ('env_interior', 19): ('athanor', 30), ('env_interior', 21): ('rug_round', 72), ('env_interior', 22): ('scrying', 32),
    ('env_interior', 26): ('blue_fire', 32), ('env_interior', 30): ('rug_long', 76), ('env_interior', 35): ('bed_big', 42),
    ('env_interior', 39): ('crystal_pillar', 26), ('env_interior', 42): ('shelf_potions_b', 40), ('env_interior', 45): ('curio_cabinet', 38),
    ('env_interior', 46): ('lamp_pedestal', 24), ('env_interior', 51): ('workbench', 56), ('env_interior', 56): ('still_bench', 56),
    ('env_interior', 69): ('rug_square', 54), ('env_interior', 97): ('chest_iron', 32), ('env_interior', 107): ('armchair', 30),
    ('env_interior', 109): ('banner_moon', 22), ('env_interior', 40): ('planter', 36),
    ('env_misc', 17): ('palisade', 22),
}
# 0.7: world sprites made by recolouring another: name -> (source name, hue shift degrees, brightness)
DERIVED = {'stump_bog': ('stump', 0, 0.35), 'mushroom_lilac': ('mushroom_pale', 270, 1.0)}
# ground textures: name -> world index or rect, plus darkening
TILES = {
    'grass': ('w', 127), 'grass_b': ('w', 126), 'dirt': ('w', 142), 'sand': ('w', 143),
    'cobble': ('w', 115), 'cobble_b': ('w', 116),
}
