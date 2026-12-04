# Classic Empire v3.9 — Multiple Religions per City

The engine already stores each city's religions as a five-bit mask and permits multiple faiths to coexist. This release makes that capability clearer in the city interface.

- The city screen now displays an icon for **every** religion present in that city, alongside the existing world-map icons.
- Holy City icons receive a gold underline in both views.
- Passive religion spread treats each religion independently, so a city may gain more than one faith in a turn.
- Founding a new religion adds its bit without removing existing religions.
- The existing save/load format preserves all five religion bits per city.
- State religion remains an empire-level choice; it does not erase other religions.

Note: No SDL3 compiler or runtime test was performed in this environment.
