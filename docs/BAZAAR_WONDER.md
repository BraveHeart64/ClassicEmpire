# Grand Bazaar wonder (v4.0.17)

## Rules

- Currency technology (index 14) unlocks the **Grand Bazaar** world wonder.
- It costs **150 shields** and is available in the **Build Improvements** carousel on the city screen. Scroll right to the final entry.
- Only one Grand Bazaar can exist worldwide. The build option is disabled after one is completed; other cities attempting it switch to Wealth.
- The owner of the Grand Bazaar pays **zero gold maintenance for every Marketplace** in its empire. Other improvements retain their normal upkeep.
- The effect transfers with ownership of the wonder city; if the wonder is destroyed, the benefit ends. A destroyed wonder can be built again.
- It works with the existing save file format: the Grand Bazaar uses bit 17 of the existing `City::buildings` field and production item index 17.

## 30-second animated celebration

After the wonder is built (normally or by rush-buying), a full-screen **30-second sprite-sheet cinematic** plays. The game uses `assets/wonders/bazaar_sheet.bmp`, containing 24 original 320x180 frames arranged in six columns and four rows. SDL3 renders individual frames at 8 frames per second, looping for 30 seconds. Press Esc, Enter, Space, or click to skip. The regular production-complete popup appears afterward.

An optional `assets/wonders/bazaar_preview_30s.mp4` is included for viewing outside the game. The game itself does **not** depend on a video decoder or the MP4.

## Source locations

- `src/main.cpp`: `BAZAAR_WONDER`, item cost/tech, cinematic state.
- `src/modules/ai_diplomacy.inc`: `bazaarExists()`, `bazaarOwnedBy()`, and `cityMaintenance()`.
- `src/modules/cities_economy.inc`: production availability, rush buying, and city-screen card.
- `src/modules/game_core.inc`: wonder completion, sprite-sheet loading, and input handling.
- `src/modules/render_ui.inc`: sprite-sheet cinematic rendering and completion popup.
- `src/modules/persistence_menus.inc`: accepts production index 17 in saved cities.

## Test checklist (Ubuntu)

1. Research Currency, open a city, scroll to the Grand Bazaar in Build Improvements.
2. Accumulate 150 shields or rush-buy. Check the animated cinematic lasts approximately 30 seconds, or skip it.
3. Check the production-complete popup still has Go to City and Continue.
4. Build Marketplaces and verify upkeep becomes zero for the civilization that owns the wonder.
5. Confirm other civilizations cannot build a second Grand Bazaar.
6. Save and load the game and verify the wonder remains and upkeep stays waived.

**Build note:** This source was not compiled in the preparation environment because SDL3 development libraries were not available there. Build and playtest it on your Ubuntu machine before relying on it.
