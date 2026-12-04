# Classic Empire v2.8: City Conquest

- During war, move a military unit (not a Settler) onto an opposing city tile to capture it.
- All defending enemy units must be defeated before capture. Existing combat exchanges still apply.
- The AI prioritizes player cities as strategic destinations and captures undefended cities by entering them.
- During peace, conquest is disabled.
- Captured cities retain population, buildings, food, shields, and production.
- Captured cities move between the player and AI city collections and therefore persist in the existing save format.
- City ownership is still simplified to player vs. combined AI; individual AI civilization ownership remains future work.

Build with `cmake -S . -B build && cmake --build build -j$(nproc)`.
