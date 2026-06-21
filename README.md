# C++ Tower Defence

A modular 2D tower defence game built with C++20, raylib, CMake, GoogleTest, and nlohmann/json.
Designed as a portfolio project demonstrating clean architecture, testable logic, and professional tooling.

## Features

**Gameplay**
- Grid-based maps loaded from JSON
- 4 tower types (Basic, Sniper, Rapid, Slow), each with 2 upgrade tiers
- 4 enemy types (Basic, Fast, Tank, Boss) with per-wave difficulty scaling
- 3 hand-designed levels with progressively harder waves
- **Continuous run mode** — pick a starting level, then play through every level in
  one run; lives, cash, and score carry over and enemies escalate each level until
  you clear them all (→ menu) or run out of lives
- **Homing projectiles** — in-range shots always land (no wasted fire)
- Economy (money/lives/score), sell & upgrade towers, placement ghost preview
- Pause, 2× speed, restart-run, return-to-menu

**Menu & UX**
- Full menu system: **Main, Level Select, Leaderboard, Settings, Accessibility**
- **Leaderboard** — top-10 **named** scores per starting level, persisted to JSON
- **Settings** — player name (text entry), difficulty (Easy/Normal/Hard), volume, mute
- **Difficulty modes** alter starting money, lives, and enemy health scaling
- **Run statistics** screen (waves survived, kills, towers built, damage, money)

**Accessibility**
- Colour-blind-safe palettes (Protanopia / Deuteranopia / Tritanopia)
- **Redundant letter coding** on enemies — colour is never the only cue
- High-contrast mode, reduced-motion mode, adjustable UI scale, FPS toggle
- All preferences persisted and applied live

**Engineering**
- Save/load of settings + high scores (JSON, atomic round-trip tested)
- Audio degrades gracefully — missing sound files never crash the game
- **48 unit tests** across the pure-logic core

## Architecture

The codebase is split into two layers:

| Layer | Target | Dependencies |
|-------|--------|-------------|
| Pure logic | `td_core` (static lib) | nlohmann/json only — **no raylib** |
| Rendering/input/audio/menu | `td` (executable) | `td_core` + raylib |
| Tests | `td_tests` | `td_core` + GoogleTest |

This separation keeps all gameplay rules unit-testable without a graphics context.

### Engineering highlights (interview talking points)
- **Logic/presentation split** — the entire rule set lives in a raylib-free static
  library, so 48 tests run headless with zero graphics dependencies.
- **Data-driven design** — towers, enemies, waves, and maps are all JSON; balancing
  is a content change, not a code change.
- **Immediate-mode UI toolkit** (`Widgets.hpp`) — reusable button/toggle/slider/
  selector primitives compose every menu screen.
- **Screen state machine** (`Menu`) drives Main → Level Select → Leaderboard →
  Settings → Accessibility.
- **Theme system** (`Theme::fromSettings`) centralises every colour + accessibility
  flag; the renderer and widgets resolve all visuals through it.
- **Accessibility as a first-class concern** — colour-blind-safe palettes plus
  redundant (shape/letter) encoding, following WCAG guidance not to rely on colour.
- **Telemetry** — per-run `GameStats` aggregation surfaced on the end screen.
- **RAII** resource ownership, `std::optional`/exceptions for fallible loads,
  `std::filesystem` for save paths, smart pointers for lifetime.

## Prerequisites

- [MSYS2](https://www.msys2.org/) with UCRT64 toolchain  
  ```
  pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
  ```
- git (for CMake FetchContent to pull raylib, nlohmann/json, GoogleTest)

All game libraries are fetched automatically at configure time — no manual installs needed.

## Build

From an MSYS2 UCRT64 shell (or with `C:\msys64\ucrt64\bin` on PATH):

```bash
cmake -G Ninja -B build -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
cmake --build build --parallel
```

## Run

```bash
./build/td.exe
```

Assets are automatically copied next to the binary by CMake.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

## Controls

| Key / Mouse | Action |
|-------------|--------|
| `1` – `4` | Select tower type |
| Left click (empty tile) | Place selected tower |
| Left click (tower) | Upgrade tower |
| Right click (tower) | Sell tower |
| `P` / `Esc` | Pause / resume |
| `Space` | Toggle 2× speed |
| `R` | Restart level |
| `N` | Next level (on win screen) |
| `M` | Return to menu |

The Main Menu (mouse-driven) provides Play, Leaderboard, Settings, and Accessibility screens.

## Project Structure

```
C++ Game/
├── CMakeLists.txt
├── README.md
├── assets/
│   ├── config/{towers.json, enemies.json}
│   ├── maps/{level1.json, level2.json, level3.json}
│   └── sounds/          # optional — game runs silently without them
├── include/td/
│   ├── core/            # Vec2, Map, Enemy, Tower, Projectile,
│   │                    # CollisionSystem, WaveManager, Economy, World,
│   │                    # ConfigLoader, SaveSystem
│   └── app/             # ResourceManager, Renderer, InputHandler,
│                        # AudioManager, Game
├── src/
│   ├── core/
│   ├── app/
│   └── main.cpp
└── tests/               # 39 GoogleTest cases (no raylib dependency)
```

## Technology

- **C++20** — concepts, `std::optional`, `std::filesystem`, smart pointers, STL
- **CMake 3.20+** — FetchContent, CTest, Ninja
- **raylib 5.0** — window, 2D drawing, input, audio
- **nlohmann/json 3.11** — map and config loading
- **GoogleTest 1.14** — unit tests for all pure-logic modules

## CV Description

> Developed a modular C++ 2D tower defence game using C++20, CMake, raylib, and GoogleTest.
> Implemented a game loop, enemy wave system with difficulty scaling, tower targeting strategies,
> projectile collision, upgrades, JSON-driven map and config loading, and save/load persistence.
> Architecture separates gameplay logic from rendering into a raylib-free static library backed
> by 48 unit tests. Added difficulty modes, a leaderboard, persisted settings, and a
> first-class accessibility suite (colour-blind-safe palettes, high contrast, UI scaling).
