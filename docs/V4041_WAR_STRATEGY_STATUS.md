# v4.0.41 — War strategy foundation

Implemented:
- AI wartime objective selection rotates every six turns between blitz (nearest city),
  feint (second-closest city), and harassment (nearby exposed player units).
- Missionaries are excluded from military combat AI.
- Wartime AI missionary target priorities account for government: Fundamentalism
  favors defending own cities and opposing enemy faiths; Republic and Democracy
  do not receive extra war-conversion incentives.

Limitations:
- Feint is target diversion only, not coordinated troop withdrawal.
- Harassment targets units, not farms, roads, or trade.
- No troop grouping, multi-turn operation memory, or attack coordination.
- No 20-turn religious majority demand or unrest, and no UI notification.
- No new save fields.
- Not compiled or playtested in this environment.
