# Dialogue (internal review)

Every line a visitor can say, from `src/game/data.cpp`. Regenerate with `python3 tools/devpack/dump_dialogue.py`.

Each visitor: **hello** is said on arrival at the counter; **ask** follows it for requests; **thanks** / **sorry** close the conversation.


## Tier 0: the village

**Nell Thistle**, Baker: request wants 1 x Smudge Lantern

- hello: "My oven hums hymns at midnight. All four verses."
- ask: "A smudge lantern, to smoke out whatever's singing?"
- thanks: "Not a peep last night. I nearly missed it."
- sorry: "I'll learn the words, then."

**Mara Moss**, Herbalist: request wants 2 x Vervain

- hello: "My tinctures have gone flat. Village vervain's poor this year."
- ask: "Two sprigs from your garden? Tower-grown takes a blessing."
- thanks: "Smell that. That's what it's meant to smell like."
- sorry: "River vervain, then. It sulks, but it's free."

**Rosa Wren**, Seamstress: buyer (favourite: Vulnerary Balm)

- hello: "Pricked myself on a needle that wasn't in my hand."
- thanks: "Ta. I'm burning that needle."
- sorry: "Nothing for me today, then."

**Old Tobin**, Woodcutter: request wants 1 x Vulnerary Balm

- hello: "Axe turned in my hand. On its own. I'd swear to it."
- ask: "Something for this cut, before the wife sees?"
- thanks: "Not a mark. She'll never know."
- sorry: "A clean sock and a prayer, then."

**Brann**, Blacksmith: buyer (favourite: Aqua Vitae)

- hello: "Forge has run hot as a tongue all week. What've you got that's strong?"
- thanks: "Good. Burns going down."
- sorry: "Water it is. Bah."

**Hollis Fenn**, Farmer: request wants 1 x Blackthorn Snare

- hello: "Something's at the turnips. Something with too many knees."
- ask: "One of your blackthorn snares?"
- thanks: "If it's still in there come morning, I'll bring it you."
- sorry: "I'll sit up with the pitchfork. And the dog."

**Pip**, Village lad: buyer (favourite: Caput Mortuum)

- hello: "Mum says I'm not to touch anything. Is that a dead head?"
- thanks: "It's WARM. Brilliant."
- sorry: "Aww."

**Granny Bell**, Knows everybody: request wants 1 x Dwale

- hello: "Haven't slept since Michaelmas. Don't ask me why. I know why."
- ask: "A spoon of dwale? Just the one spoon, mind."
- thanks: "There. Now I can stop listening to the walls."
- sorry: "I'll count the knocks again."

**Fennick**, Bard: buyer (favourite: Philtre of Venus)

- hello: "I'm writing a ballad about your tower. It needs a love interest."
- thanks: "Verse four is yours."
- sorry: "Then the ballad will have to rhyme with 'alone'."

**Captain Dorne**, Village watch: request wants 2 x Vulnerary Balm

- hello: "Three of my lads saw lights on the old road. Two came back."
- ask: "Two pots of balm for the watch house."
- thanks: "I'll say they're from you. They'll stand straighter."
- sorry: "Clean rags and courage, then."

**Tamsin**, Shepherd's girl: request wants 3 x Hawthorn Haws

- hello: "Bessie ate a mushroom in the wood and now she glows at night."
- ask: "Gran says haws settle a fey stomach. Three?"
- thanks: "She's only a bit glowy now. That's fine!"
- sorry: "We'll use her for a lamp, I suppose."

**Wenna**, Washerwoman: buyer (favourite: anything)

- hello: "The stains on the vicar's shirts move when I'm not looking."
- thanks: "That'll do me."
- sorry: "Just looking, love."

**Ottilie**, Farmwife: request wants 1 x Witch Bottle

- hello: "Every pail curdles. Somebody's put the evil eye on our Daisy."
- ask: "Could you make a witch bottle, to send it back where it came from?"
- thanks: "Whoever it was will be curdling themselves by Sunday."
- sorry: "Then I'll knock on every door till somebody flinches."

