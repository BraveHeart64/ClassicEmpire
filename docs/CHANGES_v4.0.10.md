# Classic Empire v4.0.10 — Unit Rejoins Home City

Disbanding a player-owned unit while it stands on its original producing city returns one citizen to that city. The citizen is added as a farmer. The original city must still be owned by the player; otherwise the unit disbands without returning population. Units disbanded elsewhere do not return population. The starting Settler has no producing city, so cannot rejoin. The existing Delete key and disband button use this rule. Unit records are marked inactive, not erased, to preserve UI indices. No save-format changes.

Build/runtime verification not performed (SDL3 development package unavailable in this environment).
