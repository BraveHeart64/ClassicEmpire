# Classic Empire v4.0.56 — Civ II map sprites and civilian escorts

Changes:
- Main-map units render a single static frame while retaining smooth interpolation between tiles.
- Combat window is reserved for military-versus-military battles.
- Settlers, Missionaries, Prophets, and Caravans cannot fight. If attacked without a military unit on their tile, they die immediately without combat dice or a battle window.
- A friendly military unit on the same tile acts as an escort and is attacked first.
- AI attackers prioritize military defenders; AI soldiers may share a tile with their own civilian units to protect them.
- Existing unit art is retained; map sprite display dimensions are slightly adjusted.

Limitations: Existing v4055 sprite images may still have cropped feet/arms baked into the files. The current battle window uses the existing limited animation frames; this patch does not create new hand-drawn combat frames. Ship transport remains unfinished. Compile and playtest are required.

Suggested tests: player and AI attacks on unescorted Settlers, Missionaries, Prophets, and Caravans; both sides' escorts sharing tiles; attacking a protected civilian; save/reload; combat window only for military units.
