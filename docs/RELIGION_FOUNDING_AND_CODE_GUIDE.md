# Classic Empire v4.0.13 — Religion founding and readable source

## Religion rules

- Polytheism (technology 5) permits the discovering civilization to found **one** of the unclaimed polytheistic religions: Greek Mythology or Aztec Mythology.
- Monotheism (technology 34) permits the discovering civilization to found **one** of the unclaimed monotheistic religions: Judaism, Christianity or Islam.
- Religions are globally unique: once founded, another civilization cannot found that religion.
- Multiple civilizations can each found a different religion unlocked by the same technology. AI civilizations follow the same one-per-technology rule.
- The human player selects a religion using the religion overlay. Press F8 to reopen the screen if the opportunity was dismissed.
- AI civilizations automatically choose the first available religion in the relevant group once they have the technology and a city.
- Older version 13 saves remain readable; no save-file fields were added.

## Editing the source yourself

- Main C++ source: `src/main.cpp`.
- Search for `RELIGION FOUNDING` to find the commented founding implementation.
- `RELIGION_NAMES`: labels displayed to the player.
- `religionTechnology`: maps religion IDs to their unlocking technology.
- `canChooseReligion` and `foundReligion`: player founding rules.
- `aiFoundReligion` and `aiReligionTurn`: independent AI founding rules.
- `religionFounders`: global ownership (-1 unclaimed, 0 player, AI civ index + 1).
- `holyX` and `holyY`: location of the founding city.
- `aiEconomyTurn`: invokes AI founding each turn.
- The game is still predominantly a large single-file C++ project. This release adds spacing and explanatory comments around the new religion logic, but does not claim to refactor every preexisting system into separate classes/files.

## Build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j4
```

SDL3 development libraries are required (`pkg-config sdl3`).
