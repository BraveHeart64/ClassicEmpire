# Classic Empire v4.0.22 — Science and unit colors

Science is a continuous city production choice only when the city has a Library.
A Library provides +1 science per citizen, University +2, and Research Lab +4.
The bonuses stack to +3 with Library and University, or +7 with all three.
University requires the University technology and an existing Library.
Research Lab requires Industrialization and an existing University.
If a city loses its Library and has no other research buildings, Science focus falls back to Wealth.
AI cities follow the same gate and receive the same science bonuses.

The recolor pass modifies visible head/face pixels of the culture BMPs using a
natural-tone palette while leaving armor, clothing and the magenta transparency
key intact. This is a targeted pass, not a full redraw of every sprite pose.

Pixel recoloring scope: green/blue head pixels in the existing culture animation
frames. The remaining green/blue uniform and armor pixels are deliberately
preserved. Inspect all unit poses in game for any remaining skin artifacts.
