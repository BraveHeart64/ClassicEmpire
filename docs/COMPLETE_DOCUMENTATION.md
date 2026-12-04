# Classic Empire — Complete Documentation

## v4.0.16 features

### Production completion window
When a city finishes a building or military unit, a notification shows the completed item. **Go to City** opens that city for a new production choice; **Continue** dismisses the notification. If several projects finish together, notifications are queued. Keyboard: G = Go to City, Enter or Escape = Continue.

### Building maintenance
Per turn: Granary 1, Barracks 1, religious sanctuary 1, Marketplace 2, Library 2, Aqueduct 2, Colosseum 3 gold. Player and AI cities both pay. Cities continue receiving the existing five-gold baseline before other effects.

### Religion
Click **Religion** next to **File** or press F8. The panel shows your state religion and approximate shares for each religion in the world and in your civilization. Since the game does not track religion for individual citizens, population in multi-faith cities is divided evenly among religions present. Click a religion to adopt it as state religion if it is present in one of your cities. The original founding mechanics and F8 / numeric founding keys remain intact.

### Source layout
The entry point and shared data types live in `src/main.cpp`. The `Game` class keeps its state there and includes feature modules from `src/modules/*.inc` **inside the class body**. These are C++ member-function definitions, not separate translation units; do not add `.inc` files to CMake. This arrangement keeps existing in-class access and avoids an invasive public/private rewrite. Each module can be edited independently; `main.cpp` includes all modules. A later refactor could move to separate `.cpp` and `.hpp` translation units.

### Testing status
This source was edited and packaged, but was not compiled or run against SDL3 in this environment. Test with a Debug build on Ubuntu. Save before testing changes to production or religion.

---

# Archived project documentation

## Source: AI_COMBAT_FIX.md

# v2.5.3 AI combat and collision fix

- AI treats player units as attack targets, not permanent walls.
- An AI unit adjacent to a player unit attacks it using the existing battle window.
- Each AI unit can make one combat exchange per AI turn.
- Units may not walk through other living units.
- AI pathfinding avoids other AI units and routes toward the nearest player unit or city.
- Existing player-versus-enemy combat remains unchanged.

**Note:** AI is still basic; this does not implement full Civilization-style
unit tactics or city capture. SDL3 was not available for compile/play testing.


---

## Source: AI_PATHFINDING_FIX.md

# v2.5.1 — AI civilization selector and pathfinding

## Main menu
- Click the distinct `-` and `+` buttons next to AI CIVILIZATIONS.
- Alternatively, press Left/Right, numpad -/+, or regular -/+.
- The count is clamped to 0–4. Select **NEW GAME** to apply the setting.
- Loading a saved game restores the AI civilizations from that save; it does not use the new-game selector.

## AI navigation
- Replaced single-step greedy movement with breadth-first search (BFS) across land tiles.
- The algorithm considers eight neighboring tiles, avoids ocean, and blocks diagonal corner-cutting between two ocean tiles.
- Each unit takes the first step along a shortest traversable route toward its target.
- If the destination cannot be reached over land, it moves toward the closest reachable tile instead of attempting an ocean step.

## Current limitations
- AI still does not have naval transport or sophisticated combat/city capture logic.
- Units can share tiles. AI targets the nearest player city by distance, rather than evaluating multiple cities for land connectivity.
- This source has not been compiled or play-tested here because SDL3 development files are not installed.


---

## Source: CARAVANS_V3_6.md

# Classic Empire v3.6 — Caravans and Trade Routes

Research Trade to unlock the Caravan (50 shields). In a city, scroll the top unit production row to the Caravan and select it. Move the Caravan to another friendly city, or to a foreign city while at peace, then press T to establish a trade route. The Caravan is consumed.

A route pays the originating city’s treasury +1 gold/turn for a destination with population 1–4, +2 for 5–9, and +4 for 10+. A city can establish up to three routes, and duplicates to the same destination are prohibited. Routes to foreign cities pay only during peace. If a destination is conquered or removed, it stops paying unless it is still an eligible city.

Save files are version 8 and version 1–7 files remain readable. This initial build uses a placeholder Settler sprite for Caravans; distinct art and AI Caravan planning are future work.

Note: SDL3 compilation and gameplay have not been verified in this environment.


---

## Source: CHANGES_v4.0.10.md

# Classic Empire v4.0.10 — Unit Rejoins Home City

Disbanding a player-owned unit while it stands on its original producing city returns one citizen to that city. The citizen is added as a farmer. The original city must still be owned by the player; otherwise the unit disbands without returning population. Units disbanded elsewhere do not return population. The starting Settler has no producing city, so cannot rejoin. The existing Delete key and disband button use this rule. Unit records are marked inactive, not erased, to preserve UI indices. No save-format changes.

Build/runtime verification not performed (SDL3 development package unavailable in this environment).


---

## Source: CHANGES_v4.0.11.md

# Classic Empire v4.0.11 — Units Rejoin Any Friendly City

