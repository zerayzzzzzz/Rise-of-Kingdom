# Rise of Kingdom

A 2D pixel-art, grid-based, turn-based strategy game for Windows x64, built with C++17 and SDL2. It was developed as a first complete game by **zeray**, with AI tools used as development assistance. The current release is **v1.0.0**. In-game text is available in **Simplified Chinese only**.

[简体中文](README.md) · [Download](#download) · [Features](#features) · [Build from source](#build-from-source)

## Download

The complete playable package includes images, audio, fonts, maps and save data. **Apart from the small application icon required to build the executable, those runtime assets are not stored in this source repository.** Download the full game from:

- itch.io: https://zerayzen.itch.io/rise-of-kingdom
- GitHub Releases: https://github.com/zerayzzzzzz/Rise-of-Kingdom/releases

Screenshots and a fuller introduction are available on the itch.io page. Unzip the package, keep its folder structure intact, and run `王国崛起.exe`. No installer is required. Do not move the executable away from its runtime folders: the game needs `GameBGM`, `GamePhotoRes`, `MenuPhotoRes`, `GameSound`, `TTFs`, `gamefiles` and the SDL2 DLLs next to it.

> Cloning this repository alone is not enough to play the game. The assets required by the full game are intentionally kept out of the source repository.

## Features

- **11 campaign levels** that introduce the economy, expansion, unit types and defensive play step by step.
- **Resources and population**: food, wood, stone, shells, civilians, production buildings and military buildings.
- **9 buildings**: main city, house, farm, wood workshop, quarry, fishery, barracks, arsenal and watchtower.
- **Several civilian, military and siege unit types**, with movement, work, garrison, attack and training states.
- **Multiple game modes and screens**: campaign levels, custom levels, skirmish, AI battles, loading saves, map editor and records.
- **Map editor** for creating custom maps that can be played in game.
- **Autosave and save loading** (support depends on the mode), game statistics and records.
- A 7-page in-game tutorial covering controls, interface, resources, terrain, buildings, units and rules.

## Controls

| Input | Action |
| --- | --- |
| Left mouse button | Select a unit/building, use interface buttons, or confirm a move/action |
| Right mouse drag | Pan the map |
| Mouse wheel | Zoom the map |
| `W` `A` `S` `D` | Pan the map |
| `Tab` | Toggle tile information and unit paths (depends on settings) |
| `1` `2` `3` | With nothing selected, switch selection mode: units only / buildings only / all |
| `1`–`4` | With a unit or building selected, run its contextual command; commands vary by unit type |
| `Q` | Clear the current selection |
| `R` | Automatically assign idle civilians to work |
| `F1` | Open or close the statistics panel |
| `Esc` | Open the pause menu or go back |
| `Enter` | Send a message from the chat input |

The in-game **Settings → Tutorial** section has the illustrated reference.

## Build from source

Requirements:

- Windows 10/11 x64
- Visual Studio 2022 with the Desktop development with C++ workload and a Windows 10/11 SDK (platform toolset `v143`)
- C++17
- SDL2 2.32.4, SDL2_image 2.8.8, SDL2_mixer 2.8.1 and SDL2_ttf 2.24.0
- [UniConv 2.1.1](https://github.com/hesphoros/UniConv)

Copy `Directory.Build.props.example` to `Directory.Build.props`, set `SDLDevRoot` to the folder containing the SDL2 and UniConv development packages, then open `王国崛起.sln` and build `Release | x64`.

See **[docs/BUILD.md](docs/BUILD.md)** for the expected dependency layout, command-line build and troubleshooting. The detailed documentation is currently written in Chinese.

## Repository layout

| Path | Purpose |
| --- | --- |
| `王国崛起.sln`, `王国崛起.vcxproj` | Visual Studio solution and project |
| `*.cpp`, `*.h` | Game source code (Chinese file names and identifiers are retained) |
| `王国崛起.rc`, `resource.h` | Windows resource script and resource IDs |
| `assets/icon.ico` | Application icon |
| `docs/BUILD.md` | Build, dependency and run instructions |
| `docs/ARCHITECTURE.md` | Module responsibilities, data flow and runtime folders |
| `CHANGELOG.md` | Release history |
| `THIRD_PARTY.md` | Third-party dependencies and asset-licensing notes |

## Source and assets

- The **source code** is licensed under the [MIT License](LICENSE), Copyright (c) 2026 zeray.
- **The build icon** `assets/icon.ico` is included only to generate the executable's icon. It remains copyrighted by zeray, is not covered by MIT, and should not be reused separately.
- **Apart from that build icon, game assets are not covered by MIT and are not part of this repository.** This includes runtime images, audio, fonts, level data and save data. Their rights remain with their respective authors or rights holders. UI text and comments that are already part of the published source remain under MIT.
- Downloading the full game does not grant permission to copy, modify, redistribute or commercially use its assets.
- The repository is maintained for learning, discussion and issue reports. Download the full game through itch.io or GitHub Releases.

## Feedback

Please use **GitHub Issues** for bugs, crashes, logic problems and feature suggestions. Include your Windows version, reproduction steps, a screenshot and, when possible, the save file. Comments on the itch.io page are also welcome.

If you want to contribute code, read [CONTRIBUTING.md](CONTRIBUTING.md) first. Do not upload assets you do not have the right to publish.

## Developer note

This is my first complete self-developed game. Due to the limits of my technical experience and the development schedule, the game still has rough edges, bugs and balance problems. Feedback and corrections are welcome.

AI tools were used during development. Thanks to everyone who played the game, reported issues or spent time reading the source.

## License

Source code: [MIT License](LICENSE). See [THIRD_PARTY.md](THIRD_PARTY.md) for the scope of the license and for notes on third-party dependencies and assets.
