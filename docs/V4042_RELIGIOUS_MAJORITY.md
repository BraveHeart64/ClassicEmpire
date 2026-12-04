# Classic Empire v4.0.42 — Religious Majority Pressure

## Rule
A religion must have strictly more than 50% followers in strictly more than
half of a civilization's cities. A city with no religion over 50% does not
count toward a religious majority. After 20 consecutive turns with the same
majority faith differing from the adopted state faith, a demand occurs.

## Player
A modal displays the demanding faith:
- A or Enter: adopt the faith.
- R or Escape: refuse, triggering five turns of unrest in each owned city.
The demand repeats after another 20 turns if the same majority persists.
The counter resets when the majority changes, disappears, or matches the
state religion. A player can avoid pressure by converting enough cities
back to their state religion.

## AI
AI civilizations obey the same 20-turn threshold. A tolerant AI without
a protected founding faith adopts the demanded religion. Fundamentalist
and Divine Right governments, or AIs protecting their founded religion,
refuse and receive five turns of unrest in their cities. Missionaries
remain available to counter rival faiths.

## Persistence
Save format 19 adds a per-civilization pressure timer and majority faith,
plus a pending player demand. Older saves initialize pressure to zero.

## Known limitations
No explicit pre-demand warning, and AI government policy may still change
on technology progression. Compilation and gameplay testing not performed.