- Disband a player-owned unit on **any player-owned city tile** to add one farmer/citizen to that city, even if it is not the unit’s original home city.
- Disband outside a friendly city: no citizen is added.
- Disbanding retires the unit, reducing upkeep and the empire-wide military population excess immediately. Unrest is calculated dynamically, so the original home city and all other cities benefit automatically when the excess is reduced; no persistent unrest counter exists to reset.
- Does not permit population to be added to enemy cities.
- No save-format changes.

Note: This is a source patch. Build and gameplay validation must be performed on a system with SDL3 installed.


---

## Source: CHANGES_v4.0.12.md

# Classic Empire v4.0.12 — City Naming

- Each civilization receives real-world default city names.
- When the player founds a city, a text-entry prompt opens. Enter confirms, Escape accepts the default (cancel editing).
- Press N in a city screen to rename it at any time. Backspace deletes text; names up to 40 bytes.
- AI cities are named from civilization-specific lists. Names repeat with numbered suffixes after eight cities.
- City ownership is stored separately from names, preventing renaming from breaking AI ownership and conquest.
- Save version 13; older saves can be loaded.

Build: cmake -S . -B build && cmake --build build -j4


---

## Source: CHANGES_v4.0.8.md

# Classic Empire v4.0.8

- All civilizations start with exactly one Settler; AI founds its capital on its first turn, with no free city, garrison or scout.
- A civilization cannot train another Settler while it already has one active. Player Settler option remains unavailable until all existing settlers have been consumed/lost and population threshold is met.
- First contact is triggered by approaching an AI city or unit (within two tiles).
- Diplomacy screen: A requests an audience; a civilization at war will not accept until at least 25 turns have elapsed. Hostile actions reduce trust; severely negative trust delays acceptance to 35 turns. Accepted wartime audience negotiates peace. Five-turn cooldown.
- Council advice changes with turn, war, military strength, finances and research.
- Save version 12 records audience trust and war duration; old saves remain loadable. New-game starting rules apply only to new games.

Note: The 25-turn diplomacy threshold is a deterministic initial design, not a sophisticated negotiation AI.


---

## Source: CHANGES_v4.0.9.md

# Classic Empire v4.0.9 — Continuous city focuses

Choose **Wealth**, **Luxury**, or **Science** in the city production panel (scroll the lower production row to the right). These never complete and never train units.

- Wealth: converts 50% of the city's **net shields produced this turn** into gold (integer rounded down).
- Luxury: makes up to one citizen per population point content, suppressing local disorder while selected.
- Science: produces **one extra beaker per citizen per turn**.
- Focus projects cannot be rush-bought; existing stored shields remain for when conventional production resumes.
- AI cities with a low treasury switch to Wealth, and those with armies at or above total population switch to Science instead of endlessly training units. This is a preliminary AI focus policy; full AI economy parity is still future work.
- Older saves remain readable; the production ID range is extended from 0..12 to 0..16.

Build: `cmake -S . -B build && cmake --build build -j4` (requires SDL3).


---

## Source: CITY_CONQUEST_GUIDE.md

# Classic Empire v2.8: City Conquest

- During war, move a military unit (not a Settler) onto an opposing city tile to capture it.
- All defending enemy units must be defeated before capture. Existing combat exchanges still apply.
- The AI prioritizes player cities as strategic destinations and captures undefended cities by entering them.
- During peace, conquest is disabled.
- Captured cities retain population, buildings, food, shields, and production.
- Captured cities move between the player and AI city collections and therefore persist in the existing save format.
- City ownership is still simplified to player vs. combined AI; individual AI civilization ownership remains future work.

Build with `cmake -S . -B build && cmake --build build -j$(nproc)`.


---

## Source: CIVILIZATIONS_V3_4.md

# Classic Empire v3.4 — Civilization selection and culturally styled units

Click NEW GAME or press N in the main menu. Choose from Japan, America, Russia, China, Korea, India, Aztec, England, France, Germany, Spain, Brazil, and El Salvador. Click a nation and START GAME, or use arrow keys and Enter. Escape goes back.

Each culture has 16-frame variants for the five current unit types (Settlers, Warriors, Phalanx, Archers, Swordsmen), with distinct palette colors and culturally inspired helmets, crests and headwear. Warriors carry short spears, while Swordsmen carry long bright blades. The source art is intentionally simple placeholder pixel art, not historical reconstruction.

Enemy civilizations use different cultural sprites in new games, based on assigned starting faction. The underlying AI still shares one diplomatic side; separate independent faction gameplay is not implemented here.

Save format 6 stores selected civilization and per-unit visual culture. Versions 1–5 can still load, defaulting to Japan when no player culture was saved. This release retains all gameplay systems from v3.3.

Requires SDL3 development files. Build: cmake -S . -B build && cmake --build build -j$(nproc).


---

## Source: CODE_GUIDE.md

# Classic Empire — C++ Code Guide

## Start here
- `src/main.cpp`: the game code. The existing game is currently a single-file
  prototype, so this edition focuses on making it easier to navigate without
  changing its logic.
- `CMakeLists.txt`: builds the executable with SDL3 via pkg-config.
- `assets/terrain/`: terrain BMPs; `assets/cities/`: settlement art;
  `assets/units/`: unit sprites; `assets/advisors/`: advisor animations.

