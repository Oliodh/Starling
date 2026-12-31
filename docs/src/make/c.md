---
title: "Games in C"
description: "Games for the Starling-16 in C: the project, the program starling, differences from Lua, and what the library uses."
parent: "Make games"
nav_order: 5
---

# Games in C

C is for games that need more speed than [Lua](lua.md) gives them.

## Start a Project

You need GCC for the 68000, such as `m68k-elf-gcc`, `make` and the [program `starling`](#the-program-starling).

1. `starling new mygame` makes a folder with a small game.
2. `make` in that folder makes `game.rom`.
3. Rename it to `game.s16` and open it in Hemulator.

> This part is new, and the project has not been tried with every version of GCC. Please [report](https://github.com/Hexagon/hemulator/issues) what does not work.

The repository has the same project, ready to build: [`c-kit`](https://github.com/Oliodh/Starling/blob/main/c-kit). With the GCC of Debian and Ubuntu:

```
cd c-kit
make CROSS=m68k-linux-gnu-
```

## Differences from Lua

The functions are the same as in [Lua](lua.md), with these differences:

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

## Beware of Odd Addresses

The 68000 stops when a 16-bit word is at an odd address. We saw GCC 13 join two byte writes into such a word, even with `-mstrict-align`. If you put words together from bytes, make the bytes `volatile`.

## The Program `starling`

It is made from the source of Hemulator, with [Rust](https://rust-lang.org): `cargo install --path crates/systems/starling`.

| Command | |
| --- | --- |
| `starling build game.s16 game.rom` | Make a ROM of a game in Lua |
| `starling new folder` | Make a project for a game in C |
| `starling art art.s16 art.s` | Make assembly of pictures, maps and tunes |

Hemulator opens ROMs if their name ends with `.s16`, too.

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

The addresses of the chips are in the [memory map](../hardware/specification.md#memory-map).
