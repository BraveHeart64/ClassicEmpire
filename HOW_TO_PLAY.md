# Classic Empire — How to Play

**Player manual | Version 4.0.68**

Classic Empire is a free, turn-based strategy game inspired by Civilization II, III and IV, built with C++ and SDL3. It is an experimental AI-assisted project, not an exact recreation of any Civilization game. This guide describes the supplied v4.0.68 source release. For compilation, see [BUILD.md](BUILD.md).

## 1. Starting a game

Choose New Game from the main menu, select a civilization and configure the number of opponents using the menu controls. There are 13 civilization choices: Japan, America, Russia, China, Korea, India, Aztec, England, France, Germany, Spain, Brazil and El Salvador. Select your starting Settler, move to suitable land and press **B** while it still has movement remaining. Name your new capital. New cities begin at population 1. The starting Settler does not require an existing population-5 city.

Your early priorities are food, population growth, research and defense. Do not expect to immediately produce another Settler or an army. Grow your capital first.

## 2. Controls and turns

| Control | Action |
|---|---|
| Left mouse button | Select map objects and interface options |
| Arrow keys / numeric keypad directions | Move selected unit on the isometric map |
| Tab | Cycle units |
| Enter | Select next unfinished unit, or advance turn when all are done |
| B | Found city with selected Settler |
| R | Build road with eligible unit |
| I | Irrigate with eligible unit |
| F | Fortify |
| S | Sleep unit |
| W | Wake sleeping unit or finish its orders |
| Delete | Disband selected unit |
| X | Pillage (or dismiss conquest victory display) |
| C | City management |
| V | Advisors |
| K | Research / technology tree |
| T | Tax and science screen |
| G | Government screen |
| D | Diplomacy |
| F8 | Religion screen |
| P | Found religion with Prophet; otherwise diplomatic war/peace action |
| M | Missionary action near a city |
| F5 / F9 | Save / load |
| F10 | File menu |
| Escape | Close screen or return to main menu |

Controls depend on the active screen. Some older shortcuts overlap with global handlers in this release (notably M, T, G and V); use visible interface buttons when a shortcut does not perform the intended local action. Right-click a fortified friendly unit to access its context menu. Roads and rivers reduce movement cost; forests, hills and mountains slow travel. Naval and land units have separate terrain restrictions.

## 3. City management and population

Select a friendly city and open its management screen. Review population, food, shields, commerce, happiness, production and stationed units. Assign citizens to food, shield or other jobs using the city interface. Food supports growth, shields complete production and commerce supports the economy and research. Avoid excessive recruitment: a city needs population 2 or more to produce any unit, including religious units and Caravans. Buildings and continuous production focuses remain available at population 1.

Choose an available production card; locked cards indicate unmet requirements. Completed buildings are filtered from available production. Gold can rush-buy eligible production using B in the city screen, but population and other requirements still apply. Only one project may complete per city per turn. Military recruitment normally consumes one citizen; Caravans do not consume a citizen. Units require gold upkeep and excessive military size can cause unhappiness. Maintain a reserve of gold and citizens.

City controls: N renames the city; B rush-buys; F/S/X assign citizen jobs; number keys select eligible production entries. Select completed improvements and use L to sell ordinary improvements (25% of shield cost) or J to demolish with a friendly military unit present. Demolition causes five turns of unrest; removing religious buildings also causes religious unrest. Wonders cannot be sold or demolished this way. H cycles existing religious sanctuaries. R twice consecutively razes an owned city permanently; do not use this unless you intend to lose its population and buildings. Use the city-view and production interface buttons for additional options.

## 4. Expansion: the population-five rule

Unlike conventional Civ-style rapid Settler expansion, every city has a separate permanent expansion counter.

**Required population = 5 + colonies ever founded by that city + living Settlers produced by that city.**

| Colonies founded | Active Settlers | Minimum population |
|---:|---:|---:|
| 0 | 0 | 5 |
| 0 | 1 | 6 |
| 1 | 0 | 6 |
| 2 | 0 | 7 |
| 2 | 1 | 8 |

Population equal to the threshold is sufficient, provided at least one citizen remains after training. Losing, razing or having a colony captured does not reset the permanent count. A living Settler reserves a slot until it founds a city or dies. Each new colony starts its own independent counter. AI cities follow the same threshold.

| Government | Population consumed per Settler |
|---|---:|
| Despotism | 3 |
| Communism / Fundamentalism | 1 |
| Other governments | 2 |

For example, a population-5 Despotism city can produce its first Settler and falls to population 2. After that Settler founds a colony, the parent must grow to at least 6 before producing another. Settlers with a home city consume food from it while active. Escort Settlers with military units. Move to an unoccupied land tile without a city and press B while movement remains. The Settler is consumed when founding succeeds.

## 5. Research, government and economy

Open K and choose an available technology whose prerequisites are satisfied. Scroll the tree with arrow keys. Open T to adjust tax and science allocations (left/right for tax, up/down for science); government limits apply. The first civilization to research Philosophy receives a free eligible technology. Choose from the reward screen using 1–9 and page arrows.

Open G to view governments and start a revolution into an unlocked system. Governments include Despotism, Monarchy, Republic, Democracy, Communism, Fundamentalism and Divine Right; Anarchy is a transitional state. Fundamentalism gives military units +1 attack and defense, halves science and grants additional gold from built sanctuaries. Banks require Banking and a Marketplace, cost 120 shields and 3 gold upkeep, and provide twice the Marketplace bonus.