## Key data structures
- `Tile`: terrain type, exploration and improvements such as irrigation.
- `Unit`: position, movement, health, fortification, sleep and animation state.
- `City`: population, stored food, production, specialists and worked tiles.
- `Item`: unit or building that a city can produce.
- `Game`: owns the SDL window, renderer, textures, world state, event handling,
  gameplay rules and drawing routines.

## Game flow
1. `main()` constructs and runs the `Game`.
2. SDL events dispatch mouse and keyboard actions to game methods.
3. Unit actions update movement and unit state.
4. Turn processing applies city yields, growth, healing and production.
5. Drawing methods render the map, units, city interface and other overlays.

## C++ best-practice roadmap
The code has been whitespace-formatted without altering its program tokens.
A future *behavior-changing* refactor should be done in tested increments:
1. Extract `Tile`, `Unit`, `City` and rules into their own headers/sources.
2. Separate gameplay model from SDL rendering and input.
3. Replace magic numbers with named constants and scoped enums.
4. Use RAII wrappers for SDL resource lifetime.
5. Add unit tests for food yields, city growth, movement and healing.
6. Run `clang-format -i src/main.cpp` when clang-format is installed.

No new game mechanics were introduced in this readability edition.


---

## Source: CONSTRUCTION_V3_3.md

# Classic Empire v3.3 — Construction and Games

- Construction (tech ID 17) unlocks Aqueduct (100 shields) and Colosseum (100 shields).
- Population cap: 8 without Aqueduct, 15 with Aqueduct. Aqueduct grants +2 food each turn; growth still needs food surplus.
- Colosseum makes up to 3 unhappy citizens content, stacking with Temple.
- Open city screen and click HOST GAMES or press G when Colosseum is complete. Earn 5 + 2 × city population gold per turn for 15 turns. 30-turn cooldown starts when games begin (15 turns after games end before next event).
- Save format v5 persists game duration and cooldown. Old v1-v4 saves remain readable.
- Buildings are available via the scrollable BUILD IMPROVEMENTS row.
- This version has not been compiled or play-tested in SDL3 in this environment.


---

## Source: CONST_CORRECTNESS_FIX.md

# Classic Empire v2.5.2 — const-correctness fix

Fixed three C++ compilation errors in `Game::nextAiStep(...) const`.

`Game::at(int,int)` previously returned only a mutable `Tile&` and was
not marked `const`. The const AI pathfinding method could not call it.

Added a `const Tile& at(int,int) const` overload, preserving the existing
mutable overload for tile modifications. No gameplay logic was changed.

This package has not been compiled or run-tested in an SDL3 environment.


---

## Source: DIPLOMACY_AND_COMBAT.md

# v2.7 — Combat and peace treaties

## Rules
- Moving a player unit onto an enemy unit while **at war** triggers the existing combat animation and combat exchange. The attacker stays on its starting tile; no opposing units overlap.
- Moving onto an enemy-occupied tile during **peace** is blocked, without attacking.
- AI units already attack adjacent player units while at war, before attempting to enter their tiles. They cannot move into occupied player tiles.
- Press **P** on the world map to toggle a simple global **War / Peace** treaty with all AI civilizations. Peace stops AI attacks and AI offensive movement; war resumes them.
- New games begin at war, preserving the earlier game's default behavior.
- Save format version 3 stores the treaty; older version 1 and 2 saves load as at war.

## Scope and limitations
This is an initial **global** diplomatic state, not separate relationships with each AI civilization. There is no negotiation, trade, or AI acceptance logic yet. Friendly same-civilization garrison stacking is preserved, but opposing civilizations cannot stack.

The package was not compiled or runtime-tested because SDL3 development headers are unavailable in this environment.


---

## Source: FILE_MENU_AND_PILLAGE.md

# Classic Empire v3.1: File Menu and Pillage

- During gameplay, click **File** at the top left, select Slot 1/2/3, then Save or Load.
- F10 toggles the File menu; F5 saves to the current slot; F9 loads from it.
- The existing save format and three slot paths remain unchanged. Saves are in `saves/` relative to the working directory.
- **X** orders the selected military unit to pillage a road or irrigation on its current tile. Requires an active war and proximity within 2 tiles of an AI city. Pillage costs the rest of the unit's turn. Roads are destroyed before irrigation.
- This is a provisional enemy territory check because individual civilization borders are not yet modeled. It does not yet implement gold from pillaging or automatic tile denial by stationed enemies.
- This build has not been compiled or play-tested with SDL3 here. Please test saving/loading and pillaging on Ubuntu.


---

## Source: GOLD_RUSH_BUY.md

# Classic Empire v3.2: Gold rush-buying

In the city screen, select a unit or improvement to produce, then press **B** or click the **BUY** button beside Current Production. The city purchases the remaining shields immediately using treasury gold.

