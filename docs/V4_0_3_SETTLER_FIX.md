# Classic Empire 4.0.3 — Settler occupancy and rerouting

- Settler BFS now treats **all** living units, friendly and foreign, as obstacles, including on the destination tile.
- No city may be founded atop another unit or inside the existing city exclusion zone.
- When a preferred settlement site is blocked or unreachable, the AI tries up to six alternative destinations, then ends that settler’s turn.
- Occupancy counts are cached and updated after movement or founding; repeated full-army collision scans were removed from the movement loop.
- BFS searches at most MW*MH map cells per attempt and returns no move if the goal is unreachable.
- This release focuses on the requested occupancy fix. Starting every civilization with a Settler is **not yet changed**.
- The code was not compiled in this environment because SDL3 development libraries are unavailable here. Please build and test on Ubuntu.