Trade unlocks Caravans (50 shields). Establish routes to another friendly city or a foreign city at peace using the Caravan trade action in the interface. Older documentation specifies T, but the global tax-screen shortcut intercepts that key in this build. Routes are limited to three per originating city, with no duplicate destination. Destination population 1–4 yields 1 gold, 5–9 yields 2, and 10+ yields 4 per turn. Foreign routes pay only during peace.

## 6. Religion: founding and spreading faiths

Religion is a major independent system, not just a city happiness bonus. Cities track percentages of followers of eight religions and unaffiliated citizens.

| Technology | Religions unlocked for founding |
|---|---|
| Mysticism | Hinduism |
| Code of Laws | Buddhism |
| Polytheism | Greek Mythology, Aztec Mythology, Shinto |
| Monotheism | Judaism, Christianity, Islam |

Research the appropriate technology and choose an unclaimed faith from the religion screen (F8). A civilization may found only one faith per technology group. Choosing a faith immediately grants a Prophet in your first friendly city; you do **not** need to train that initial Prophet. Select him, move onto or beside a friendly city and press P. The Prophet is consumed, the city becomes the holy city and the faith becomes your state religion. The original founder is recorded permanently. F8 can reopen missed founding opportunities where eligible. R in the religion screen cycles adoption among faiths present in your cities.

### Holy cities and sanctuaries

The current holy-city controller receives 2 gold per turn for each city worldwide containing followers of that religion. Capturing the holy city transfers the income, but not the original founder's identity. Razing it removes that income and can cause diplomatic penalties and unrest. Cities can build separate sanctuaries for multiple religions present locally; choose the relevant religious building in production. A sanctuary protects at least 2% of its faith from missionary removal, and a holy city protects at least 1%.

### Missionaries

Research Mysticism, adopt a state faith and construct its sanctuary in the training city. Train a Missionary in an eligible city; its faith is assigned when trained. Move it onto or orthogonally adjacent to a friendly or foreign city with movement remaining. Press M, then select unaffiliated citizens or a rival faith in the target window. Successful missions transfer up to 10 percentage points and consume remaining movement, not the missionary. Three net successes can transfer the remaining unprotected followers of the selected rival faith. Rival conversion progress is reduced by successful missions.

**Known limitation:** the keyboard target handler accepts only keys 1–7 even though eight religions exist. The last two religion targets are not supported by that keyboard handler. Do not assume later missionary debate features exist in this version.

### Religious pressure

A faith must exceed 50% of followers in strictly more than half of a civilization's cities to qualify as its majority faith. If a different majority persists for 20 consecutive turns, a demand to adopt that faith occurs. Press A or Enter to accept, or R/Escape to refuse and incur five turns of unrest in owned cities. The demand can recur after another 20 turns. Restore your preferred faith in enough cities to break the majority. AI civilizations also respond to religious pressure, and government and founding-faith preferences affect their responses.

## 7. Diplomacy, military and conquest

Meet rival civilizations and open D to select a contacted rival. Use the diplomatic interface to negotiate, exchange technology where available, and declare war or sign peace. P toggles war/peace with the selected rival. Religious actions and conquest can affect trust and access to audiences. Dead civilizations are removed from active diplomacy.

Train military units through city production as technologies unlock them. Move against hostile units while at war. Military-versus-military combat uses attack and defense values and a battle display. Civilian units (Settlers, Missionaries, Prophets and Caravans) cannot fight; unescorted civilians die immediately if attacked. A friendly military unit sharing their tile acts as an escort and is attacked first. Fortify defenders and use terrain to your advantage.

A military defender killed inside its friendly city costs that city one population (minimum 1) unless it has City Walls. Walls unlock with Masonry and cost 80 shields. Military deaths elsewhere do not reduce city population. When you conquer a city, choose Keep or Raze. If the defeated civilization knows a technology you lack, you may choose one captured technology, even after razing. The reward does not remove the enemy's knowledge or directly found a religion.

### Naval units

Map Making and Navigation unlock naval development. Triremes have movement allowance 3 and Caravels 4. Only cities orthogonally adjacent to ocean can build ships. Ships launch into a free adjacent ocean tile; if none is available, production waits. Ships move on ocean, land units cannot enter ocean. Boarding, disembarking, transport and AI naval routing are unfinished. Do not plan an overseas land invasion around these ships.

## 8. Victory, saving and practical strategy

Conquest victory occurs when every participating rival has lost all cities and all living units, including Settlers. A solo game does not automatically award conquest victory. Press X to dismiss the victory display. Use F5 to save and F9 to load; the main menu provides save-slot selection and save/load options. Back up saves before experimenting with older versions.

Suggested opening: found the capital, prioritize food, grow to population 2, establish a defensive force when affordable, then grow to population 5 for expansion. Research according to your goals. Found a religion if an opportunity arises, protect its holy city and use missionaries and sanctuaries to maintain your preferred faith. Balance military recruitment against population growth and upkeep. Develop several cities rather than exhausting one capital with repeated Settlers.

## 9. Release status and community use

The author intends this to be a free community project, with no further official gameplay modifications planned. Players are welcome to experiment with the game and its AI-generated source. This manual does not itself establish a software license or grant rights to third-party assets or dependencies; consult any license supplied with the repository.

This manual is based on the v4.0.68 source modules and accompanying release notes, prioritizing current implementation over older descriptions. The game has not been compiled or playtested as part of preparing this guide. Some overlapping keyboard shortcuts, incomplete naval systems, AI behavior and visual issues may remain. The approved archer and missionary art in v4.0.68 uses static combat frames rather than fully animated action frames.
