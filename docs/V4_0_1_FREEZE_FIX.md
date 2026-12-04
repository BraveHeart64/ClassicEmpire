# v4.0.1 AI Turn Performance Fix

- AI BFS now precomputes occupied tiles once per path request instead of scanning the entire army for each candidate neighbor.
- Adds a hard BFS node budget bounded by map size.
- Validates AI settler civilization IDs before indexing per-nation arrays, preventing an out-of-bounds access.
- AI settlers still move physically and establish cities; no automatic city spawning.

This is a targeted fix for a likely performance bottleneck and memory safety issue, not a confirmed reproduction. Not compiled or runtime-tested here. If the hang persists, obtain a GDB backtrace while the game is frozen (Ctrl+C in GDB, then bt).
