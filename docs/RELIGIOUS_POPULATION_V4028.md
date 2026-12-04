# Classic Empire v4.0.28 — Religious population foundation

## Implemented
- City-specific religion percentages (integer percentage points; total <= 100, remainder unaffiliated).
- Passive competition/spread for player and AI cities; religious buildings add +10 to the nearby spread roll.
- Each religion can construct its own sanctuary. Construction shifts +10 percentage points toward that faith, taking share from competing faiths and unaffiliated citizens. The next unbuilt religion is selected automatically, prioritizing the state religion.
- Save version 15 persists percentages, sanctuary flags, and conversion progress; older saves initialize shares from the religion-presence mask.
- Core functions for missionary conversion (three actions, holy-city protection) and domestic Fundamentalist inquisition are present for later unit integration.

## Not yet implemented
- Missionary and Inquisitor trainable units, orders, movement, targeting UI and AI use.
- Full diplomatic penalties for all state-religion adherents; current inquisition core only penalizes the founding civilization.
- Distinct per-sanctuary maintenance and detailed city percentages UI.
- Compiler and gameplay validation. Do not treat this as a complete espionage/religion feature release.
