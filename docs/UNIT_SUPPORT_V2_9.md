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