- Standard cost: 2 gold per missing shield.
- New units with zero invested shields: 4 gold per missing shield (an extra premium).
- Existing shield progress reduces the purchase price.
- A city must afford the entire price; no partial purchase.
- A completed improvement cannot be purchased twice.
- Settlers require at least population 2 and consume one population when bought.
- Barracks make purchased units veterans, just like trained units.
- Newly purchased units have zero movement until next turn.
- Purchasing a building returns production selection to Warriors.
- Treasury, city improvements, and new units are saved through the existing save system.

These are simple Civ-inspired costs, not the exact Civilization II rush-buy formula.


---

## Source: RELIGION_AND_TECH_UPDATE.md

# Classic Empire: religion update and technology roadmap

## Implemented in this source snapshot
- Hinduism is now a sixth independently founded religion, unlocked by Polytheism.
- Existing Greek Mythology and Aztec Mythology founding choices are preserved.
- Judaism, Christianity, and Islam remain available from Monotheism.
- One religion may be founded per technology group per civilization; religions cannot be founded twice.
- The Hindu religious building is a Mandir, alongside the Parthenon, Aztec Pyramid, Synagogue, Church, and Mosque.
- When a city completes a sanctuary, its religious identity is recorded instead of renaming the completed building whenever the state religion changes.
- Save format 14 records the new religion and building identity; older saves remain readable.

## Not yet implemented
The reference technology chart is a large expansion, and its units, artwork, upgrades, prerequisites, and AI choices are NOT implemented in this snapshot. The current tech tree and existing unit roster remain in use. Likewise, each sanctuary currently uses the shared Temple improvement slot, with a faith-specific name, not independent buildings with separate artwork.

## Original unit progression proposal (not copied from the reference game)
- Ancient: Village Guard, Spear Wardens, Sling Skirmishers, Bronze Axemen
- Classical: Shield Cohort, Iron Blades, Mounted Scouts, Siege Ram
- Medieval: Armored Lancers, Longbow Company, Heavy Pikemen, Stone Bombard
- Early gunpowder: Matchlock Guard, Field Cannon, Dragoon Riders
- Industrial: Rifle Company, Steel Artillery, Ironclad, Steam Frigate
- Modern: Mechanized Infantry, Armored Brigade, Jet Interceptor, Guided Missile Corvette
- Advanced: Autonomous Recon, Drone Wing, Orbital Defense

Proposed tech lines:
- Bronze Working -> Iron Working -> Steelmaking -> Industrial Metallurgy
- Warrior Code -> Military Organization -> Feudal Warfare -> Combined Arms
- Horseback Riding -> Mounted Tactics -> Chivalric Armor -> Mechanization
- Mathematics -> Siege Engineering -> Gunpowder -> Rifling -> Ballistics
- Navigation -> Oceanic Survey -> Steam Power -> Combustion -> Flight -> Aerospace
- Electricity -> Radio -> Computing -> Robotics

All unit names, statistics, visuals and prerequisite layout should be original to Classic Empire, with inspiration limited to broad historical progression.


---

## Source: RELIGION_CITY_SYMBOLS_V3_7.md

# Classic Empire v3.7 — Religion symbols on the map

City religion icons are drawn above each player city on the main map. They reflect the existing per-city religion bitmask, including multiple religions, and automatically update as faith spreads. A golden underline denotes the Holy City of that religion.

- Greek Mythology: gold lightning bolt
- Aztec Mythology: jade snake
- Judaism: gold seven-branched menorah
- Christianity: ivory cross
- Islam: green crescent and star

No external sprite files or Unicode font support required. This does not add AI religion founding or AI-city religious tracking, which are still pending features.

Build: cmake -S . -B build && cmake --build build -j$(nproc)


---

## Source: RELIGION_FOUNDING_AND_CODE_GUIDE.md

# Classic Empire v4.0.13 — Religion founding and readable source

## Religion rules

- Polytheism (technology 5) permits the discovering civilization to found **one** of the unclaimed polytheistic religions: Greek Mythology or Aztec Mythology.
- Monotheism (technology 34) permits the discovering civilization to found **one** of the unclaimed monotheistic religions: Judaism, Christianity or Islam.
- Religions are globally unique: once founded, another civilization cannot found that religion.
- Multiple civilizations can each found a different religion unlocked by the same technology. AI civilizations follow the same one-per-technology rule.
- The human player selects a religion using the religion overlay. Press F8 to reopen the screen if the opportunity was dismissed.
- AI civilizations automatically choose the first available religion in the relevant group once they have the technology and a city.
- Older version 13 saves remain readable; no save-file fields were added.

## Editing the source yourself

