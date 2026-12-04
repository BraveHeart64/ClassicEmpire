# Classic Empire v4.0.54 — New unit sprites

Dedicated 64x64 sprite art for Trireme (ID 25), Caravan (ID 12), Chariot (ID 27), Horsemen (ID 28), and Knights/Samurai (ID 18). The new art is loaded as BMP with magenta transparency through SDL3's existing texture loader, and is used in the world map and any city UI that calls unitSprite(). Source PNGs with alpha are included in assets/units for future editing.

The sprites are currently single-frame illustrations (no directional animations). Knight and Samurai currently share the same mounted knight sprite; a culture-specific Samurai sprite is future work. Caravel continues to use existing placeholder art. Naval transport is not implemented by this art update.

The assets are AI-generated and extracted into standalone transparent sprites. This build has not been compiled or playtested; SDL3 headers were unavailable in this environment.
