#pragma once
// All the game's content as tables: items, recipes, crops, forest finds, the visiting cast,
// quests, night creatures, defences, spells and research.
#include "core.h"

// ---------------- items ----------------
enum ItemId : uint8_t {
  IT_NONE = 0,
  // forest and garden
  IT_TWIGS, IT_LOG, IT_SAGE, IT_REDCAP, IT_TANCAP, IT_GLOWCAP, IT_VIOLETCAP, IT_REDBERRY, IT_NIGHTBERRY, IT_APPLE,
  IT_MANDRAKE, IT_MOONFLOWER, IT_FIREBLOOM, IT_SUNBLOOM, IT_FEATHER, IT_AMBER, IT_QUARTZ, IT_AMETHYST, IT_FROST,
  IT_MOONSTONE, IT_PUMPKIN, IT_GRAPES,
  // from the night
  IT_BONE, IT_SKULL, IT_ECTO, IT_EMBER, IT_EYE, IT_STARSTONE, IT_RUBY, IT_WING, IT_HORN,
  // seeds
  IT_SEED_SAGE, IT_SEED_PUMPKIN, IT_SEED_MOON, IT_SEED_NIGHT, IT_SEED_GLOW, IT_SEED_FIRE,
  // brews
  IT_HEAL, IT_MANA, IT_SLEEP, IT_LUCK, IT_FIRETONIC, IT_LOVE, IT_GHOSTBREW, IT_ELIXIR, IT_LANTERN, IT_SLUDGE,
  IT_THERIAC, IT_WEAPONSALVE, IT_WITCHBOTTLE, IT_AQUAVITAE, IT_MOLY, IT_CORPSECANDLE,
  // charms that become defences
  IT_SNARE, IT_FIRERUNE, IT_WARD, IT_FROSTSHARD, IT_BARRICADE, IT_SPOREMINE, IT_STARFALL,
  // keepsakes
  IT_LETTER, IT_COMPASS, IT_HOURGLASS, IT_CLOCKWORK, IT_TOME,
  IT_COUNT
};
enum ItemCat : uint8_t { CAT_MAT = 0, CAT_DROP, CAT_SEED, CAT_BREW, CAT_CHARM, CAT_KEEP };
struct ItemDef { const char *name; uint16_t sprite; uint8_t cat; uint16_t value; const char *desc; };
extern const ItemDef ITEMS[IT_COUNT];
extern const char *const ITEM_NOTES[IT_COUNT];   // the grimoire: longer notes, in plain words

// ---------------- recipes (cauldron) ----------------
struct Recipe { uint8_t out, outN; uint8_t in[3]; uint8_t inN[3]; uint8_t minLevel; uint16_t minutes; };
extern const Recipe RECIPES[];
extern const int RECIPE_COUNT;

// ---------------- crops ----------------
struct CropDef { uint8_t seed, yield; uint8_t days; uint16_t sprite; uint8_t yieldN; };
extern const CropDef CROPS[];
extern const int CROP_COUNT;
int cropForSeed(int seedItem);

// ---------------- forest finds ----------------
struct NodeDef { const char *name; uint16_t sprite; uint8_t item, nMin, nMax, extra; float extraChance; uint8_t zone; bool chop; };
extern const NodeDef NODES[];
extern const int NODE_COUNT;

// ---------------- the cast ----------------
enum VisitorKind : uint8_t { VK_BUYER = 0, VK_REQUEST, VK_QUEST, VK_SPECIAL };
struct VisitorDef {
  const char *name, *title;
  uint16_t sprite, portrait;
  uint8_t tier;        // 0 village folk .. 5 things from beyond
  uint8_t kind;
  uint8_t want, wantN;          // request: the item; buyer: a favourite (IT_NONE = anything)
  uint16_t pay;                 // what they pay on top of the item's worth
  const char *hello, *ask, *thanks, *sorry;
  uint8_t quest;                // for VK_QUEST / VK_SPECIAL: which quest/event
};
extern const VisitorDef VISITORS[];
extern const int VISITOR_COUNT;

// ---------------- quests ----------------
enum QuestReward : uint8_t { QR_GOLD = 0, QR_RECIPE, QR_PLOTS, QR_SHELF, QR_SPELL, QR_SEEDS, QR_KEEP };
struct QuestDef {
  const char *title, *offer, *done;
  uint8_t item, count, days;    // bring this many within this many days
  uint8_t reward; uint16_t rewardArg; uint16_t gold, renown;
};
extern const QuestDef QUESTS[];
extern const int QUEST_COUNT;

// ---------------- the night ----------------
enum EnemyAbility : uint8_t { EA_NONE = 0, EA_SPLIT, EA_THIEF, EA_FLY, EA_RANGED, EA_EXPLODE, EA_REGEN, EA_GHOST,
                              EA_HEAL, EA_SUMMON, EA_BURN, EA_ARMOR, EA_SABOTEUR, EA_BEAM, EA_FREEZE };
struct EnemyDef {
  const char *name; uint16_t sprite;
  uint8_t tier; uint16_t hp; float speed; uint8_t dmg; uint8_t ability; uint8_t drop; float dropChance;
  const char *note; bool boss;
};
extern const EnemyDef ENEMIES[];
extern const int ENEMY_COUNT;

enum DefenceId : uint8_t { DF_SNARE = 0, DF_FIRERUNE, DF_WARD, DF_FROST, DF_BARRICADE, DF_SPOREMINE, DF_COUNT };
// night defences. Towers stand beside the creatures' route and fire; traps lie on the route;
// barricades block it (creatures go round if they can, smash through if they can't).
enum DefKind : uint8_t { DK_TOWER = 0, DK_TRAP, DK_BLOCK };
struct DefenceDef {
  const char *name; uint8_t item; uint16_t sprite; uint8_t kind;
  uint16_t cost;            // essence to build without a charm (a charm from the bag builds it free)
  uint16_t hp;              // barricades only
  float range, dmg, rate;   // reach in px, damage per hit, seconds between hits
  uint8_t minLevel;         // renown level that unlocks it
  const char *desc;
};
#define DEF_MAX_LEVEL 3
extern const DefenceDef DEFENCES[DF_COUNT];

enum SpellId : uint8_t { SP_FIREBALL = 0, SP_FROST, SP_LIGHTNING, SP_FAMILIAR, SP_COUNT };
struct SpellDef { const char *name; uint8_t mana; float cooldown; const char *desc; uint16_t icon; };
extern const SpellDef SPELLS[SP_COUNT];

// ---------------- research (the bookcase) ----------------
enum ResearchId : uint8_t { RS_PLOTS = 0, RS_SHELVES, RS_WALLS, RS_CAULDRON, RS_FIREBALL, RS_FROST, RS_LIGHTNING,
                            RS_FAMILIAR, RS_BOLT, RS_MANA, RS_LANTERNS, RS_DEEPWOOD, RS_HOLLOW, RS_COUNT };
struct ResearchDef { const char *name, *desc; uint16_t gold; uint8_t item, itemN; uint8_t minLevel; uint8_t needs; };
extern const ResearchDef RESEARCH[RS_COUNT];

int renownForLevel(int level);   // total renown needed to reach a level
