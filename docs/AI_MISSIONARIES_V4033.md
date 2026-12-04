# AI Missionary policy v4.0.33 (partial)

AI civilization chooses a founding religion unless a competing religion has twice its weighted following; then it promotes the competitor. Requires Mysticism and a matching temple to train missionaries. AI trains at most one missionary per civilization at a time and spends shields with the existing one-completion-per-city-per-turn gate. Missionaries seek city populations of other faiths and attempt conversion using the same `missionaryMission` routine as the player.

Limitations: Government is not a persistent per-AI choice yet, so policy cannot accurately depend on actual government. Movement uses a simple land step, not full pathfinding. Temple construction automation is not added. AI missionary movement/combat interactions and SDL compilation are unverified.
