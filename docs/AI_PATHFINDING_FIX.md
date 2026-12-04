# v2.5.1 — AI civilization selector and pathfinding

## Main menu
- Click the distinct `-` and `+` buttons next to AI CIVILIZATIONS.
- Alternatively, press Left/Right, numpad -/+, or regular -/+.
- The count is clamped to 0–4. Select **NEW GAME** to apply the setting.
- Loading a saved game restores the AI civilizations from that save; it does not use the new-game selector.

## AI navigation
- Replaced single-step greedy movement with breadth-first search (BFS) across land tiles.
- The algorithm considers eight neighboring tiles, avoids ocean, and blocks diagonal corner-cutting between two ocean tiles.
- Each unit takes the first step along a shortest traversable route toward its target.
- If the destination cannot be reached over land, it moves toward the closest reachable tile instead of attempting an ocean step.

## Current limitations
- AI still does not have naval transport or sophisticated combat/city capture logic.
- Units can share tiles. AI targets the nearest player city by distance, rather than evaluating multiple cities for land connectivity.
- This source has not been compiled or play-tested here because SDL3 development files are not installed.