**Gilly**, Little sister: buyer (favourite: Apple of Avalon)

- hello: "Can you really turn into a frog? Do it. Go on."
- thanks: "I'm going to wish on it. It's a secret what."
- sorry: "Okay bye!"

**Hamish**, Miner: request wants 2 x Blackthorn Snare

- hello: "When we knock in the deep shaft, something knocks back. Politely."
- ask: "Two snares for the shaft mouth. In case it comes up."
- thanks: "Ta. We'll knock quieter, an' all."
- sorry: "We'll stop knocking, then."

**Corin**, Baker's boy: buyer (favourite: Smudge Lantern)

- hello: "Nell sent me. The oven's started on the descant."
- thanks: "She says ta and put it on her slate."
- sorry: "She'll be cross. Not with you. Just cross."

**Mayor Pottle**, The mayor: quest giver (quest 1)

- hello: "Ahem. A civic matter, wizard."

**Beatrix**, Cook: request wants 3 x Inkcap

- hello: "Somebody's hexed my stew. It hums. The vicar noticed."
- ask: "Three inkcaps? The old book says they drink up a hex."
- thanks: "Silent soup. You've no idea."
- sorry: "The stew hums on, then."

**Old Mother Hubb**, Wise woman: quest giver (quest 2)

- hello: "Sit down, child. There's a task coming to you."


## Tier 1: travellers and forest folk

**Sir Rowan**, Retired adventurer: request wants 1 x Weapon-Salve

- hello: "Your tower has a reputation. So did I, once."
- ask: "Weapon-salve. I'll dress the sword. The knee can fend for itself."
- thanks: "Paracelsus would be proud. Whoever he was."
- sorry: "I'll limp on. It's what knees are for."

**Lysa Quill**, Wandering ranger: request wants 2 x Blackthorn Snare

- hello: "Wolves on the north road. Their eyes are the wrong colour."
- ask: "Two blackthorn snares?"
- thanks: "Iron didn't hold them. Thorn might."
- sorry: "Rope, then, and a lot of it."

**Bramble**, Mushroom gatherer: request wants 3 x Fly Agaric

- hello: "The ring sang all last night. It wants something red."
- ask: "Three fly agarics, to lay in the ring?"
- thanks: "It'll stop singing now. Or start a new one."
- sorry: "The little ones will wait. They're good at waiting."

**Hopwick**, Rabbit merchant: special (quest 3)

- hello: "Seeds! From the far side of the hedge! Ears up, wizard!"


## Tier 2: the uncanny

**Reynard**, Fox of fortune: request wants 1 x Jovial Elixir

- hello: "A fox makes his own luck. Tonight he'd like a little help."
- ask: "One jovial elixir. There's a card game. There's a goose."
- thanks: "The goose won't know what hit it."
- sorry: "Then I'll cheat the honest way."


## Tier 1: travellers and forest folk

**Grumph**, Toad merchant: buyer (favourite: Caput Mortuum)

- hello: "Croak. Your failures, wizard. I buy them."
- thanks: "Fine dead head. Croak."
- sorry: "Croak."

**Mossbeard**, Forest dwarf: request wants 3 x Oak Heartwood

- hello: "Me house fell down again. Something big keeps sitting on it."
- ask: "Three lengths of your oak. Big things don't sit on wizard oak."
- thanks: "Back up by supper. Let it try."
- sorry: "I'll kip with the badger. He snores."

**Tilda Cask**, Pack dwarf: buyer (favourite: Moly)

- hello: "I trade with the fair folk. You want a clear head for it."
- thanks: "Fair's fair. They won't get a word past me now."
- sorry: "Then I'll stuff my ears with wool and hope."

**Wynn**, Archer of the wood: request wants 2 x Owl Feather

- hello: "Arrows fletched with owl fly silent. The deer never hear them."
- ask: "Two owl feathers?"
- thanks: "Not a whisper. Thank you."
- sorry: "Goose, then. Goose honks the whole way."

