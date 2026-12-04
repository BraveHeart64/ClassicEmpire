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
