# Classic Empire v4.0.62 — Coastal Navy and Sprite Fit

- Trireme and Caravel may be queued only in cities with orthogonally adjacent ocean.
- Player-built ships launch on an unoccupied adjacent ocean tile; if all are occupied, production waits and shields are retained.
- Ships can enter ocean only; land units cannot enter ocean. This does **not** implement boarding, disembarking, transport, or AI naval routing.
- World map sprites preserve texture aspect ratio; naval units are smaller, and Prophet/Missionary images fit inside a reduced box. City unit thumbnails and production cards also use aspect-fit.
- Preexisting transparent sprites with missing pixels cannot be restored by scaling.
- Build and runtime validation pending.