**Brother Ash**, Travelling monk: buyer (favourite: Vulnerary Balm)

- hello: "I walk the pilgrim roads. My feet have opinions."
- thanks: "God keep your tower. He'd better."
- sorry: "Peace anyway."

**Ffion**, Twig sprite: request wants 2 x Vervain

- hello: "The rowan told me about you. Rowans gossip."
- ask: "Two vervain for my nest? It keeps the jays out."
- thanks: "Soft and green! I'll name a leaf after you."
- sorry: "Moss, then. Moss doesn't keep anything out."

**Puddleglum**, Frog-folk fisher: request wants 1 x Dwale

- hello: "There's a pike in the millpond as long as a door."
- ask: "A drop of dwale. For the pike. Mostly for the pike."
- thanks: "Hee. Sleepy pike."
- sorry: "Ribbit. Then it eats the ducks again."

**Captain Thrae**, Red blade: request wants 1 x Salamander Tincture

- hello: "My company winters in the hills. Two lads have lost toes already."
- ask: "A salamander tincture. A spoonful each, in the snow."
- thanks: "That'll keep their boots full of feet."
- sorry: "Then we burn the wagons."

**Mistress Hesper**, Hedge witch: quest giver (quest 4)

- hello: "Another witch in my wood? Let's see what you're made of."

**Bertram Bloom**, Garden enthusiast: buyer (favourite: anything)

- hello: "Is that belladonna by your well? Splendid. Lethal, splendid."
- thanks: "Capital! Capital."
- sorry: "Another day!"

**Ruth Tallow**, Candle maker: request wants 1 x Amber

- hello: "My vigil candles keep blowing out. There's no draught."
- ask: "A bead of amber for the wick-holder? It's an old trick."
- thanks: "That'll burn till dawn. Whoever's blowing can sulk."
- sorry: "Then the vigil keeps in the dark."

**The Bear**, Is a bear: request wants 4 x Apple of Avalon

- hello: "..."
- ask: "...apples. The good ones. Four."
- thanks: "Hrrm. (pleased)"
- sorry: "Hrrm. (not pleased)"

**Odo**, Cat burglar: buyer (favourite: Corpse Candle)

- hello: "I'm not here. You never saw me. Nice shelves."
- thanks: "Pleasure doing no business."
- sorry: "Never mind. I was never here."


## Tier 2: the uncanny

**Madame Moth**, Wandering witch: request wants 1 x Aether Tincture

- hello: "Your aura is a disgrace, darling, but the shop has promise."
- ask: "Your best aether tincture. I'll know if it's second best."
- thanks: "Clear. Bright. Adequate. I'll tell nobody."
- sorry: "How very disappointing."

**The Plague Doctor**, Physician: request wants 2 x Theriac

- hello: "The fever is in Marrowby. I go where it goes."
- ask: "Two theriacs. The real thing, not market treacle."
- thanks: "Then Marrowby lives. Most of it."
- sorry: "Then I must be quicker than the fever."

**Greenwatch**, Hooded stranger: buyer (favourite: Dreaming Bolete)

- hello: "Your door doesn't creak. You oil it with something."
- thanks: "We will remember this."
- sorry: "We will remember this too."

**Lady Pale**, Ghostly noble: request wants 1 x Ghostsight Collyrium

- hello: "Dead since the old king. My husband walks straight through me."
- ask: "An eyewash for him. I'd like to be seen, once."
- thanks: "He saw me. He dropped his soup. It was wonderful."
- sorry: "Then I'll knock things off shelves like a common spirit."

**Wicker Jack**, Woven man: request wants 6 x Rowan Twigs

- hello: "I'm unravelling. A little at the elbows. A lot at the heart."
- ask: "Six rowan twigs, to weave me shut."
- thanks: "Tight as a basket. Thank you, weaver."
- sorry: "I'll creak along, then, and shed."

**Mother Morel**, Mushroom elder: quest giver (quest 5)

- hello: "The ring has been asking after you, tall one."

