# v4.0.2 AI Settler Freeze Repair

GDB showed the main thread in Game::aiSettlerTurn(), inside std::vector<Unit>::size().
The previous AI settler site-selection code repeatedly checked every city and
searched the army to infer city ownership for every candidate tile and every
settler. This revision caches city exclusion zones once per turn and bounds
site searches to a 29x29 neighborhood. It also snapshots the number of units
before movement, so unit iteration has a finite bound.

AI settlers still require population and shields, physically traverse the map
using BFS, and are consumed upon founding a city. No city spawning shortcut.

Not compiled or runtime-tested in this environment. Please verify turn 6 and
play through 30+ turns before relying on the fix.
