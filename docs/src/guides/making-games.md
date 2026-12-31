---
title: "Recipes and pitfalls"
description: "Tested recipes for Starling-16 games, common pitfalls, and what to do when a game is slow."
parent: "Make games"
nav_order: 3
---
# Recipes and Pitfalls

A short overview with recipes and the pitfalls we ran into. The full references are the [language](starling-16-lua.md) and the [hardware](../specification.md). New to this? Do [your first game](starling-16-first-game.md) and [a complete game](complete-game.md) first.

## Quick start

1. Copy [`template/game.s16`](https://github.com/Oliodh/Starling/blob/main/template/game.s16) and give it a name.
2. Open it in Hemulator with Ctrl+O, or drop it on the window.
3. Change something, save, and open it again. Mistakes are shown on the screen with their line.

No other tools are needed. To make a ROM: `starling build game.s16 game.rom`.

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

## Recipes

### Jumping and gravity

```lua
-- title: Jump
local x, y, fall = 120, 180, 0

function update()
  if btn("left") then x -= 1.5 end
  if btn("right") then x += 1.5 end
  if btnp("a") and y == 180 then
    fall = -4
    sfx("jump")
  end
  fall += 0.2
  y = min(y + fall, 180)
  if y == 180 then fall = 0 end
end

function draw()
  spr(1, x, y)
end

@sprite 1
bbbb
bbbb
```

### Walls from a map

```lua
-- title: Walls
local x, y = 32, 32

function is_wall(px, py)
  return mget(px // 16, py // 16) == 1
end

function is_free(px, py)
  return not (is_wall(px, py) or is_wall(px + 15, py)
    or is_wall(px, py + 15) or is_wall(px + 15, py + 15))
end

function update()
  local new_x, new_y = x, y
  if btn("left") then new_x -= 1 end
  if btn("right") then new_x += 1 end
  if btn("up") then new_y -= 1 end
  if btn("down") then new_y += 1 end
  -- One direction at a time, so that you slide along a wall
  if is_free(new_x, y) then x = new_x end
  if is_free(x, new_y) then y = new_y end
end

function draw()
  camera(x - 120, y - 104)
  map()
  spr(2, x, y)
end

@tile # 1

@map room
####################
#..................#
#....####..........#
#..................#
#..........####....#
#..................#
####################

@sprite 1
6666666666666666
6555555555555556
6555555555555556
6666666666666666

@sprite 2
aaaaaaaaaaaaaaaa
aaaaaaaaaaaaaaaa
```

### Many enemies or shots

```lua
-- title: Shots
local shots = {}
local x = 120

function update()
  if btn("left") then x -= 2 end
  if btn("right") then x += 2 end
  if btnp("a") then
    add(shots, {x = x, y = 200})
    sfx("shoot")
  end
  -- Backwards, since things are removed
  for i = #shots, 1, -1 do
    shots[i].y -= 4
    if shots[i].y < 0 then remove(shots, i) end
  end
end

function draw()
  spr(1, x, 200)
  for _, shot in ipairs(shots) do spr(2, shot.x, shot.y) end
end

@sprite 1
...cc...
..cccc..
cccccccc

@sprite 2
aa
aa
```

### Animation

```lua
-- title: Animation
function draw()
  -- Pictures 1 and 2 in turns, 8 frames each
  spr(1 + frame() // 8 % 2, 120, 100)
end

@sprite 1
88..
..88

@sprite 2
..88
88..
```

### Music and a best score

```lua
-- title: Music and saves
local best = load(0) or 0

function init()
  music(0, theme, 8, "triangle", 0.5)
  print("Best: " .. best, 8, 8)
end

function update()
  if btnp("a") then
    best += 1
    save(0, best)
    print("Best: " .. best .. " ", 8, 8, 7, 1, 1)
  end
end

@tune theme
C4 E4 G4 E4 F4 A4 C5 -
G4 B4 D5 B4 C5 - - .
```

## Pitfalls

- **A changing number needs a background color**: `print(score, 8, 8, 7, 1, 1)`. Otherwise the old digits stay visible.
- **There are no bit operations** for games. Use `// 2`, `* 2` and `% 2`: powers of two are fast. For AND, OR and XOR, make a table, as in [`chip8/src/emulator.s16`](https://github.com/Oliodh/Starling/blob/main/chip8/src/emulator.s16).
- **The map stays when `map` is not called.** To hide it, on a title screen for example, use `loadmap` with an empty map and show that one.
- **`frame()` counts updates**, not frames of the screen. If a game is too slow, it does not show that.
- **A program cannot read files.** Data can be put in a `@map` and read with `mget`. That is how the CHIP-8 games are stored.
- **A variable keeps its type.** A number cannot become a text later.
- **Functions cannot be values or be inside others.** Use `if` or `elseif` to choose.
- **`image` works in cells of 8 x 8 dots** and replaces everything there. Small images are a fast way to change parts of the screen.
- **Start and Select together** go back to the menu of the console.
- **Only save when something changes**, not in every frame.

## If it is slow

- Copy global variables to `local` ones before long loops.
- Multiply by `0.1` instead of dividing by 10.
- Do not use `rectfill` on large parts of the screen in every frame.
- If Lua is not enough, use C, or 68000 assembly. See [`c-kit`](https://github.com/Oliodh/Starling/blob/main/c-kit).

The [language reference](starling-16-lua.md#if-a-game-is-slow) has the clocks of the common operations.

## Games in C

[`c-kit`](https://github.com/Oliodh/Starling/blob/main/c-kit) is a complete small project. You need `make`, GCC for the 68000 and the program `starling`:

```
cd c-kit
make CROSS=m68k-linux-gnu-
```

Rename `game.rom` to `game.s16` and open it in Hemulator.

**Beware of odd addresses.** The 68000 stops when a 16-bit word is at an odd address. We saw GCC 13 join two byte writes into such a word, even with `-mstrict-align`. If you put words together from bytes, make the bytes `volatile`.

## Learn from finished games

| File | What to look at |
| --- | --- |
| [`examples/hello.s16`](https://github.com/Oliodh/Starling/blob/main/examples/hello.s16) | The smallest game |
| [`examples/stars.s16`](https://github.com/Oliodh/Starling/blob/main/examples/stars.s16) | Points, time and music |
| [`examples/platform.s16`](https://github.com/Oliodh/Starling/blob/main/examples/platform.s16) | The platform game of [the guide](complete-game.md) |
| [`examples/built-in/bricks.s16`](https://github.com/Oliodh/Starling/blob/main/examples/built-in/bricks.s16) | A short complete game |
| [`examples/built-in/blaster.s16`](https://github.com/Oliodh/Starling/blob/main/examples/built-in/blaster.s16) | A shooter |
| [`examples/built-in/jump.s16`](https://github.com/Oliodh/Starling/blob/main/examples/built-in/jump.s16) | A platform game |
| [`examples/built-in/torque.s16`](https://github.com/Oliodh/Starling/blob/main/examples/built-in/torque.s16) | A motorcycle game with scrolling levels |
| [`library/`](https://github.com/Oliodh/Starling/blob/main/docs/library) | How `spr`, `print` and the others work inside |
