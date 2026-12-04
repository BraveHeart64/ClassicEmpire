# Hinduism religion marker

Hinduism (religion ID 5) now uses a saffron stylized Om (ॐ) symbol drawn directly with SDL line and rectangle primitives in `src/modules/religion.inc`, `Game::drawReligionSymbol`. This is a small pixel-style approximation for 20x20 religion markers, not a text-font glyph. It is displayed anywhere the shared religion symbol renderer is used, including cities and religion panels.
