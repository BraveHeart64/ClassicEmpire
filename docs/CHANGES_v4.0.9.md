# Classic Empire v4.0.9 — Continuous city focuses

Choose **Wealth**, **Luxury**, or **Science** in the city production panel (scroll the lower production row to the right). These never complete and never train units.

- Wealth: converts 50% of the city's **net shields produced this turn** into gold (integer rounded down).
- Luxury: makes up to one citizen per population point content, suppressing local disorder while selected.
- Science: produces **one extra beaker per citizen per turn**.
- Focus projects cannot be rush-bought; existing stored shields remain for when conventional production resumes.
- AI cities with a low treasury switch to Wealth, and those with armies at or above total population switch to Science instead of endlessly training units. This is a preliminary AI focus policy; full AI economy parity is still future work.
- Older saves remain readable; the production ID range is extended from 0..12 to 0..16.

Build: `cmake -S . -B build && cmake --build build -j4` (requires SDL3).