- Main C++ source: `src/main.cpp`.
- Search for `RELIGION FOUNDING` to find the commented founding implementation.
- `RELIGION_NAMES`: labels displayed to the player.
- `religionTechnology`: maps religion IDs to their unlocking technology.
- `canChooseReligion` and `foundReligion`: player founding rules.
- `aiFoundReligion` and `aiReligionTurn`: independent AI founding rules.
- `religionFounders`: global ownership (-1 unclaimed, 0 player, AI civ index + 1).
- `holyX` and `holyY`: location of the founding city.
- `aiEconomyTurn`: invokes AI founding each turn.
- The game is still predominantly a large single-file C++ project. This release adds spacing and explanatory comments around the new religion logic, but does not claim to refactor every preexisting system into separate classes/files.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j4
```

SDL3 development libraries are required (`pkg-config sdl3`).


---

## Source: RELIGION_V3_0_README.md

# Classic Empire v3.0 — Religion Foundation (incremental development build)

Implemented in source:
- Added Monotheism to the research tree (requires Polytheism).
- Researching Polytheism prompts a choice between Greek Mythology and Aztec Mythology.
- Researching Monotheism prompts a choice among Judaism, Christianity, and Islam.
- Each religion has one founding slot; the first founder establishes a holy city.
- Player's chosen religion becomes the state religion; F8 opens the religion screen.
- R on the religion screen cycles religions present in the player's cities.
- Religions spread passively among nearby PLAYER cities, using a distance-based chance each turn.
- Fundamentalism now requires a state religion present in one of the player's cities.
- New games begin at peace with the existing shared AI faction.
- Version 4 save format records religion founder, holy city, state religion, and religions in cities; older version 1-3 saves can be read.

Not yet implemented (important):
- Separate civilization ownership and diplomatic negotiations/first contact, AI treaty decisions, and nation selection.
- AI founding or spreading religions, religion spreading across AI/player borders, and full multi-civilization religion competition.
- Preacher and missionary units, unique religious military units and bonuses.
- Catapult bombardment/collateral damage, new siege units, walls, Axemen, and War Elephants.
- Independent diplomacy and AI city-state religion logic.

This is a source-level update. SDL3 is not installed in the build environment, so this release has NOT been compiled or gameplay-tested. Build on Ubuntu using `cmake -S . -B build && cmake --build build -j$(nproc)`.


---

## Source: RELIGIOUS_BUILDINGS.md

# Religious buildings — Classic Empire v4.0.14

All five religious sanctuaries use the existing Temple improvement slot (ID 7).
This preserves the original Temple happiness, upkeep, and Divine Right gold effects,
and avoids changing the save-file building-bit layout.

- Greek Mythology: Parthenon
- Aztec Mythology: Aztec Pyramid
- Judaism: Synagogue
- Christianity: Church
- Islam: Mosque

A sanctuary can only be constructed or rush-bought when the city has at least one
religion. If several religions exist in the city, the state religion takes
precedence if present; otherwise the first city religion is used.

The improvement is one shared building slot per city. Existing Temples retain
that slot and display the faith-specific name when the city has a religion.

**Scope:** This release adds faith-specific building names and production
restrictions. It does NOT yet implement missionaries, Theocracy, or religious
military units. No new building artwork is included.


---

## Source: SPRITE_AND_COMBAT_GUIDE.md

# Unit sprites and combat window — v2.3

The original 200x200 unit PNG sheets contained overlapping frames. Their 50x50 BMP cuts sometimes showed neighboring figures. The game uses the BMP files, so this release cleans those 80 BMPs by isolating the primary figure, centering it, and using magenta transparency. Frames with badly clipped figures reuse nearby intact poses. Original PNGs are kept for reference.

On attacking a hostile unit, a separate 620x320 SDL3 battle window appears, animates both units with health bars for approximately 1.5 seconds, then closes automatically. The existing battle damage is resolved afterward. The battle window creates and destroys its own renderer and textures.

Limitations: Some animations reuse intact poses because the source images are damaged; distinct new animation drawings would require new source artwork. SDL3 headers are unavailable here, so compilation and runtime testing remain to be done on your Linux machine.


---

## Source: TECH_TREE_GUIDE.md

# Classic Empire v2.4 — Temple Happiness and Technology Tree

## City happiness
- A Temple becomes available after Ceremonial Burial and costs 40 shields.
- A completed Temple makes up to **two unhappy citizens content**.
- In this simplified model, the first two citizens are naturally content.
  Unhappy citizens = max(0, population - 2 - temple bonus).
- When more than half of a city's citizens are unhappy, it enters civil
  disorder, reducing shield and trade production by half.
- The city window shows content and unhappy counts and a disorder warning.
- This is an original simplified model inspired by classic Civilization; it
  is **not** a full implementation of Freeciv happiness rules (luxuries,
  military police, wonders, government effects, etc.).

## Technology tree
- Open Science with **K**.
- The technology tree displays all 34 existing technologies as connected nodes.
- Green = discovered; blue = eligible; gold = current research; gray = locked.
- Arrows scroll the tree horizontally and vertically; click a blue node to
  choose it for research. ESC closes the overlay.
- Connecting lines represent the two existing prerequisites per technology.
- Technology identifiers are unchanged so unit, building and government
  unlocks continue using the existing references.
- The tree follows Freeciv's prerequisite-based approach, but the current
  34-tech selection and prerequisite list are a **simplified custom ruleset**,
  not an exact import of any official Freeciv ruleset.

## Build
```
cmake -S . -B build
cmake --build build -j$(nproc)
./build/classic_empire
```

This release was packaged and checked for archive integrity, but was not
compiled or runtime-tested in this environment (SDL3 development headers
are not installed here).


---

## Source: UNIT_SUPPORT_V2_9.md

# v2.9 — Government-based unit support

Each unit requires an initial production-shield investment (the existing unit costs remain unchanged). In addition, government rules determine how many units each city can support without consuming shields each turn:

| Government | Free supported units per city | Shield cost after allowance |
|---|---:|---:|
| Despotism | City population | 1 per additional unit |
| Monarchy | 3 | 1 per additional unit |
| Communism | 3 | 1 per additional unit |
| Fundamentalism | 10 | 1 per additional unit |
| Republic | 0 | 1 per unit |
| Democracy | 0 | 1 per unit |
| Anarchy | 0 | 1 per unit |

A unit is assigned to its nearest surviving player city for upkeep calculations. This is an interim approximation of Civilization II's explicit home-city system; distance does not eliminate upkeep. Units are counted only once, even if multiple cities are nearby. The city screen shows gross shield output, unit upkeep, and net shields. Upkeep cannot drive production shields below zero. Existing production accumulation continues as before.

**Limitations:** This does not yet model Civ II's settler-specific food support, explicit unit home-city reassignment, government-specific martial law, or AI-city shield economies. No save-file schema changes are needed. The project has not been compiled or play-tested in this environment.


---

## Source: V3_5_README.md

# Classic Empire v3.5 - AI Expansion and Diplomatic Intelligence (interim)

Changes:
- AI civilizations gain independent research progress (technology prerequisites and beaker costs) and basic gold accumulation.
- Every 12 turns, each AI nation with sufficient gold may found a nearby colony, subject to terrain, spacing and a six-city limit. This is abstract settlement, **not** settler-unit production/pathfinding.
- Contact occurs when a player unit becomes adjacent to an AI unit. The diplomacy screen opens automatically.
- Press D to reopen diplomacy; TAB cycles contacted nations; E buys an embassy for 50 gold; embassy shows technology count and discovered technologies.
- Original placeholder 2D envoy drawing and military strength estimate appear in the diplomacy screen. Full nation-specific illustrated portraits are not yet included.
- Save version 7 records AI tech, gold, contact, embassy, and settlement counter; previous save versions 1-6 still load.

Known limitations:
- Diplomacy still uses the existing shared peace/war state, not independent per-civilization treaties.
- AI cities do not yet have explicit owner IDs; nation association uses city name or stationed unit.
- AI research does not yet drive a complete unit/building production economy.
- AI settlement is an abstract expansion rule; it does not consume AI city population or move a settler unit.
- Diplomacy portrait is original procedural placeholder art, not the final illustrated portraits.
- No SDL3 build/runtime verification was possible in this environment.


---

## Source: V3_8_README.md

# Classic Empire v3.8 - War Elephants and Technology Unlock Badges

- Polytheism (technology 5) now unlocks War Elephants: 60 shields, attack 4, defense 2.
- War Elephants appear in the city unit-production carousel and use an original pixel-art elephant icon.
- Tech tree cards now show colored U (unit), B (building), R (religion), G (government) badges for unlocks.
- Save validation recognizes unit kind 13. Earlier item indices are preserved for save compatibility.
- The elephant currently uses standard movement and a static icon; animated cultural elephant sprites can follow later.
- Not compiled in this environment because SDL3 development files are unavailable.


---

## Source: V3_9_README.md

# Classic Empire v3.9 — Multiple Religions per City

The engine already stores each city's religions as a five-bit mask and permits multiple faiths to coexist. This release makes that capability clearer in the city interface.

- The city screen now displays an icon for **every** religion present in that city, alongside the existing world-map icons.
- Holy City icons receive a gold underline in both views.
- Passive religion spread treats each religion independently, so a city may gain more than one faith in a turn.
- Founding a new religion adds its bit without removing existing religions.
- The existing save/load format preserves all five religion bits per city.
- State religion remains an empire-level choice; it does not erase other religions.

Note: No SDL3 compiler or runtime test was performed in this environment.


---

## Source: V4_0_1_FREEZE_FIX.md

# v4.0.1 AI Turn Performance Fix

- AI BFS now precomputes occupied tiles once per path request instead of scanning the entire army for each candidate neighbor.
- Adds a hard BFS node budget bounded by map size.
- Validates AI settler civilization IDs before indexing per-nation arrays, preventing an out-of-bounds access.
- AI settlers still move physically and establish cities; no automatic city spawning.

This is a targeted fix for a likely performance bottleneck and memory safety issue, not a confirmed reproduction. Not compiled or runtime-tested here. If the hang persists, obtain a GDB backtrace while the game is frozen (Ctrl+C in GDB, then bt).


---

## Source: V4_0_2_FREEZE_REPAIR.md

# v4.0.2 AI Settler Freeze Repair

GDB showed the main thread in Game::aiSettlerTurn(), inside std::vector<Unit>::size().
The previous AI settler site-selection code repeatedly checked every city and
searched the army to infer city ownership for every candidate tile and every
settler. This revision caches city exclusion zones once per turn and bounds
site searches to a 29x29 neighborhood. It also snapshots the number of units
before movement, so unit iteration has a finite bound.

AI settlers still require population and shields, physically traverse the map
using BFS, and are consumed upon founding a city. No city spawning shortcut.

Not compiled or runtime-tested in this environment. Please verify turn 6 and
play through 30+ turns before relying on the fix.


---

## Source: V4_0_3_SETTLER_FIX.md

# Classic Empire 4.0.3 — Settler occupancy and rerouting

- Settler BFS now treats **all** living units, friendly and foreign, as obstacles, including on the destination tile.
- No city may be founded atop another unit or inside the existing city exclusion zone.
- When a preferred settlement site is blocked or unreachable, the AI tries up to six alternative destinations, then ends that settler’s turn.
- Occupancy counts are cached and updated after movement or founding; repeated full-army collision scans were removed from the movement loop.
- BFS searches at most MW*MH map cells per attempt and returns no move if the goal is unreachable.
- This release focuses on the requested occupancy fix. Starting every civilization with a Settler is **not yet changed**.
- The code was not compiled in this environment because SDL3 development libraries are unavailable here. Please build and test on Ubuntu.


---

## Source: V4_0_4_CONQUEST_FIX.md

# Classic Empire v4.0.4 — Undefended City Conquest

- Move a military unit (not a Settler or Caravan) onto an undefended AI city to conquer it.
- Attacking a city while at peace declares war on that city's civilization automatically.
- Garrisoned cities still require defeating every defending unit before occupation.
- Existing city population, production, improvements, and other city data are retained on capture.
- A city with an unknown AI owner is not attacked, avoiding unintended diplomacy changes.
- Based on the working v4.0.3 Settler occupancy/rerouting version.

## Build

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug -j4
```

