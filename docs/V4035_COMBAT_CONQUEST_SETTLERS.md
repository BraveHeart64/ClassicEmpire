# v4.0.35 — Combat casualties, conquest choice and AI Settler escorts

- Defeated military units subtract one population from their home city, minimum population one. Civilian deaths do not reduce city population. Cities are not automatically razed by combat.
- Capturing an enemy city presents K to keep or R to raze. Existing city-screen razing remains available.
- AI expansion Settlers wait for an escort. Military units from the same civilization travel toward waiting Settlers; an AI with no military can train an escort using shields and a population cost. The starting Settler does not need an escort.
- Removed an arbitrary six-city expansion cap; the existing population thresholds and one-active-Settler-per-civilization limit remain.

## Limitations
- The conquest prompt is not yet saved in the save file. If a save is loaded during a pending prompt, the city is already kept.
- AI escort routing uses the existing pathfinding, which can fail for unreachable landmasses.
- Compilation and playtesting are unverified in this environment.
