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
