# Classic Empire v3.1: File Menu and Pillage

- During gameplay, click **File** at the top left, select Slot 1/2/3, then Save or Load.
- F10 toggles the File menu; F5 saves to the current slot; F9 loads from it.
- The existing save format and three slot paths remain unchanged. Saves are in `saves/` relative to the working directory.
- **X** orders the selected military unit to pillage a road or irrigation on its current tile. Requires an active war and proximity within 2 tiles of an AI city. Pillage costs the rest of the unit's turn. Roads are destroyed before irrigation.
- This is a provisional enemy territory check because individual civilization borders are not yet modeled. It does not yet implement gold from pillaging or automatic tile denial by stationed enemies.
- This build has not been compiled or play-tested with SDL3 here. Please test saving/loading and pillaging on Ubuntu.
