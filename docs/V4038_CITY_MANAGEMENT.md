# Classic Empire v4.0.38 — City improvements and defeated rivals

## City improvement controls
In the city management screen, select a completed improvement in the CITY IMPROVEMENTS panel (use the previous/next arrows). Press **L** to sell the selected ordinary improvement for 25% of its shield cost in gold. Press **J** to demolish it using a friendly military unit stationed on the city tile. Troop demolition causes **five turns of unrest**. Wonders and continuous production modes cannot be sold or demolished.

A temple can be sold/demolished as well, but removing a temple also causes at least two turns of religious unrest. A city with multiple temples uses **H** to cycle which faith's completed temple is selected before selling/demolishing it.

## Multiple religious buildings
Press **T** in the city screen to cycle through eligible religions present in the city that do not yet have a sanctuary. This selects the corresponding religious building for production. Each religion has an independent sanctuary bit, so one city may host multiple temples. A temple can be rebuilt after removal. Temple production still follows the existing one-completion-per-turn limit.

## Defeated civilizations
When a rival has no surviving cities or units, it is no longer treated as an active war opponent. At the start of the next turn its war flag, war start, and audience cooldown are cleared. Military and diplomatic advisors now count only wars with living rivals. Dead rivals cannot be selected for new diplomacy.

## Persistence
Save format v18 adds per-city demolition unrest duration and selected temple production faith. Prior save versions remain accepted.

## Verification limits
ZIP archive integrity verified. SDL3 headers are not installed in this build environment; no compile or gameplay test was performed. In particular, verify building-selection controls, temple cycling, save/load, and advisor behavior in-game.
