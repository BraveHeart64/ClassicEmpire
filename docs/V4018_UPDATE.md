# Classic Empire v4.0.18 — Government and Production Preview

## Government eligibility
- Despotism, Monarchy, Republic, Democracy and Communism have no religion prerequisite.
- Fundamentalism and Divine Right require a state religion present in a player city.
- Government technology prerequisites still apply.
- The government screen now distinguishes missing technology from missing religion.

## Production completed window
- Uses the same cultural unit texture lookup as map sprites for unit completions.
- Uses the actual in-game building icon for building completions.
- Uses the Bazaar sprite sheet for the Grand Bazaar.

## Cultural skin artwork
- This code release preserves the existing cultural sprite files. The skin colors *inside* those BMP files have not yet been repainted. Editing them requires a separate art pass and is not claimed as completed.
- Source assets: assets/cultures/<civilization ID>/unit_<kind>_f<frame>.bmp
- Unit texture loading: src/modules/game_core.inc; texture selection: src/modules/units_combat.inc.

## Verification
The archive was built and checked, but C++ compilation requires SDL3 development libraries not present in this environment.