## Test

1. Move a Warrior or other military unit next to an undefended foreign city.
2. Move into its tile. The city should transfer to your civilization.
3. Repeat with a defended city: combat should occur first.
4. Check that a Settler cannot conquer a foreign city.

This source patch has not been compiled or run in the authoring environment (SDL3 development headers are unavailable).


---

## Source: V4_0_5_POPULATION_AND_UPKEEP.md

# Classic Empire v4.0.5 - Military Population and Gold Upkeep

- Every trained Settler or military unit costs one citizen from its producing city. Caravans do not draft citizens.
- Cities at population 1 cannot train another military unit or Settler (including rush-buy).
- Each surviving unit costs 1-3 gold per turn; treasury can fall below zero.
- The empire's military headcount is compared to total city population. Excess military units increase city unhappiness; Temples and Colosseums reduce it.
- AI pays gold upkeep, has population and economic recruitment limits, and must spend shields and citizens to train reinforcements.
- The AI starts with one garrison per city rather than multiple free units.
- AI production is intentionally conservative; balance values are provisional.
- Existing save format remains unchanged. Existing games may have oversized AI armies and begin paying their upkeep immediately.

Note: SDL3 compilation and gameplay verification must be performed on the target Linux system.


---

## Source: V4_0_6_TERRAIN_DIVINE_RIGHT.md

