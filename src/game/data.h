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
  // ---- added in 0.5 (kept at the end so old saves line up) ----
  // the barrow downs
  IT_EARTHSTAR, IT_ELFCUP, IT_WOLFSBANE, IT_HELLEBORE, IT_YEW, IT_ELFSHOT, IT_SEED_WOLF, IT_SEED_HELL,
  // the later work
  IT_INK, IT_WOLFDRAUGHT, IT_PURGE, IT_OINTMENT, IT_MARS, IT_MIRROR, IT_STONESKIN, IT_ALKAHEST, IT_REDSTONE,
  IT_LYCH, IT_SENTINEL,
  // ---- added in 0.6: the river, the fen, the mid-realm ----
  IT_WILLOW, IT_MINT, IT_PEARL, IT_KINGFISHER, IT_SUNDEW, IT_BOGMYRTLE, IT_BOGIRON, IT_WISPLIGHT, IT_BELLBRONZE,
  IT_NIGHTGLASS, IT_NIGHTHEART, IT_WILLOWDRAUGHT, IT_HALCYON, IT_ROSSOLIS,
  // ---- added in 0.7: the still-room, the lost and found, the keeper before ----
  // herbs, finds and the realm's own stuff
  IT_MUGWORT, IT_WORMWOOD, IT_HENBANE, IT_POPPY, IT_MISTLETOE, IT_FERNSEED, IT_ELDERBERRY, IT_DECEIVER, IT_BOGOAK,
  IT_HAGSTONE, IT_STARCAP, IT_GOLDENBOUGH, IT_STARJELLY, IT_CARBUNCLE, IT_EMERALD,
  // what the new creatures leave
  IT_WOLFTOOTH, IT_PELT, IT_DRAGONBLOOD, IT_GRAVELINEN, IT_MIMICLOCK,
  // seed
  IT_SEED_MUGWORT, IT_SEED_WORMWOOD, IT_SEED_POPPY, IT_SEED_HENBANE,
  // lost things: the Mid-Realm is where they end up, and somebody always comes asking
  IT_CORNDOLLY, IT_HOURSBOOK, IT_BRASSKEY, IT_OLDMAP, IT_ASTROLABE, IT_SPYGLASS, IT_HAZELROD, IT_COLOURS, IT_ARMILLARY,
  // the cauldron's new work
  IT_TRAVELSALVE, IT_DREAMPILLOW, IT_ELDERROB, IT_HAGCHARM, IT_TOOTHCHARM, IT_BITTERS, IT_POPPYSYRUP, IT_HENBANEOIL,
  IT_GRUIT, IT_GLAMOUR, IT_ALLHEAL, IT_FERNCHARM, IT_REDINK, IT_WITCHPOST, IT_MUMMIA, IT_LAUDANUM, IT_MANTLE,
  IT_STARWORMWOOD, IT_CARBLAMP, IT_STRONGBOX, IT_TABLET, IT_QUINTESSENCE, IT_HOMUNCULUS, IT_SEAL, IT_ELIXIRVITAE,
  IT_LASTLAMP,
  // keepsake
  IT_KEYS,
  IT_COUNT
};
enum ItemCat : uint8_t { CAT_MAT = 0, CAT_DROP, CAT_SEED, CAT_BREW, CAT_CHARM, CAT_KEEP };
struct ItemDef { const char *name; uint16_t sprite; uint8_t cat; uint16_t value; const char *desc; };
extern const ItemDef ITEMS[IT_COUNT];
extern const char *const ITEM_NOTES[IT_COUNT];   // the grimoire: longer notes, in plain words

// ---------------- recipes (cauldron) ----------------
// where a thing is made (0.7.1): the cauldron and the bench from the start; the still and the athanor are uncovered by study
enum Station : uint8_t { ST_CAULDRON = 0, ST_BENCH, ST_STILL, ST_ATHANOR, ST_COUNT };
struct Recipe { uint8_t out, outN; uint8_t in[3]; uint8_t inN[3]; uint8_t minLevel; uint16_t minutes; uint8_t station; };
extern const Recipe RECIPES[];
extern const int RECIPE_COUNT;

// ---------------- crops ----------------
struct CropDef { uint8_t seed, yield; uint8_t days; uint16_t sprite; uint8_t yieldN; };
extern const CropDef CROPS[];
extern const int CROP_COUNT;
int cropForSeed(int seedItem);

// ---------------- forest finds ----------------
// zone: 0 forest edge, 1 deep wood, 2 crystal hollow, 3 barrow downs, 4 the river, 5 the fen.
// regrow: days until it can be picked again.
struct NodeDef { const char *name; uint16_t sprite; uint8_t item, nMin, nMax, extra; float extraChance; uint8_t zone; bool chop; uint8_t regrow;
                 uint8_t extra2; float extra2Chance; };   // a second, rarer find (0.7: mistletoe on the old oaks)
