Classic Empire v4.0.17 — Grand Bazaar Wonder

Changes:
- Currency unlocks the Grand Bazaar world wonder (150 shields).
- Only one Grand Bazaar may exist worldwide.
- Marketplace maintenance is waived for the civilization owning the wonder.
- A 30-second animated sprite-sheet celebration plays when the wonder is built.
- Esc, Enter, Space, or click skips the celebration.
- Includes optional 30-second MP4 preview, but SDL3 plays the BMP sprite sheet directly.
- All previous v4.0.16 source modules and documentation are retained.

Build:
  cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
  cmake --build build-debug -j4
  ./build-debug/classic_empire

For detailed rules and code locations, see docs/BAZAAR_WONDER.md.
