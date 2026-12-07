# presented by:

```
 __      __      ___            
|__) /\ (_  /\ |  |             
|__)/--\__)/--\|__|             
                                
 __ __  _____     __  __     __ 
(_ /  \|_  | |  |/  \|__)|_/(_  
__)\__/|   | |/\|\__/| \ | \__) 
                                
```

a new game called

```
 +-++-++-++-++-++-+ +-++-++-++-+
 |W||I||Z||A||R||D| |K||E||E||P|
 +-++-++-++-++-++-+ +-++-++-++-+
```

**M5Stack Core2 · Native ESP32**

A cozy top-down woodland wizard RPG with a character-driven shop loop by day and a compact keep-defense encounter by night.


                                              
```                                         
* *.:........ ..  ....................# .::* *          *    ..          .
:......... ...... ..::......:......::. :*:::..#*   .    *.                
:.. :..... .  ..........::................::::.:       ...                
...*.......... .. .........****.:..::.... ::..         .:..            .**
.**....................................:**. . :.      .::...           .  
..:... #..#.:.:* : ....:.:.#.*..:.:::..:::... .      ..:....            : 
.....  ..:.. .................... .:.....:..*       ..:::...           :*.
.:.....*:******..*......::....:::.. ...:...:.      ....: . ...        ::#*
*...::.... **:............     :.:....::.#.        ... :.......        .:.
..........::::.:::...........:: :.:::..... .     ....:::..... ..      ....
   .....:::........................:::            ..:...    .  .          
      . :..:..:..........::......  :            ....:.::....... .         
            .**.*:*.....*:*:**.               ......:....... ......       
: :                                .:        ..  :. .:::.......... .      
:::                                        :. .....:.......... .....      
::*::..          .           .           ...........           .........  
  .  .: .                  .*:**           . :: .::::............... ..   
.::*..: . .           ::*   *:::   #.:       .   .. ..... .               
..* .:.:.::..        **:.:     . .:**.          ..: .......... . .        
*.::: :.::::...        :**...:: :**.          *:::::.: ... :::......      
:::*:.:..:::.:. .          :.  .:.               .** :.*:**: ::....       
:..:::*:.:.:..:. .       *  **: . : .         :.:  :: ##:##::.:: .:       
::....:::. .. .: .         * . :*             * : **. ::***..*:: ::      :
 ..  . .... ::.. .      #:   :  :.**          *.  **. ##*##..*:.  .     . 
:::  *...:: :::...   :#.:.. .  . :..:*:       *:..**. ***#*:.*....:       
:.:. :::.:: :::...     **  .:::.   *:         :*::*.:*:***.:: ::::.       
:::  :::.:. .. ...         :.  *.           :**:.:**: .. ....... ..:.     
::::     . .:::...        :::::..           .*::*:*:......:.#*.*:.:..     
  ...:::::........         : .  *             ..:.:::***:**:*:.::...      
............:: ...        *.*.: :             :.....:.:***.:. ....:.      
:.:.... .... :: .. :      :.  . ::            :  *****.... *.:.::.:.      
.... :.:::...: .  :.      : .*: .:            :*..:...:*:*:.  .:: ::      
.... :*.  ... .:  .::    :. : .. :          * ..::::*.::.::.*.::.:..:*    
::.    . ...  :..  .: :*::.  .   .. ::  .**..::.*....:**.**::. .: .: ..:* 
: ..:*::::.:   . ....    :  :::.... .   .**. :....:::.:*:*:.*::.:... .:.: 
.... ..... ...:  . .   :...* : ..:.:.:  ..:.**::***.:.:*:*:....:.*.*:.... 
.... .: .......:.:... .**::.:.::. . .   : . :: .:::   ......:: *:..::.  . 
 ....:::::  ..:...... :::... ..*:* :.*  ...: :* .::.::::::::.. ::. ::.:.. 
   ......  .  ....:::  ...:::*..  ...  ..... ::.:* :***#:#**:*::*:::. . : 
::.::::::..:::*::::::       .:.  .  .  . .*::  *:              .... :: . .                                          
```

## Playing

You are the wizard. Tap anywhere to walk there; tap a thing to walk over and use it. Tap a
customer (or the counter) to serve them.

**By day** (6:00 to 19:00; the clock stops while a panel is open)

