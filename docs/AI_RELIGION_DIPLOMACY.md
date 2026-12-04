# AI religion badges and diplomacy government — v4.0.24

- Explored AI cities show the symbols of religions present in them, above the city name. Holy cities have a gold underline. Unexplored cities stay hidden.
- The diplomacy screen lists religions present in the contacted civilization's cities. This does **not** imply an adopted state religion: the current AI simulation does not track AI state religion.
- The diplomacy screen displays an **estimated** government from the AI's known government technologies (Communism > Democracy > Republic > Monarchy > Despotism). The game currently has no per-AI government state. A future implementation should add persistent `aiGovernment[civ]` and use that for real government mechanics.
- The embassy technology list is limited to five entries to make room for the new labels.
