---
title: "The console"
description: "What the Starling-16 is: a fictional 16-bit console made of real chips, its built-in games, and the emulator that runs it."
nav_order: 2
---

# The Starling-16

The Starling-16 is a fictional console. Nobody sold it and nobody has built it, but it follows the rules of a real one: every part is a chip from the time of the 16-bit consoles, and games only get what those chips can do. That is why it [could be built](building.md), in theory.

## What It Has

- 68000 processor at 10.74 MHz with 256 KB of RAM
- 256 x 224 dots, 512 colors, 60 frames a second
- Two video chips of the PC Engine family, with 64 sprites each
- Six voices
- Two pads with the same buttons as that of the SNES
- Cartridges of up to 4 MB, with saves

Every detail is in the [hardware specification](specification.md).

## Built-in Games

Without a cartridge, the console shows a menu with four games. Start and Select together go back to it.

| Game | |
| --- | --- |
| *Star Blaster* | A space shooter |
| *Brick Bounce* | A ball, a paddle and bricks |
| *Pip's Big Jump* | A platform game |
| *Night Torque* | A motorcycle game with three scrolling levels |

Their [source](https://github.com/Oliodh/Starling/tree/main/examples/built-in) is in the repository.

## Emulators

| Emulator | Platforms | |
| --- | --- | --- |
| [Hemulator](https://hemulator.56k.guru) | Windows, Linux | The first emulator that runs the Starling-16. It also has the compiler for games in Lua |

In Hemulator, choose **File** > **New Machine** > **Other** > **Starling-16**, and start it without a cartridge for the built-in games. Files with the extension `.s16` open directly. They are either a game in Lua as plain text, or a ROM.

The console is not tied to Hemulator. The [specification](specification.md) is there for anyone who wants to write another emulator.

## Your Own Games

- **[Your first game](guides/starling-16-first-game.md)**, step by step
- **[A complete game](guides/complete-game.md)**, a platform game from plan to finished file
- **[Language reference](guides/starling-16-lua.md)**, everything in Lua
- **[Games in C](guides/c.md)**

## Known Limitations

- The built-in games forget their best results when the console is turned off. Only games on a cartridge have saves
- Nobody has built the console yet, so games have only run in an emulator
- Games for the Starling-16 of Hemulator 0.0.51 and earlier may need changes, since the language is stricter now