**Sprout**, Very small: request wants 1 x Foxfire

- hello: "!!!"
- ask: "!! (points at the foxfire, then at the dark)"
- thanks: "!!!!! (glows a little too)"
- sorry: "... (goes back into the dark)"

**Ilsa**, Night apprentice: request wants 2 x Aether Tincture

- hello: "My master wants two tinctures by moonrise. I burnt mine."
- ask: "Two aether tinctures? I'll say I made them."
- thanks: "He'll never know. Probably. Don't tell him."
- sorry: "It's a newt for me, then."

**Gearleaf**, Tinkerer: quest giver (quest 6)

- hello: "Your cauldron's got a rattle. I heard it from the road."

**Snapjaw**, Polite plant: request wants 2 x Knucklebone

- hello: "I've been vegetarian since spring. Mostly."
- ask: "Two knucklebones. For the soil. My soil."
- thanks: "Crunch. I mean: thank you."
- sorry: "Snap. (politely)"

**Lord Velvetine**, Gentleman: buyer (favourite: Philtre of Venus)

- hello: "One dines with a duchess at eight. One must be irresistible."
- thanks: "Splendid. One shall be insufferable."
- sorry: "One shall dine on charm alone. Grim."

**Squire Bones**, Skeleton, friendly: request wants 1 x Knucklebone

- hello: "Lost a finger in the wars. Which wars? Yes."
- ask: "Any knucklebone will do. I'm not proud."
- thanks: "Perfect fit! Rattle rattle."
- sorry: "I'll point with my elbow."

**Nightingale**, Shadow courier: special (quest 7)

- hello: "Letter for the keeper of the tower. No signature needed."

**The Fogling**, Blue ghost: buyer (favourite: Ectoplasm)

- hello: "Ooo. Is this the shop? Are you the shop man? Ooo."
- thanks: "Ooooo!"
- sorry: "Oo..."

**Archivist Corm**, Crow scholar: request wants 1 x Owl Feather

- hello: "Caw. Copying the Picatrix. Caw. Page nine hundred."
- ask: "One owl feather for a quill. Don't tell Hollowell."
- thanks: "Caw! The marginalia will be magnificent."
- sorry: "Caw. I'll write with my foot."

**Sister Antlered**, Forest druid: quest giver (quest 8)

- hello: "The old wood turned over in its sleep. You felt it."


## Tier 3: the strange

**Bonewhisper**, Skeleton mage: request wants 1 x Ghostsight Collyrium

- hello: "The dead talk about your wards, keeper. Favourably."
- ask: "A collyrium strong enough to show the dead to each other."
- thanks: "They'll stop bumping into each other now. Thank you."
- sorry: "Then they'll go on gossiping blind."

**Mossback**, Young treant: request wants 4 x Oak Heartwood

- hello: "Creeeak. The roots are restless. Something walks under them."
- ask: "Four lengths of oak. To splint my brothers."
- thanks: "Creeeak. (grateful)"
- sorry: "Creeeak. (patient. very patient.)"

**Vesper**, Violet ghost: request wants 3 x Moonwort

- hello: "I drift. You don't mind? I'll mind the floor."
- ask: "Three moonwort, for my grave? No one's brought flowers in years."
- thanks: "Silver. They remembered I liked silver."
- sorry: "Bare stone, then. It's quieter."

**Grimble Gourd**, Pumpkin head: request wants 3 x Pumpkin

- hello: "I'm looking for my brothers. Has anybody carved them?"
- ask: "Three pumpkins. I'll know which ones."
- thanks: "There you are! Oh, you've all grown."
- sorry: "Lonely patch, this."

**The Ghoul Next Door**, Neighbour: buyer (favourite: Skull)

- hello: "Hello, neighbour! Could I borrow a cup of skull?"
- thanks: "Delightful. I'll bring the cup back."
- sorry: "Next time!"

**Imperia**, Imp, tiny: request wants 2 x Salamander Ember

