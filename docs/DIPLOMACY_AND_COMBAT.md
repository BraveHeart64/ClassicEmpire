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
