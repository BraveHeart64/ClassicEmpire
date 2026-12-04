# Classic Empire v2.5.2 — const-correctness fix

Fixed three C++ compilation errors in `Game::nextAiStep(...) const`.

`Game::at(int,int)` previously returned only a mutable `Tile&` and was
not marked `const`. The const AI pathfinding method could not call it.

Added a `const Tile& at(int,int) const` overload, preserving the existing
mutable overload for tile modifications. No gameplay logic was changed.

This package has not been compiled or run-tested in an SDL3 environment.
