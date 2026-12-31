---
title: "Make games"
description: "How to make games and programs for the Starling-16, in Lua or C: an overview, and where to find the rest."
has_children: true
nav_order: 4
aliases: [/guides/]
---

# Make Games and Programs

A game for the Starling-16 is one text file. All you need is a text editor, and [Hemulator](../use/index.md) to run it.

| Page | What for |
| --- | --- |
| **[Your first game](first-game.md)** | Start here: step by step |
| **[A complete game](complete-game.md)** | The next step: a platform game with levels, enemies and saves |
| **[Recipes and pitfalls](recipes.md)** | Pieces to copy, and what often goes wrong |
| **[Language reference](lua.md)** | Every function, with examples, and the error messages |
| **[Games in C](c.md)** | When Lua is not enough, and how to make ROMs |
| **[Compiler and code](compiler.md)** | How it works inside, for those who want to change it |

## Quick start

1. Copy [`template/game.s16`](https://github.com/Oliodh/Starling/blob/main/template/game.s16) and give it a name.
2. Open it in Hemulator with Ctrl+O, or drop it on the window.
3. Change something, save, and open it again. Mistakes are shown on the screen with their line.

No other tools are needed. To make a ROM, use the [program `starling`](c.md#the-program-starling).

## The machine at a glance

| | |
| --- | --- |
| Screen | 256 x 224 dots, 60 frames a second |
| Colors | 16 rows of 16, out of 512. Color 0 is see-through |
| Sprites | 16 x 16 up to 32 x 64 dots, 128 on the screen, about 16 beside each other |
| Pictures | 219 of 16 x 16 dots |
| Map | Up to 128 x 64 pictures, scrolls in all directions |
| Sound | 6 voices. Only voices 4 and 5 have noise |
| Processor | 68000 at 10.74 MHz, about 179,000 clocks a frame |
| Memory | 256 KB of RAM. A Lua game has 192 KB for program, pictures and images |
| Saves | 1024 numbers |
| Pads | 2, with the buttons of the SNES pad |

More in the [hardware specification](../hardware/specification.md).

## What a file looks like

```lua
-- title: Skeleton
x = 0

function init()    -- once, at the start
  cls(1)
end

function update()  -- 60 times a second: buttons and rules
  if btn("right") then x += 1 end
end

function draw()    -- after every update: sprites and map
  spr(1, x, 100)
end

@sprite 1
88
88
```

After the program come the parts: `@sprite`, `@palette`, `@image`, `@layer`, `@tile`, `@map`, `@tune` and `@wave`.

**The most important rule:** drawings (`print`, `rectfill`, `line`, `image`) stay until something covers them, so draw them only when they change. Sprites do not stay, so show them in every `draw`. Call `map` there too, since that is what scrolls it.

## Learn from finished games

| File | What to look at |
| --- | --- |
| [`examples/hello.s16`](https://github.com/Oliodh/Starling/blob/main/examples/hello.s16) | The smallest game |
| [`examples/stars.s16`](https://github.com/Oliodh/Starling/blob/main/examples/stars.s16) | Points, time and music |
| [`examples/platform.s16`](https://github.com/Oliodh/Starling/blob/main/examples/platform.s16) | The platform game of [the guide](complete-game.md) |
| [`examples/games/bricks.s16`](https://github.com/Oliodh/Starling/blob/main/examples/games/bricks.s16) | A short complete game |
| [`examples/games/blaster.s16`](https://github.com/Oliodh/Starling/blob/main/examples/games/blaster.s16) | A shooter |
| [`examples/games/jump.s16`](https://github.com/Oliodh/Starling/blob/main/examples/games/jump.s16) | A platform game |
| [`examples/games/torque.s16`](https://github.com/Oliodh/Starling/blob/main/examples/games/torque.s16) | A motorcycle game with scrolling levels |
| [`library/`](https://github.com/Oliodh/Starling/blob/main/docs/library) | How `spr`, `print` and the others work inside |