- hello: "COLD. Your world is COLD. How do you STAND it."
- ask: "Two salamander embers. For my pockets."
- thanks: "Ahhh. Toasty. I could almost stay."
- sorry: "Brrrr. I'm telling."

**Silent Sister**, Hooded rogue: buyer (favourite: Dwale)

- hello: "..."
- thanks: "... (a nod)"
- sorry: "..."

**Professor Hollowell**, Owl scholar: quest giver (quest 9)

- hello: "Hoo. I've been charting your raids. They keep time."

**Duchess Gloam**, Lady of shadows: request wants 2 x Jovial Elixir

- hello: "I'm playing for a castle tonight. I intend to win it."
- ask: "Two jovial elixirs. Jupiter owes me a favour."
- thanks: "The castle is as good as mine. I'll send a postcard."
- sorry: "Then I'll win it on talent. How tiresome."

**Grizzlebeard**, Old ogre: request wants 3 x Smudge Lantern

- hello: "OGRE NOT AFRAID OF DARK. Ogre just asking."
- ask: "THREE SMUDGE LANTERN. For cave. Please."
- thanks: "CAVE NOT SCARY NOW. OGRE HAPPY."
- sorry: "Ogre sad. Ogre leave. Quickly."

**Wren of the Deep**, Moss golem: request wants 6 x Vervain

- hello: "...stone... grinding... a long walk up..."
- ask: "...six vervain... for the moss on me..."
- thanks: "...green... again..."
- sorry: "...grey... then..."

**The Lantern Keeper**, Keeps lanterns: special (quest 10)

- hello: "Your lamps go out at night, don't they? I could see to that."


## Tier 4: the otherworldly

**Voidling**, Eldritch client: request wants 1 x Aurum Potabile

- hello: "The stars inside my coat are hungry. Hush, stars."
- ask: "Drinkable gold. The Great Work, in a bottle."
- thanks: "Delicious. The stars approve. One of them winked."
- sorry: "The stars will wait. They always wait."

**The Quiet Guest**, Unknown: request wants 1 x Dwale

- hello: "May I stand by your fire a while? I won't take any of it."
- ask: "Something to let me sleep. It's been a very long time."
- thanks: "Thank you. I'll close my eyes now. Don't wait up."
- sorry: "I understand. I'll keep standing."

**Kaelor**, Crystal knight: request wants 2 x Amethyst

- hello: "My armour sings when I walk. Lately it's gone flat."
- ask: "Two amethysts, to retune the cuirass."
- thanks: "Ah. A perfect fifth."
- sorry: "I shall clank in a minor key."

**Sorrowind**, Tall wraith: request wants 3 x Ectoplasm

- hello: "I keep what the night leaves behind. You have some."
- ask: "Three jars of ectoplasm. I'll know if it's last week's."
- thanks: "Mm. A good year. Somebody's grandmother."
- sorry: "The night will provide. It always does."

**Seraphine**, Sorceress: quest giver (quest 11)

- hello: "You've grown. Shall we find out how much?"

**Whisker**, Purple cat: buyer (favourite: anything)

- hello: "Mrrp. I've come to judge your shop. Don't watch me."
- thanks: "Mrrp. Acceptable. I'll knock it off a table later."
- sorry: "Mrrp. Not today. Not any day."

**The Watcher's Child**, Eye of the deep: request wants 1 x Watching Eye

- hello: "we see you. we are told that is rude. we see you anyway."
- ask: "one watching eye. for a sibling who lost theirs."
- thanks: "now we all see. thank you, keeper."
- sorry: "we will look elsewhere. we are good at looking."

**Gargolith**, Gargoyle, retired: request wants 1 x Gargoyle Pinion

- hello: "Six hundred years on a cathedral. Then the pigeons won."
- ask: "A gargoyle pinion. Any size. I'm not fussy."
- thanks: "I shall perch again. Somewhere without pigeons."
- sorry: "Ground-bound, then. Like a common statue."

**Old Ember**, Fire elemental: request wants 3 x Salamander Tincture

