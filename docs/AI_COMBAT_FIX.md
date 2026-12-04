# v2.5.3 AI combat and collision fix

- AI treats player units as attack targets, not permanent walls.
- An AI unit adjacent to a player unit attacks it using the existing battle window.
- Each AI unit can make one combat exchange per AI turn.
- Units may not walk through other living units.
- AI pathfinding avoids other AI units and routes toward the nearest player unit or city.
- Existing player-versus-enemy combat remains unchanged.

**Note:** AI is still basic; this does not implement full Civilization-style
unit tactics or city capture. SDL3 was not available for compile/play testing.
