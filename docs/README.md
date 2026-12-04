# Classic Empire v4.0.16

Read `docs/COMPLETE_DOCUMENTATION.md` for all game guides, changes, and source organization.

## Build on Linux

Requires CMake, a C++17 compiler and SDL3 development files.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j4
./build/classic_empire
```

## Source files

- `src/main.cpp`: game data structures, `Game` state, module includes and entry point.
- `src/modules/*.inc`: grouped `Game` member function definitions included inside the class.

This release has not been compiled or playtested here.


## v4.0.19 changes
Unit production carousel hides units until the required technology is researched. Existing pixel-art BMP unit frames have a first-pass natural skin recolor in face/hand regions; see `docs/SKIN_PALETTES.md`.
