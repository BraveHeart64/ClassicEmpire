# Classic Empire v4.0.4 — Undefended City Conquest

- Move a military unit (not a Settler or Caravan) onto an undefended AI city to conquer it.
- Attacking a city while at peace declares war on that city's civilization automatically.
- Garrisoned cities still require defeating every defending unit before occupation.
- Existing city population, production, improvements, and other city data are retained on capture.
- A city with an unknown AI owner is not attacked, avoiding unintended diplomacy changes.
- Based on the working v4.0.3 Settler occupancy/rerouting version.

## Build

```sh
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug -j4
```

## Test

1. Move a Warrior or other military unit next to an undefended foreign city.
2. Move into its tile. The city should transfer to your civilization.
3. Repeat with a defended city: combat should occur first.
4. Check that a Settler cannot conquer a foreign city.

This source patch has not been compiled or run in the authoring environment (SDL3 development headers are unavailable).
