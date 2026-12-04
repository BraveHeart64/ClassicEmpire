# Classic Empire v3.0 — Religion Foundation (incremental development build)

Implemented in source:
- Added Monotheism to the research tree (requires Polytheism).
- Researching Polytheism prompts a choice between Greek Mythology and Aztec Mythology.
- Researching Monotheism prompts a choice among Judaism, Christianity, and Islam.
- Each religion has one founding slot; the first founder establishes a holy city.
- Player's chosen religion becomes the state religion; F8 opens the religion screen.
- R on the religion screen cycles religions present in the player's cities.
- Religions spread passively among nearby PLAYER cities, using a distance-based chance each turn.
- Fundamentalism now requires a state religion present in one of the player's cities.
- New games begin at peace with the existing shared AI faction.
- Version 4 save format records religion founder, holy city, state religion, and religions in cities; older version 1-3 saves can be read.

Not yet implemented (important):
- Separate civilization ownership and diplomatic negotiations/first contact, AI treaty decisions, and nation selection.
- AI founding or spreading religions, religion spreading across AI/player borders, and full multi-civilization religion competition.
- Preacher and missionary units, unique religious military units and bonuses.
- Catapult bombardment/collateral damage, new siege units, walls, Axemen, and War Elephants.
- Independent diplomacy and AI city-state religion logic.

This is a source-level update. SDL3 is not installed in the build environment, so this release has NOT been compiled or gameplay-tested. Build on Ubuntu using `cmake -S . -B build && cmake --build build -j$(nproc)`.