# Classic Empire v4.0.6

Terrain improvement orders (player Settlers): R road (3 turns), I irrigation (5 turns), M mine (8 turns). Construction progresses once per turn, blocks movement, and moving manually cancels work. Roads coexist with irrigation or mines; irrigation and mines exclude each other. Mines grant +1 shield or +2 on hills/mountains. Irrigation grants +1 food and requires nearby water.

Government 8: Divine Right (requires Monarchy technology and a state religion present in a city). This religious monarchy gains +3 gold per Temple per turn. Fundamentalism and Divine Right are the only governments requiring religion.

Save format 10 supports mine flags and construction progress; old saves 1-9 remain loadable.

Note: AI automated terrain improvement and economic parity are not included in this patch; those are separate substantial systems.


---

## Source: V4_0_7_MANAGED_EXPANSION.md

Classic Empire v4.0.7 — Managed Expansion

* Every city earns +5 gold per turn for both player and AI, before upkeep.
* A city needs population 5 to train its first Settler, 6 for its second active colony, etc.
* The threshold counts colonies founded by that parent that are still controlled by its civilization; losing one reduces the threshold.
* AI expansion obeys the same per-city threshold, with no extra free shield grant.
* Settlers with a home city consume one food per turn from that city until they found, die, or disband.
* The Settler production card is disabled and grayed until its city reaches the threshold; rush buying and keyboard selection also enforce it.
* Save format updated to v11, with backward reading of v1-v10. Parentage for older saves is unavailable and defaults to no parent.

Note: The starting Settler is exempt from city food upkeep because it has no home city.


---

## Source: V4_0_README.md

# Classic Empire v4.0 — Real AI Settlers and Independent Wars

## Removed
- No AI cities are created by a periodic timer, gold payment, or teleportation.

## AI expansion
- AI cities accumulate production shields for Settlers.
- A city must have at least two citizens; completing a Settler consumes one.
- AI Settlers are real units on the map, can be encountered, and move one tile per AI turn.
- Settlers choose a viable site and navigate toward it with the existing BFS pathfinder.
- The Settler is consumed when the city is founded.
- AI cities grow population over time, permitting later expansion.
- AI research and gold remain separate for each civilization.

