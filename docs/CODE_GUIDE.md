# Classic Empire — C++ Code Guide

## Start here
- `src/main.cpp`: the game code. The existing game is currently a single-file
  prototype, so this edition focuses on making it easier to navigate without
  changing its logic.
- `CMakeLists.txt`: builds the executable with SDL3 via pkg-config.
- `assets/terrain/`: terrain BMPs; `assets/cities/`: settlement art;
  `assets/units/`: unit sprites; `assets/advisors/`: advisor animations.

## Key data structures
- `Tile`: terrain type, exploration and improvements such as irrigation.
- `Unit`: position, movement, health, fortification, sleep and animation state.
- `City`: population, stored food, production, specialists and worked tiles.
- `Item`: unit or building that a city can produce.
- `Game`: owns the SDL window, renderer, textures, world state, event handling,
  gameplay rules and drawing routines.

## Game flow
1. `main()` constructs and runs the `Game`.
2. SDL events dispatch mouse and keyboard actions to game methods.
3. Unit actions update movement and unit state.
4. Turn processing applies city yields, growth, healing and production.
5. Drawing methods render the map, units, city interface and other overlays.

## C++ best-practice roadmap
The code has been whitespace-formatted without altering its program tokens.
A future *behavior-changing* refactor should be done in tested increments:
1. Extract `Tile`, `Unit`, `City` and rules into their own headers/sources.
2. Separate gameplay model from SDL rendering and input.
3. Replace magic numbers with named constants and scoped enums.
4. Use RAII wrappers for SDL resource lifetime.
5. Add unit tests for food yields, city growth, movement and healing.
6. Run `clang-format -i src/main.cpp` when clang-format is installed.

No new game mechanics were introduced in this readability edition.