- hello: "Don't mind the floor. I'm mostly contained."
- ask: "Three salamander tinctures. Snacks for the road."
- thanks: "CRACKLE. Delicious. Your floor survived. Mostly."
- sorry: "Then I'll eat a hedge on the way home."


## Tier 5: from beyond (and the barrow road)

**The Last Regular**, Familiar stranger: request wants 1 x Aurum Potabile

- hello: "You know me by now. You've always known me."
- ask: "The usual. You know the one."
- thanks: "Exactly right. As always."
- sorry: "Next time, then. There's always a next time."

**Vorthax the Unbound**, A dragon, visiting: request wants 2 x Draconite

- hello: "I come in peace. Today. Don't make me say 'today' again."
- ask: "Two draconites. They were my brother's. Don't ask."
- thanks: "You may keep your tower. Another century."
- sorry: "Pity. I was growing fond of this tower."

**Frostmother**, White dragon: request wants 3 x Rime Shard

- hello: "Such a warm little shop. I could fix that."
- ask: "Three rime shards. My hoard is sweating."
- thanks: "Cold. Perfect. You may live through the winter."
- sorry: "Then I'll make it cold myself. Starting here."

**The Hollow Saint**, Starlit shroud: quest giver (quest 12)

- hello: "The door you keep. Do you know what's on the other side?"

**The Beholden**, Eye from beyond: request wants 2 x Star-Iron

- hello: "WE HAVE COME A VERY LONG WAY. FURTHER THAN THE WORD."
- ask: "TWO PIECES OF STAR-IRON. FOR THE JOURNEY HOME."
- thanks: "WE WILL TELL THE STARS OF YOU. THEY WILL BE POLITE."
- sorry: "WE WILL WAIT. WE ARE VERY GOOD AT WAITING."


## Tier 3: the strange

**Scrivener Pike**, Copyist: request wants 2 x Oak-Gall Ink

- hello: "The abbey wants forty psalters by Lent and my ink's gone to tea."
- ask: "Two bottles of your oak-gall ink?"
- thanks: "Black as a crow's eye. God bless your oak."
- sorry: "Tea it is. God will have to squint."

**Sister Ermengarde**, Illuminator: buyer (favourite: Oak-Gall Ink)

- hello: "I paint the gold letters. Somebody has to do the black ones."
- thanks: "Lovely. It'll outlast the abbey."
- sorry: "I'll ask the crows for some."


## Tier 5: from beyond (and the barrow road)

**Ulric Grey**, Shepherd: request wants 1 x Wolfsbane Draught

- hello: "Lost six ewes this month. Found them. Most of them."
- ask: "A wolfsbane draught. It's not for the wolf. It's for my brother."
- thanks: "He'll sleep in the barn tonight. Locked in. His idea."
- sorry: "Then I'll sit up with him again. Him and the shears."

**Hob Underhill**, Barrow-digger: request wants 3 x Earthstar

- hello: "Dug into the long barrow on the hill. Wish I hadn't."
- ask: "Three earthstars, for the toll. You don't dig there without paying."
- thanks: "They'll let me out the other end now. Probably."
- sorry: "In I go with empty pockets, then. Tell my wife."

**Gethin**, Fletcher: request wants 4 x Yew Sprig

- hello: "Longbows want yew, and every churchyard I ask says no."
- ask: "Four sprigs of barrow yew? It grows straighter on the dead."
- thanks: "Good wood. I won't ask what it's been drinking."
- sorry: "Ash bows, then. They'll do. They won't do well."

**Old Puckle**, Mushroom-folk: buyer (favourite: Scarlet Elf Cup)

- hello: "Don't look at me like that. We're cousins, more or less."
- thanks: "Ooh, a red one. Don't tell my mother."
- sorry: "Back under the leaves, then."

**Widow Harrow**, Sheep farmer: quest giver (quest 13)

- hello: "It's my boy, wizard. And it's the moon."


## Tier 6: the downs' own people (level 12)

**Brother Caddoc**, Exorcist: request wants 2 x Hellebore Purge

