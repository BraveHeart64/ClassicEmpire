# Classic Empire — Build Guide

Instructions for source version **4.0.68 (Approved Archer Missionaries)**.

## Requirements

- CMake 3.16 or newer
- C++17 compiler
- SDL3 development libraries (not SDL2)
- pkg-config or pkgconf
- Git (if cloning the repository)

The CMake target is `classic_empire`. Keep the `assets/` and `src/` directories intact. Run the game from the repository root so relative asset and save paths resolve correctly.

## 1. Linux (Ubuntu 22.04 or newer)

Install the build tools:

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config git
```

Install SDL3 development files if your distribution provides them:

```bash
sudo apt install libsdl3-dev
```

Ubuntu 22.04 standard repositories may not provide SDL3. If the package is unavailable, build SDL3 from its official source instead:

```bash
git clone --branch release-3.2.0 --depth 1 https://github.com/libsdl-org/SDL.git SDL3
cmake -S SDL3 -B SDL3/build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local
cmake --build SDL3/build --parallel
sudo cmake --install SDL3/build
sudo ldconfig
```

SDL 3.2.0 is an example release, not a verified minimum for this game. Install any additional platform development dependencies required by SDL for your desktop (see [SDL Linux instructions](https://wiki.libsdl.org/SDL3/README-linux)).

Verify that SDL3 is discoverable:

```bash
pkg-config --modversion sdl3
```

If necessary, add the directory containing `sdl3.pc` to `PKG_CONFIG_PATH`, for example:

```bash
export PKG_CONFIG_PATH=/usr/local/lib/pkgconfig:/usr/local/lib64/pkgconfig:$PKG_CONFIG_PATH
```

Clone and build the game:

```bash
git clone git@github.com:BraveHeart64/ClassicEmpire.git
cd ClassicEmpire
cmake -S . -B build-linux -DCMAKE_BUILD_TYPE=Release
cmake --build build-linux --parallel
./build-linux/classic_empire
```

For a private repository, configure GitHub SSH access first, or use an authenticated HTTPS clone. If you already downloaded the source, skip the clone and open the extracted project directory instead.

## 2. Windows (native 64-bit build using MSYS2)

**Important:** Version 4.0.68 contains Linux-specific source code. Apply the portability changes below before attempting a native Windows build. These changes are proposed, not tested on Windows.

### Prepare the source

In `src/main.cpp`, remove these two POSIX headers (the inspected source has no other uses requiring them):

```cpp
#include <unistd.h>
#include <sys/wait.h>
```

In `src/modules/game_core.inc`, locate the following block inside the initialization code:

```cpp
char exe[PATH_MAX];
ssize_t n=readlink("/proc/self/exe",exe,sizeof(exe)-1);
if(n>0) {
  exe[n]='\0';
  videoDir=std::filesystem::path(exe).parent_path().parent_path()/"assets"/"advisors";
}
if(!std::filesystem::exists(videoDir))videoDir="assets/advisors";
```

Replace that block with SDL3's portable executable-directory API:

```cpp
if (const char* base = SDL_GetBasePath()) {
    videoDir = std::filesystem::path(base).parent_path();
    // SDL_GetBasePath may include a trailing separator.
    if (videoDir.filename().empty())
        videoDir = videoDir.parent_path();
    videoDir = videoDir.parent_path() / "assets" / "advisors";
}
if (!std::filesystem::exists(videoDir))
    videoDir = "assets/advisors";
```

Alternatively, for the documented workflow of always launching from the repository root, simply replace the entire original block with:

```cpp
videoDir = "assets/advisors";
```

Use only one replacement. Keep the following `terrainDir` and `iconDir` code unchanged. SDL3 owns the pointer returned by `SDL_GetBasePath()`; do not free it.

### Install the Windows toolchain

1. Install [MSYS2](https://www.msys2.org/).
2. Open the **MSYS2 UCRT64** terminal (not the plain MSYS terminal).
3. Update packages with `pacman -Syu`. If asked to close the terminal, reopen UCRT64 and run the update again.
4. Install the tools and SDL3:

```bash
pacman -S --needed git mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-sdl3
```

Verify the environment:

```bash
g++ --version
cmake --version
pkg-config --modversion sdl3
```

### Configure, compile and run

In UCRT64, clone the repository or navigate to the extracted source directory (Windows `C:\Users\YourName\Downloads` is `/c/Users/YourName/Downloads`):

```bash
git clone https://github.com/BraveHeart64/ClassicEmpire.git
cd ClassicEmpire
cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-windows --parallel
./build-windows/classic_empire.exe
```

A private repository requires authentication. Run from the project root, not from inside `build-windows`.

UCRT64 normally supplies the required DLLs through its PATH. To run outside that terminal, add the UCRT64 bin directory to PATH or distribute the required runtime DLLs alongside the executable, including SDL3.dll. Inspect dependencies with `ldd build-windows/classic_empire.exe` in UCRT64. Keep the assets directory available and launch with the project root as the working directory. This is a development build procedure, not a tested standalone Windows distribution.

## 3. Understanding the CMake commands

| Command or option | Purpose |
| --- | --- |
| `cmake -S . -B build-linux` | Configure the source in the current directory and generate build files in a separate directory. |
| `-DCMAKE_BUILD_TYPE=Release` | Enable the release build configuration. Use `Debug` for debugging. |
| `-G Ninja` | Select Ninja as the build system. |
| `cmake --build build-linux --parallel` | Compile and link the game using the configured build system. |

The existing `CMakeLists.txt` uses `find_package(PkgConfig REQUIRED)` and `pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)` to find and link SDL3. No CMake changes are expected for the UCRT64 approach.

## 4. Troubleshooting

- **SDL3 not found:** Run `pkg-config --modversion sdl3`. Install SDL3 development files and check the pkg-config search path.
- **PkgConfig not found:** Install `pkg-config` on Linux or the UCRT64 pkgconf package on Windows.
- **unistd.h, sys/wait.h or readlink errors:** Apply the portability changes in section 2.
- **Missing textures or advisor assets:** Run from the repository root and check that `assets/` was downloaded completely.
- **CMake cache points to another computer:** Use a fresh build directory. Do not reuse the uploaded Linux build cache on Windows.
- **Missing DLLs:** Run inside UCRT64 or supply the required runtime DLLs.

## 5. GitHub repository maintenance

Add `build-linux/` and `build-windows/` to `.gitignore` alongside the existing `build/` rule. Do not commit generated binaries or CMake caches. If already tracked, remove them from the Git index separately without deleting local files.

Save this guide as `BUILD.md` in the repository root and optionally link to it from `README.md`:

```markdown
## Building from source
See [Build instructions for Linux and Windows](BUILD.md).
```

## Verification status

This guide was prepared by inspecting the supplied v4.0.68 archive, including its CMake configuration, source headers, asset initialization and existing documentation. Neither platform was compiled or playtested as part of preparing this guide. Windows compatibility changes must be applied and tested before claiming native Windows support.
