---
title: "Home"
seo_title: "Starling: Games and Emulators for the Starling-16"
description: "Games, emulators and documentation for the Starling-16, a made-up 16-bit console."
nav_order: 1
---

<p align="center">
<img src="/img/icon.png" alt="" width="96" height="96">
</p>

# Starling

The home of the [Starling-16](console.md): a 16-bit console that never existed, made up for [Hemulator](https://hemulator.56k.guru) from real chips.

![Three games for the console: a platform game, a space shooter and a motorcycle game](/img/games.png)

| | |
| --- | --- |
| **[The console](console.md)** | What it is, and what it can do |
| **[Use the console](use/index.md)** | Start it in Hemulator, with [games](use/games/index.md) and [programs](use/programs/index.md) to download |
| **[Make games](make/index.md)** | From your [first game](make/first-game.md) to a [complete one](make/complete-game.md), and the [language reference](make/lua.md) |
| **[Hardware reference](hardware/index.md)** | The [specification](hardware/specification.md), the chips, and how one [could be built](hardware/building.md) |

## Programs

| | |
| --- | --- |
| ![MS-DOS on the Starling-16](/img/pc-dos.png) | ![The chicken game in the CHIP-8 emulator](/img/chip8-chicken.png) |
| **[A PC with an 8088](use/programs/8088-pc.md)** that runs MS-DOS 2.0 | **[A CHIP-8 emulator](use/programs/chip-8.md)** with a chicken game |

## Make Your Own

A game is one text file. All you need is Hemulator and a text editor:

```lua
-- title: Hello
local x = 120

function update()
  if btn("left") then x -= 2 end
  if btn("right") then x += 2 end
end

function draw()
  spr(1, x, 100)
end

@sprite 1
..aaaa..
.aaaaaa.
aa1aa1aa
aaaaaaaa
a1aaaa1a
aa1111aa
.aaaaaa.
..aaaa..
```

Start with [your first game](make/first-game.md), or copy the [template](https://github.com/Oliodh/Starling/blob/main/template/game.s16).