- hello: "Three possessions this week. One of them was a goose."
- ask: "Two hellebore purges. The goose won't take it. The farmer will."
- thanks: "Out it comes. Mind your shoes."
- sorry: "Prayer, then. It takes longer and they bite."

**Sabine**, Witch of the hill: request wants 1 x Flying Ointment

- hello: "We meet on the hill at the dark of the moon. My broom's gone soft."
- ask: "A pot of flying ointment? The real stuff, not the Ludlow muck."
- thanks: "Look up on Friday night. Wave, if you like."
- sorry: "Walking, then. Uphill. In the dark. Again."

**Captain Ysolde**, Sellsword: request wants 1 x Elixir of Mars

- hello: "My company's been paid to hold a bridge against something big."
- ask: "An elixir of Mars. Just the one. For me, not the lads."
- thanks: "Tuesday's my lucky day now."
- sorry: "We'll hold it the usual way. Badly."

**Amanita**, Ring dancer: buyer (favourite: Earthstar)

- hello: "We dance in the ring till sunrise. I only stopped by for the shoes."
- thanks: "Star-shaped! You know how to treat a girl."
- sorry: "I'll dance without, then."

**Mother Agnes**, Abbess: quest giver (quest 14)

- hello: "I've walked from the abbey, wizard. Our abbot's in the bell tower."

**The Barrow Herald**, Of the hollow hill: quest giver (quest 15)

- hello: "The hollow hill sends greetings. And a bill."


## Tier 7: the masters (level 16)

**Doctor Mortlake**, Scryer: request wants 1 x Black Mirror

- hello: "I've been talking to an angel through a soup spoon. It isn't ideal."
- ask: "A black mirror. The angel's asked me to get a proper one."
- thanks: "Ah. Much clearer. It says hello."
- sorry: "Spoon it is. The angel sighs a lot."

**Old Gawen**, Champion of the lists: request wants 1 x Stoneskin Draught

- hello: "Forty years in the lists. My bones have opinions now."
- ask: "A stoneskin draught. Just the one joust, and I'm done."
- thanks: "I'll lose gracefully. And in one piece."
- sorry: "One more black eye won't show."

**Magister Vell**, Imperial alchemist: request wants 1 x Alkahest

- hello: "The Emperor wants the alkahest. The Emperor's flasks have stopped answering."
- ask: "A dose of alkahest, and whatever you keep it in."
- thanks: "Remarkable. My guild will be sick with envy."
- sorry: "I'll tell him it was stolen. Again."

**Grimalkin**, Queen of cats: request wants 2 x Wolfsbane Draught

- hello: "The village dogs have got ideas above their station."
- ask: "Two wolfsbane draughts. Not to cure them. To remind them."
- thanks: "Good. They'll sit when they're told."
- sorry: "Then I'll remind them myself."

**Nettle**, Goblin ambassador: buyer (favourite: Stoneskin Draught)

- hello: "The Goblin King sends regards, and a long list of complaints."
- thanks: "The King will be delighted. Or bite someone."
- sorry: "The King will hear of this."

**The Red Bird**, Herald of the Work: quest giver (quest 16)

- hello: "Black, white, yellow, red. You're nearly there, keeper."


## Quests

**0. The Lantern Walk**: bring 2 x Smudge Lantern within 6 days (QR_PLOTS)

- offer: "Every Allhallows the town walks the old road with lights. Last year, something walked home with us. Bring 2 smudge lanterns within 6 days."
- done: "Nothing followed us home. The council's grateful: here's the deed to the old field by your garden."

**1. Hubb's Knees**: bring 2 x Vulnerary Balm within 3 days (QR_RECIPE)

- offer: "My knees ache when the night things walk. Bring me 2 pots of balm in 3 days and I'll give you something better than balm."
- done: "Now listen. St John's wort, an owl's feather, rock crystal, under Jupiter. That's luck. You didn't hear it from me."

**2. Hopwick's Seed Cart**: bring 0 x anything within 0 days (QR_SEEDS)

