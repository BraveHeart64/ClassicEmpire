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
