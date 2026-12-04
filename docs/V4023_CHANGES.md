# Classic Empire v4.0.23 — Settlers, Fog, City Artwork

- Every city's next expansion population requirement is 5 + active owned colonies + active settlers trained by that city. An in-flight settler counts immediately, then becomes an owned colony on founding (no double count). Only one active settler per civilization remains allowed.
- Conquered cities lose their former parent link and therefore have no inherited expansion penalty. A parent loses the penalty for a colony that is conquered.
- AI cities now use the same tier-based city textures as player cities, not red rectangles. Enemy cities and units are hidden until their tiles have been explored.
- All historical Markdown guides have been moved under docs/.

**Fog behavior:** The existing map stores explored (discovered), not a separate current line-of-sight flag. Enemy units on previously explored tiles may still be shown. True moving visibility requires additional per-turn visibility tracking.

**Counter semantics:** This counts active settlers and *currently owned* daughter colonies; it is not a permanent count of every settler ever trained. Loss of a colony reduces the requirement as requested.

Build/test status: source patch prepared; gameplay has not been tested.
