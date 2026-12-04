# v4.0.37 — AI Settler Escort Garrison

When an escorted AI expansion Settler successfully founds a city, its existing escort moves onto the newly founded city tile and fortifies. The escort is not duplicated or spawned for free. The movement consumes its remaining movement for the turn, and the city becomes defended immediately. The starting capital remains exempt from the escort requirement.

Only successful city founding triggers this behavior; the escort otherwise continues accompanying the Settler. If another unit occupies the destination tile, the escort stays where it is.

Build/gameplay verification not performed in this environment.
