---
title: "Home"
seo_title: "Starling-16: a Fictional 16-bit Console You Can Make Games for"
description: "The home of the Starling-16, a fictional 16-bit console made of real chips: specification, game development guide, games and programs."
nav_order: 1
---

<p align="center">
<img src="/img/icon.png" alt="" width="96" height="96">
</p>

# Starling

The Starling-16 is a 16-bit console that never existed. All of its chips did, so in theory it could be built. This is its home: what the console is, how it works, and how to make games for it.

![Three of the games built into the console: a platform game, a space shooter and a motorcycle game](/img/games.png)

**[The console](console.md)** | **[Make a game](guides/index.md)** | **[Hardware specification](specification.md)** | **[Build one](building.md)** | **[Get programs](programs/index.md)**

## The Console in Short

- 68000 processor at 10.74 MHz with 256 KB of RAM
- 256 x 224 dots and 512 colors, 60 frames a second
- 128 sprites, a map that scrolls, and drawings with depth
- Six voices
- Games in Lua or C

[Hemulator](https://hemulator.56k.guru), for Windows and Linux, is the first emulator that runs it.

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

Start with [your first game](guides/starling-16-first-game.md), go on to [a complete platform game](guides/complete-game.md), or copy the [template](https://github.com/Oliodh/Starling/blob/main/template/game.s16).

## Programs

| | |
| --- | --- |
| ![MS-DOS on the Starling-16](/img/pc-dos.png) | ![The chicken game in the CHIP-8 emulator](/img/chip8-chicken.png) |
| **[A PC with an 8088](programs/8088-pc.md)** that runs MS-DOS 2.0 | **[A CHIP-8 emulator](programs/chip-8.md)** with a chicken game |
