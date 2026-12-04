# v4.0.55 — Unit art integration

Includes transparent extracted art and 16 frame variants per supported unit, plus eight faith-specific missionary variants. Frames 0–7 use bobbing/offset walking motion; frames 8–15 use a rotated lunge pose. Map movement and attack animation selects these frames; battle popup uses updated attack poses when present. Existing assets remain as fallbacks.

Important: source artwork is a composed illustration, not a production sprite atlas. Character extraction uses automatic segmentation, so edges and missing details may need manual cleanup. These are procedural pose variants, not individually hand-drawn limb animations. Combat window still uses its existing four-frame timeline, and naval transport is not implemented.

Not compiled or playtested. Back up existing saves.
