---
title: "CHIP-8 emulator"
description: "A CHIP-8 emulator that runs inside the Starling-16, and how to add your own games."
parent: "Programs"
nav_order: 1
aliases: [/programs/chip-8/]
---

# CHIP-8 Emulator

A CHIP-8 emulator that runs *inside* the Starling-16, written in Starling-16 Lua.

## Run it

![Chicken](/img/chip8-chicken.png)

Download <a href="/roms/chip8.s16" download>chip8.s16</a> and open it in Hemulator, with **Ctrl+O** or by dropping it on the window. It has two programs:

- **Chicken**: catch the corn with the hen. Move with left and right.
- **Opcode test**: shows `OK`, or the number of the first test that fails.

| Button | |
| --- | --- |
| Start | Back to the menu |
| Select | Restart |
| L + R | Pause |

## Add your own games

1. Put `.ch8` files in `chip8/roms/`.
2. In the folder `chip8`, run `python tools/build.py`. It only needs Python 3.
3. Open the new `../roms/chip8.s16`.

Settings for each game are in `chip8/roms/games.json`. All are optional:

```json
{
  "pong.ch8": {
    "title": "Pong",
    "speed": 10,
    "vip": false,
    "keys": {"up": "1", "down": "4", "p2up": "C", "p2down": "D"}
  }
}
```

- `speed`: instructions per frame, at 60 frames a second. 10 is normal.
- `vip`: `true` for old games that expect `8XY6`/`8XYE` to read VY, `FX55`/`FX65` to move I, and `8XY1` to `8XY3` to clear VF.
- `keys`: the CHIP-8 key (0 to F) of each button.

| Player 1 | up | down | left | right | a | b | x | y | l | r |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Key | 5 | 8 | 7 | 9 | 6 | 4 | 1 | 2 | 3 | A |

| Player 2 | p2up | p2down | p2left | p2right | p2a | p2b |
| --- | --- | --- | --- | --- | --- | --- |
| Key | C | D | B | E | F | 0 |

## Write a CHIP-8 game

`roms/chicken.asm` is an example. Make a ROM of it with:

```
python tools/asm.py roms/chicken.asm roms/chicken.ch8
```

## How it works

- Programs for the Starling-16 cannot read files, so each ROM becomes a **map** in which the pictures 1 to 15 are the hexadecimal digits 1 to F. `mget` reads them back.
- The language has no bit operations, so AND, OR and XOR use a table with 256 values.
- 2 x 2 CHIP-8 dots are one cell of 8 x 8 dots. There are only 16 different cells, and only those that changed are drawn.

## Limitations

- Only plain CHIP-8 (64 x 32), not SUPER-CHIP or XO-CHIP.
- Programs that draw large sprites all the time run too slowly.
- `FX0A` reacts when a key is pressed, not when it is released.
