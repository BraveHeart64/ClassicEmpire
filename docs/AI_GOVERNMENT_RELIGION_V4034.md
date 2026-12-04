# Classic Empire v4.0.34 — AI Government, Faith, and Missionary Navigation

- Every AI civilization stores an actual government and adopted state religion.
- Culture-weighted policy favors constitutional science governments for America, China, England, France, Germany and Brazil; other cultures may prefer monarchy when available. Democracy/Republic remain fallback science choices.
- Some religion-oriented cultures adopt Fundamentalism or Divine Right if unlocked and a state faith exists.
- AI normally supports its founded religion but may switch if another faith has at least twice the population influence of its current faith.
- Missionaries use breadth-first search over land to approach conversion targets and avoid occupied military tiles.
- AI hostile to the human player prioritizes converting player cities where another religion is available.
- Diplomacy displays the tracked government and state religion, not a technology estimate.
- Save format v17 persists AI government and state religion. v16 and older load with default Despotism and no adopted AI religion until the next AI policy update.

## Known limitations

- AI temple construction and diplomacy penalties are not fully implemented.
- Governments currently affect AI policy choices, but not all government-specific economy mechanics have been extended to AI.
- Pathfinding is land-only and does not transport missionaries across oceans.
- AI preference scoring uses distance plus hostility, not a full shortest-path cost ranking.
- Compilation and gameplay testing have not been completed in this environment.
