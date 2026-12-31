---
title: "Games in C"
description: "Make Starling-16 games in C: the starling program, the project, the library and its memory."
parent: "Make games"
nav_order: 5
---

# Starling-16 Games in C

C gives you the whole console, and more speed than [Lua](starling-16-lua.md). If you have not made a game for it before, start with [the first game](starling-16-first-game.md) in Lua. The chips and the memory map are in the [hardware specification](../specification.md).

## The Program `starling`

It is made from the source of Hemulator, with [Rust](https://rust-lang.org): `cargo install --path crates/systems/starling`.

| Command | |
| --- | --- |
| `starling build game.s16 game.rom` | Make a ROM of a game in Lua |
| `starling new folder` | Make a project for a game in C |
| `starling art art.s16 art.s` | Make assembly of pictures, maps and tunes |

Hemulator opens ROMs if their name ends with `.s16`, too.

## A Project

You need GCC for the 68000, such as `m68k-elf-gcc`, and `make`.

1. `starling new mygame` makes a folder with a small game.
2. `make` in that folder makes `game.rom`.
3. Rename it to `game.s16` and open it in Hemulator.

> This part is new, and the project has not been tried with every version of GCC. Please [report](https://github.com/Hexagon/hemulator/issues) what does not work.

The functions are the same as in [Lua](starling-16-lua.md), with these differences:

| Lua | C |
| --- | --- |
| `spr(1, x, y)` | `spr(1, x, y, 0, 0, 0, 1, 1);` All values have to be given |
| `print("HI", 8, 8)` | `print("HI", 8, 8, 7, 1, NONE);` |
| `btn("left")` | `btn(LEFT, 1)` |
| `btn("a")` | `btn(BUTTON_A, 1)` |
| `sfx("coin")` | `sfx(SOUND_COIN, 5);` |
| `tone(0, "A4")` | `tone(0, 440, 10, SQUARE, FIXED(0.5));` |
| `image("hills")` | `image(&hills, 0, 0);` |
| `layer("trees", x, 80)` | `layer(&trees, x, 80, 0);` |
| `x = 1.5` | `fixed x = FIXED(1.5);` |
| `x * y` with fractions | `fixed_mul(x, y)` |
| `x / y` with fractions | `fixed_div(x, y)` |
| `flr(rnd(6))` | `rnd(FIXED(6)) >> 16` |

`fixed` is a number with 16 bits behind the point. Pictures, images, layers, maps and tunes are in `art.s16`, written as in Lua. A map, image, layer or tune has its name in C as well: `extern const char tune[];`, `extern const struct image hills;` and `extern const struct layer trees;`.

## What the Library Uses

A game in Lua, and one in C that uses the library, has this in memory:

| Address | |
| --- | --- |
| `$000200` | A jump to each function of the library |
| `$010000` | The game |
| `$FC0000`-`$FEF3FF` | Variables in C, tables and texts |
| `$FEF400`-`$FFDFFF` | The library, and the variables of a game in Lua |
| `$FFE000`-`$FFFFFF` | Stack |

The first HuC6270 shows the drawings and the last 64 sprites. The second one shows the map and the other sprites. After `behind`, the map is on the first one and the drawings on the second one. The chip with the drawings interrupts where a strip begins. If there are layers, they are its sprites, and the first one shows the other sprites, up to 64.
