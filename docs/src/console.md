---
title: "The console"
description: "What the Starling-16 is: a made-up 16-bit console built from real chips, what it can do, what runs on it, and its limits."
nav_order: 2
---

# The Starling-16

The Starling-16 is a 16-bit console that never existed. It was made up for the emulator [Hemulator](https://hemulator.56k.guru), from real chips of its time, and games only get what those chips can do. Nobody has built one yet, but in theory it [could be done](hardware/building.md).

![Three games for the console: a platform game, a space shooter and a motorcycle game](/img/games.png)

## What It Has

| | |
| --- | --- |
| Processor | 68000 at 10.74 MHz |
| Memory | 256 KB of RAM |
| Picture | 256 x 224 dots, 512 colors, 60 frames a second |
| Video chips | Two of the PC Engine family, with 64 sprites each |
| Sound | Six voices |
| Pads | Two, with the same buttons as that of the SNES |
| Cartridges | Up to 4 MB, with saves |

Every detail is in the [hardware specification](hardware/specification.md).

## What Runs on It

- Four [games](use/games/index.md) to download: *Pip's Big Jump*, *Night Torque*, *Star Blaster* and *Brick Bounce*
- [Programs](use/programs/index.md), such as a PC that runs MS-DOS 2.0
- Your own games, in [Lua](make/lua.md) or [C](make/c.md)

They are files with the extension `.s16`: either a game in Lua as plain text, or a ROM.

## Known Limitations

- Nobody has built the console yet, so games have only run in Hemulator
- The project for games in C has not been tried with every version of GCC
- Games for the Starling-16 of Hemulator 0.0.51 and earlier may need changes, since the language is stricter now

## Go On

- **[Use the console](use/index.md)**: start it in Hemulator, and play
- **[Make games](make/index.md)**: all you need is a text editor
