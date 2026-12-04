# Classic Empire v4.0.12 — City Naming

- Each civilization receives real-world default city names.
- When the player founds a city, a text-entry prompt opens. Enter confirms, Escape accepts the default (cancel editing).
- Press N in a city screen to rename it at any time. Backspace deletes text; names up to 40 bytes.
- AI cities are named from civilization-specific lists. Names repeat with numbered suffixes after eight cities.
- City ownership is stored separately from names, preventing renaming from breaking AI ownership and conquest.
- Save version 13; older saves can be loaded.

Build: cmake -S . -B build && cmake --build build -j4
