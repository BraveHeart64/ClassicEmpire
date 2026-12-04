# v4.0.57 — Full-body sprite framing repair

Re-extracted existing unit portraits with lower crop bounds to include feet and legs, then fitted each complete alpha image inside a padded 96x96 frame. Map render rectangles enlarged to 56x60 (Settler 56x56) and repositioned so feet align near the tile baseline. Kept single-frame map movement and the existing combat-window logic.

Source is a composited concept illustration, not original layered art. Automated background removal may leave artifacts, and some artwork cannot be recovered if missing from the source. No new limb animation was added. Not compiled or playtested.
