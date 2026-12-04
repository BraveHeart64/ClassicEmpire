# Classic Empire v4.0.47 — Prophets, founding history and holy-city control

## Rules
- The original founding civilization is recorded permanently in `religionFounders`.
- A faith is commissioned after the appropriate research (Mysticism, Polytheism, Monotheism). It is not founded immediately.
- Player: select a faith on the Religion screen (F8); train a Prophet (50 shields); move the Prophet adjacent to a friendly city and press P. The Prophet is consumed and that city becomes the holy city.
- AI: commissions a faith when eligible, trains a Prophet using city shields, and establishes the holy city where the Prophet was trained.
- The owner of the holy city, not its original founder, receives +2 gold per city worldwide containing followers of that religion, each turn. Conquest transfers this income automatically.
- Razing a holy city removes its holy-city status and income, gives a -40 trust penalty and 15-turn audience cooldown to civilizations with the faith as state religion or significant followers, and causes five turns of unrest in player cities with followers.
- The religion screen identifies the original founding civilization and current holy-city controller.
- Save format v23 records pending Prophet commissions; old saves are read with no pending Prophet.

## Caveats and test plan
- This source archive has not been compiled or playtested in the available environment (SDL3 development package absent). Back up saves before trying it.
- Existing founded religions in old saves retain their original holy cities; Prophets apply to new foundations.
- AI currently founds in the Prophet's home city, not via a strategic multi-city choice.
- Religious unit art temporarily reuses an infantry sprite. Dedicated Prophet art is still needed.
- Razing penalties apply to player-initiated razing; the current game does not support AI razing.
- The gold bonus is an initial balance choice, not playtested.

## Regression checks
1. Load a v22 game and confirm cities, techs and religions remain intact.
2. Research Mysticism; commission Buddhism; build a Prophet and found it in a chosen city.
3. Save during an unfulfilled Prophet commission; reload and finish it.
4. Capture a holy city and confirm income changes ownership while founder remains the same.
5. Raze the holy city and confirm diplomatic and unrest consequences.
6. Observe AI founding and holy-city ownership after conquest.
