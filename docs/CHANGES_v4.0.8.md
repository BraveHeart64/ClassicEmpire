# Classic Empire v4.0.8

- All civilizations start with exactly one Settler; AI founds its capital on its first turn, with no free city, garrison or scout.
- A civilization cannot train another Settler while it already has one active. Player Settler option remains unavailable until all existing settlers have been consumed/lost and population threshold is met.
- First contact is triggered by approaching an AI city or unit (within two tiles).
- Diplomacy screen: A requests an audience; a civilization at war will not accept until at least 25 turns have elapsed. Hostile actions reduce trust; severely negative trust delays acceptance to 35 turns. Accepted wartime audience negotiates peace. Five-turn cooldown.
- Council advice changes with turn, war, military strength, finances and research.
- Save version 12 records audience trust and war duration; old saves remain loadable. New-game starting rules apply only to new games.

Note: The 25-turn diplomacy threshold is a deterministic initial design, not a sophisticated negotiation AI.
