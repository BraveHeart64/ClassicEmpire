# Unit sprites and combat window — v2.3

The original 200x200 unit PNG sheets contained overlapping frames. Their 50x50 BMP cuts sometimes showed neighboring figures. The game uses the BMP files, so this release cleans those 80 BMPs by isolating the primary figure, centering it, and using magenta transparency. Frames with badly clipped figures reuse nearby intact poses. Original PNGs are kept for reference.

On attacking a hostile unit, a separate 620x320 SDL3 battle window appears, animates both units with health bars for approximately 1.5 seconds, then closes automatically. The existing battle damage is resolved afterward. The battle window creates and destroys its own renderer and textures.

Limitations: Some animations reuse intact poses because the source images are damaged; distinct new animation drawings would require new source artwork. SDL3 headers are unavailable here, so compilation and runtime testing remain to be done on your Linux machine.