## Diplomacy
- Each of the 13 nations now has an independent war/peace flag.
- Diplomacy P toggles only the currently selected nation.
- On the map, P applies to the most recently selected/contacted nation.
- Player attacks, foreign-city access, trade routes, and AI military actions check the relevant nation.
- Save format upgraded to v9 to persist all 13 treaties; older saves migrate the previous shared state.

## Known limitations
- AI production is simplified and does not yet expose a city production menu.
- Settlers choose sites using a basic terrain/distance score; naval travel is unsupported.
- AI-vs-AI war and fully independent AI ownership/conquest are not yet modeled.
- Not compiled or runtime-tested in this environment (SDL3 development package unavailable).


---

## Source: VERSION_2_5_GUIDE.md

# Classic Empire v2.5 — Game Menu, Saves, AI Opponents, City Improvements

## Main menu
The game starts in a menu. Press **1/2/3** to choose a save slot; **- / +**
changes the number of AI civilizations (0–4). Click buttons or use:
- **N** — start a new game (replaces current unsaved state).
- **L** — load selected save slot.
- **S** — save current game to selected slot.
- **Esc** — return to the game.
- **Q** — quit.

During gameplay, **Esc** opens the menu. **F5** saves and **F9** loads
using the selected slot. Save files are written to the `saves/` directory
relative to the working directory; this directory is created automatically.
The file format is versioned plain text (`CLASSIC_EMPIRE_SAVE 1`) and stores
map, tile improvements, units, cities, AI settlements, techs, and economy.

## City improvements
Open a city with **C**. Click an already-built **Granary**, **Barracks**, or
**Temple** icon to inspect its effect. The text appears below the icons.
The Temple makes up to two unhappy citizens content. The Granary gives +2
food and +1 per worked tile. Barracks currently have no implemented veteran
unit effect; their future intent is explicitly labeled.

## Disbanding
- Select a friendly unit on the map and press **Delete** to disband it.
- Or use **DISBAND** on a unit card in the city **IN CITY / AWAY UNITS** tabs.
Disbanding is immediate and irreversible except by loading an earlier save.
Disbanded units do not generate gold or shields in this version.

## AI civilizations — first implementation
A new game can spawn 0–4 opponent settlements. Each starts with two Warriors.
Opponents recruit a Warrior every five turns and move units toward the
nearest player city (or the settler). Opponent cities are drawn in red when
explored. The existing player-initiated combat rules apply when attacking
these units. This is **basic opponent behavior**, not full Freeciv AI:
no opponent research, diplomacy, city founding, or advanced tactical combat.

## Verification limits
SDL3 development files are not installed in this packaging environment;
this version is not compiled or play-tested. Please compile and report any
errors or layout issues, especially at smaller window sizes.


---

## Source: VERSION_2_6_GUIDE.md

# Classic Empire v2.6 — Veterans, buildings, AI defense, and city production UI

## Units and combat
- Phalanx: attack power 1, defense power 2. The requested possible attack power 2 was **not** implemented; it remains 1 pending your decision.
- Warriors/Settlers: attack power 1, defense power 1.
- Archers: attack power 2, defense power 1.
- Swordsmen: attack power 3, defense power 1.
- Veteran: +1 to the appropriate attack or defense power in the exchange's hit probability.
- When a unit kills an opponent, a non-veteran winner has a 25% chance to become veteran.
- Units produced in a city with Barracks start as veterans.
- Combat is still a simplified one-exchange HP system, not full Civilization combat.

## AI city defense
- New AI cities start with two fortified Phalanx defenders and one mobile Warrior.
- Each AI turn, cities with fewer than two surviving fortified guards recruit one replacement guard.
- Fortified guards stay home rather than joining the offensive pathfinding.
- This is an early defensive policy, not an economy-aware production queue.

## City improvements
- Granary: +2 food/turn plus +1 per worked tile (existing custom rule).
- Barracks: new units trained here are veterans.
- Temple: makes up to two unhappy citizens content.
- Marketplace (Trade technology): adds 50% of the gold allocated from this city's trade, rounded down.
- Library (Writing technology): adds 50% of the science allocated from this city's trade, rounded down.
- Both new improvements cost 80 shields. The marketplace and library bonuses do not apply to specialist output.

## City interface
- Completed city improvements are shown one at a time in the right-side panel, with previous/next controls and bonus description.
- Production is split into two horizontally scrolling rows: units above, buildings below.
- Click the left/right chevrons to scroll; click a card to set production.
- Keys 1–5 select units; 6–9 and 0 select buildings (subject to unlock requirements).
- Five unit production types and five building production types are supported.

## Save compatibility
- New save files use version 2 and include the veteran flag for each unit.
- Existing version 1 saves can still be loaded; all loaded units start as non-veterans.
- Existing item IDs 0–7 remain unchanged; Marketplace and Library use IDs 8 and 9.

## Testing
- Source archive verified. SDL3 development headers are not available in the packaging environment, so the code has **not** been compiled or run-tested here.


---
