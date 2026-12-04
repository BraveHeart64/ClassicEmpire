# Classic Empire v3.7 — Religion symbols on the map

City religion icons are drawn above each player city on the main map. They reflect the existing per-city religion bitmask, including multiple religions, and automatically update as faith spreads. A golden underline denotes the Holy City of that religion.

- Greek Mythology: gold lightning bolt
- Aztec Mythology: jade snake
- Judaism: gold seven-branched menorah
- Christianity: ivory cross
- Islam: green crescent and star

No external sprite files or Unicode font support required. This does not add AI religion founding or AI-city religious tracking, which are still pending features.

Build: cmake -S . -B build && cmake --build build -j$(nproc)