- offer: "Seeds from the far side of the hedge! Five for 30 gold. Don't ask which hedge."
- done: "Plant them by moonlight. Or don't. They'll grow regardless!"

**3. A Witch's Wager**: bring 2 x Dwale within 2 days (QR_GOLD)

- offer: "Two doses of dwale by the day after tomorrow. Can't do it, and the wood is mine. Can, and I'll pay."
- done: "Hm. Clean work. Your winnings. And some advice for free: a puffball censer by the door."

**4. The Fairy Ring**: bring 4 x Fly Agaric within 5 days (QR_GOLD)

- offer: "The ring is hungry and the deep paths are shut. Lay four fly agarics in it within five days, and they'll open."
- done: "The ring's fed. The deep wood will let you in now. Mind your manners in there."

**5. The Twin Retort**: bring 3 x Rock Crystal within 5 days (QR_GOLD)

- offer: "Three rock crystals and I'll fit a second retort to your cauldron. Twice the brewing, half the waiting."
- done: "Tick, whirr, clunk. Done! I wouldn't stand quite that close to it."

**6. A Sealed Letter**: bring 0 x anything within 0 days (QR_GOLD)

- offer: "Keeper. On the fifth night something comes that is larger than the others. Build well. A friend."

**7. The Waking Wood**: bring 2 x Mandrake Root within 4 days (QR_SPELL)

- offer: "The old wood stirs. Two mandrakes in four days will settle it, and I'll teach you the north wind's name."
- done: "It sleeps. Here: the north wind's name. Say it gently, and only when you mean it."

**8. Patterns in the Dark**: bring 3 x Skull within 4 days (QR_KEEP)

- offer: "Hoo. Bring me three skulls within four days. The raids keep a pattern, and the dead remember it."
- done: "Hoo! As I thought: they come on the portal's tide. Take these plans. Your walls are too thin."

**9. The Lantern Keeper**: bring 0 x anything within 0 days (QR_GOLD)

- offer: "Eighty gold and I'll hang lamps round your keep. Night things walk slower in good light."
- done: "There. Keep the wicks trimmed."

**10. Seraphine's Test**: bring 1 x Jovial Elixir within 3 days (QR_SPELL)

- offer: "A jovial elixir, within three days. Brew it well and I'll show you Jupiter's own weapon."
- done: "Not bad at all. Hold out your hand. Feel that? That's lightning, learning your name."

**11. Behind the Door**: bring 1 x Aurum Potabile within 6 days (QR_GOLD)

- offer: "Bring me drinkable gold within six days. Then I'll tell you what you keep the door against."
- done: "You guard the last door between this wood and what's outside it. Keep it shut, keeper. Keep it well."

**12. The Wolf at Harrow Farm**: bring 2 x Wolfsbane Draught within 5 days (QR_GOLD)

- offer: "Something takes a ewe every full moon, and my son comes home muddy to the knees. Two wolfsbane draughts within five days. Please."
- done: "He slept, and nothing was taken. I don't want to know more than that. Take this, with my thanks."

**13. The Mad Abbot**: bring 1 x Hellebore Purge within 4 days (QR_RECIPE)

- offer: "He climbed the bell tower and has been preaching to the crows for three days. One hellebore purge, within four days."
- done: "He's down, and ashamed. He'd been copying a witches' book. Take it away from the abbey. Burn it or use it."

**14. The Barrow Toll**: bring 5 x Elf-Shot within 6 days (QR_RECIPE)

- offer: "The hill remembers what was taken from it. Bring back five elf-shot arrows within six days, and it will owe you."
- done: "The toll is paid. The hill gives you this in return: the way of looking it once taught Dr Dee."

**15. The Great Work**: bring 1 x The Red Stone within 10 days (QR_GOLD)

- offer: "You've done the black, the white and the yellow without noticing. Bring me the Red Stone within ten days."
- done: "There it is. Every alchemist who ever lived would weep. Keep the shop open, keeper. The Work is never finished."

