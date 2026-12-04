# v4.0.51 AI Prophet founding fix

When an AI discovers Mysticism, Polytheism, or Monotheism, the existing
`aiReligionTurn()` logic queues an available religion for that tech. The AI
now trains a Prophet when a city has sufficient shields and at least two
population (consistent with the v4.0.50 unit-production restriction).

The AI Prophet is spawned with movement points, then the Prophet-turn
routine is called after construction. The Prophet establishes the holy
city in the AI-owned city where it was trained and is consumed. This fixes
the prior issue where newly created hostile Prophets had zero movement and
never established the religion. A civilization may found multiple religions
from different technologies.

No save-format changes. No naval transport implementation changes.

Status: Source patched and ZIP integrity verified; not compiled or
playtested.