#define FOREST_ZONES 4
// how many spots each zone has, and the first spot's number (s.nodeReady is indexed by spot)
static const int FOREST_SLOTS[FOREST_ZONES] = {16, 14, 14, 14};
static const int FOREST_SLOT0[FOREST_ZONES] = {0, 16, 30, 44};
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
enum QuestReward : uint8_t { QR_GOLD = 0, QR_RECIPE, QR_PLOTS, QR_SHELF, QR_SPELL, QR_SEEDS, QR_KEEP, QR_ITEM };
struct QuestDef {
  const char *title, *offer, *done;
  uint8_t item, count, days;    // bring this many within this many days
  uint8_t reward; uint16_t rewardArg; uint16_t gold, renown;
  uint8_t minLevel;             // 0 = whenever the giver's tier comes; else not before this renown level
  uint8_t next;                 // 0.7: the same giver's next quest, offered once this one is done
  bool retry;                   // 0.7: offered again after it lapses (the story quests mustn't dead-end)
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

enum DefenceId : uint8_t { DF_SNARE = 0, DF_FIRERUNE, DF_WARD, DF_FROST, DF_BARRICADE, DF_SPOREMINE, DF_LYCH, DF_SENTINEL, DF_COUNT };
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
#define DEF_MAX_LEVEL 4   // the fourth level needs The Wardwright's Art (Game::defMaxLevel)
extern const DefenceDef DEFENCES[DF_COUNT];
extern const char *const GREATER_NAME[DF_COUNT];   // what three of a kind become, fused (0.7.1)
#define GREATER_LEVEL 5
// the spire: the tower's own lightning, rank by rank (0.7.1)
struct SpireRank { const char *name, *desc; uint16_t gold; uint8_t item, itemN, minLevel; uint8_t hops; float rate; bool stun; uint8_t bolts; };
extern const SpireRank SPIRE[6];   // [0] unused; ranks 1..5

enum SpellId : uint8_t { SP_FIREBALL = 0, SP_FROST, SP_LIGHTNING, SP_FAMILIAR, SP_COUNT };
struct SpellDef { const char *name; uint8_t mana; float cooldown; const char *desc; uint16_t icon; };
extern const SpellDef SPELLS[SP_COUNT];

// ---------------- research (the bookcase) ----------------
enum ResearchId : uint8_t { RS_PLOTS = 0, RS_SHELVES, RS_WALLS, RS_CAULDRON, RS_FIREBALL, RS_FROST, RS_LIGHTNING,
                            RS_FAMILIAR, RS_BOLT, RS_MANA, RS_LANTERNS, RS_DEEPWOOD, RS_HOLLOW,
                            // added in 0.5
                            RS_LOGS, RS_CELLAR, RS_WALLGARDEN, RS_BARROW, RS_WARDWRIGHT, RS_OSSUARY, RS_ATHANOR,
                            RS_CURTAIN, RS_STARGLASS,
                            // studies you can keep taking: research[] holds the rank
                            RS_R_WAND, RS_R_WALLS, RS_R_NAME,
                            // added in 0.6
                            RS_HALCYON, RS_BOGFORGE, RS_SANCTUS, RS_NIGHTLENS, RS_NIGHTHEART,
                            // added in 0.7
                            RS_STILLROOM, RS_LOSTFOUND, RS_ORRERY, RS_FETCH,
                            RS_FURNACE,   // 0.7.1: uncovers the athanor in the lab
                            RS_SPIRE,     // 0.7.1: wakes the tower's focus; its value is the spire's rank (1-5)
                            RS_GREATER,   // 0.7.1: three fully raised defences of a kind fuse into one
                            RS_COUNT };
// the studies you can keep taking (research[] holds the rank)
inline bool researchRepeats(int r) { return r == RS_R_WAND || r == RS_R_WALLS || r == RS_R_NAME; }
#define RS_MAX_RANK 20
// gold and itemN are the first rank's cost for the repeatable studies (each rank costs more)
struct ResearchDef { const char *name, *desc; uint16_t gold; uint8_t item, itemN; uint8_t minLevel; uint8_t needs; };
extern const ResearchDef RESEARCH[RS_COUNT];

int renownForLevel(int level);   // total renown needed to reach a level
#define MAX_LEVEL 30

// mushrooms that grow on the spawn logs (RS_LOGS), and what each looks like there
struct LogCrop { uint8_t item; uint16_t sprite; uint8_t days; };
struct MarketGood { uint8_t item; uint16_t price; uint8_t level; };
extern const MarketGood MARKET[];
extern const int MARKET_COUNT;
extern const LogCrop LOG_CROPS[];
extern const int LOG_CROP_COUNT;
