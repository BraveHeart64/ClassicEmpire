# Classic Empire v2.4 — Temple Happiness and Technology Tree

## City happiness
- A Temple becomes available after Ceremonial Burial and costs 40 shields.
- A completed Temple makes up to **two unhappy citizens content**.
- In this simplified model, the first two citizens are naturally content.
  Unhappy citizens = max(0, population - 2 - temple bonus).
- When more than half of a city's citizens are unhappy, it enters civil
  disorder, reducing shield and trade production by half.
- The city window shows content and unhappy counts and a disorder warning.
- This is an original simplified model inspired by classic Civilization; it
  is **not** a full implementation of Freeciv happiness rules (luxuries,
  military police, wonders, government effects, etc.).

## Technology tree
- Open Science with **K**.
- The technology tree displays all 34 existing technologies as connected nodes.
- Green = discovered; blue = eligible; gold = current research; gray = locked.
- Arrows scroll the tree horizontally and vertically; click a blue node to
  choose it for research. ESC closes the overlay.
- Connecting lines represent the two existing prerequisites per technology.
- Technology identifiers are unchanged so unit, building and government
  unlocks continue using the existing references.
- The tree follows Freeciv's prerequisite-based approach, but the current
  34-tech selection and prerequisite list are a **simplified custom ruleset**,
  not an exact import of any official Freeciv ruleset.

## Build
```
cmake -S . -B build
cmake --build build -j$(nproc)
./build/classic_empire
```

This release was packaged and checked for archive integrity, but was not
compiled or runtime-tested in this environment (SDL3 development headers
are not installed here).
