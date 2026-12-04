# Human skin tones and unit art

Classic Empire loads 50x50 BMP pixel-art unit frames from `assets/units` and `assets/cultures/<civilization ID>`; these are not drawn as individual rectangles in C++.

This update recolors the head/hand regions of the generated frames using natural skin colors while leaving armor and uniforms elsewhere unchanged. This is a first-pass recolor; inspect each frame and revise the pixel masks as necessary, especially helmets, weapon hands, and unusual animation poses. The palette values and mask are in the update script used to create this release. Cultural identity does not determine every person's skin color.

The city unit carousel now uses `CITY_UNIT_ITEMS` in `src/main.cpp` and filters it through `unlocked(id)`. Locked unit types do not appear at all. Buildings remain visible and may show LOCKED status.