- **The shop.** Stock the shelves with brews, charms and gatherings. Buyers browse a shelf, then
  wait at the counter to pay. You can sell, haggle (half the time they pay half again, otherwise
  they walk off) or refuse. Others come in asking for something specific, and some bring quests.
- **The cauldron.** Brew any recipe you know; it bubbles away on the clock and you collect it later.
  The Experiment tab lets you throw two or three ingredients in and see what happens. A right
  combination teaches you its recipe; a wrong one makes sludge (which a goblin might buy).
- **The bookcase.** Research: more plots and shelves, stone walls, a twin cauldron, spells, sharper
  bolts, deeper mana, lanterns, and the paths into the deep wood and the crystal hollow.
- **The garden.** Plant seeds in a plot, water it each day (or let the rain do it, or tap the well
  to water everything), and harvest when it's ripe.
- **The forest.** Walk west off the grounds. Anything with a sparkle over it can be gathered;
  it grows back in two or three days. Gathering takes 10 minutes, chopping 20. The deep wood and
  the crystal hollow open through research and a certain fairy ring.
- **The bed.** After noon, rest until dusk.

**By night** the portal opens and things come for the keep. You get 40 seconds to place
defences (Build: snares, fire runes, ward totems, frost shards, barricades, spore mines) on the
path. The red dots show where they will walk. Tap **Start**, or wait. Then:

- The wizard bolts whatever is closest; tap a creature to focus on it.
- Tap a spell button, then the ground, to cast. Frost Nova and Familiar go off at once.
- Healing Draughts, Mana Tonics and Starfall Charms show up as quick buttons when you have them.
- Sneak goblins steal gold and run for the road; catch them to get it back.
- Every fifth night a boss comes.
- At dawn everything left lying about is swept up, and you get the night's spoils.

Renown comes from serving, quests and surviving. Each renown level teaches a recipe, and every
second level brings stranger visitors (and worse nights). The cast runs from the village baker,
through hedge witches, fox folk and moth witches, out to dragons and things from beyond.

**Buttons:** A = Bag, B = Journal, C = close / cancel.

**Saving:** saved automatically each morning, after research and every 45 seconds. Pick
*Continue* on the title screen to carry on.

## Building

```
pio run -e m5stack-core2                       # firmware
python tools/merge_bin.py --env m5stack-core2  # one merged .bin for the web flasher
```

CI does this on every push (the workflow is unchanged).

### The PC harness

`tools/host` runs the exact same game code on a PC with a scripted finger and writes screenshots,
so the game can be checked without a device.

```
tools/host/build.sh
tools/host/wkhost script.txt outdir [save.bin]
```

Script lines: `wait <s>`, `tap <x> <y>`, `btn A|B|C`, `shot <name>`, `tapobj <kind> <n>`,
`status`, `dbg`, `cheat gold|level|minute|night|nights|spells|all|map|visitor|research <n>`.
`tools/host/fuzz.cpp` is a soak test (thousands of random taps across days and nights); build it
with `-fsanitize=address,undefined` to catch memory errors.

## Layout

```
src/main.cpp          Core2 platform: screen push (DMA strips), touch to taps, tones, NVS save
src/game/core.h       shared basics, input, sound ids
src/game/data.*       all the content: items, recipes, crops, finds, the cast, quests, creatures
src/game/world.*      the three maps, walking (paths), the night flow field
src/game/game.*       state, clock, the wizard, saving
src/game/day.cpp      using things, garden, cauldron, shelves, visitors, dialogue, quests
src/game/night.cpp    waves, creatures and their tricks, defences, spells, loot
src/game/draw.cpp     world drawing, lighting, effects
src/game/ui.cpp       top bar, panels, dialogue, night controls
src/gen/assets.*      generated sprites, palette and font (do not edit; see below)
tools/assets/         extract_raw.py, catalog.py, build_assets.py
tools/host/           PC harness and soak test
art/reference/        the raw character and world sheets
art/extracted/        clean cut-outs from the raw sheets
art/pack/             the original asset pack (only its item icons are used)
```

## Art

Characters and world objects are cut straight from the raw sheets in `art/reference` (the
pack's own extractions were unreliable). Item icons come from the pack. See
`docs/ASSET_PIPELINE.md`.

