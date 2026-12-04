# Classic Empire v3.4 — Civilization selection and culturally styled units

Click NEW GAME or press N in the main menu. Choose from Japan, America, Russia, China, Korea, India, Aztec, England, France, Germany, Spain, Brazil, and El Salvador. Click a nation and START GAME, or use arrow keys and Enter. Escape goes back.

Each culture has 16-frame variants for the five current unit types (Settlers, Warriors, Phalanx, Archers, Swordsmen), with distinct palette colors and culturally inspired helmets, crests and headwear. Warriors carry short spears, while Swordsmen carry long bright blades. The source art is intentionally simple placeholder pixel art, not historical reconstruction.

Enemy civilizations use different cultural sprites in new games, based on assigned starting faction. The underlying AI still shares one diplomatic side; separate independent faction gameplay is not implemented here.

Save format 6 stores selected civilization and per-unit visual culture. Versions 1–5 can still load, defaulting to Japan when no player culture was saved. This release retains all gameplay systems from v3.3.

Requires SDL3 development files. Build: cmake -S . -B build && cmake --build build -j$(nproc).
