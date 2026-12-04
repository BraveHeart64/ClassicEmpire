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
