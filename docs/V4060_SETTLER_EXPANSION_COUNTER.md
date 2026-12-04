# v4.0.60 — Per-city permanent Settler expansion counter

Each city starts with required population 5. Each successfully founded colony
from that parent city increases its permanent requirement by 1. Living active
Settlers from that city reserve one additional slot until they settle or die.
Each player/AI city tracks its own counter. Population equal to the requirement
is sufficient. Loss or razing of a colony does not reset its parent counter.

Save format 25 appends foundedColonies to each city record. Previous formats
remain readable; existing children reconstruct the minimum historical count,
but colonies already destroyed in old saves cannot be inferred. Save a new
v25 game to preserve future counts. All production paths use the shared
canTrainSettler/expansionThreshold checks.

Recommended test: parent city pop 5 -> settler founds -> requirement 6;
second city remains requirement 5; capture/raze first colony -> still 6;
AI city also progresses; save/load -> same requirements; active settlers
reserve capacity; verify population exactly equal to requirement succeeds.

Not yet compiled or runtime playtested.
