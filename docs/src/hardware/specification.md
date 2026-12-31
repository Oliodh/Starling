---
title: "Hardware specification"
description: "The Starling-16 for programmers, emulator authors and builders: chips, clocks, memory map, interrupts, cartridge and saves."
parent: "Hardware reference"
nav_order: 1
aliases: [/guides/starling-16-machine/]
---

# Starling-16 Hardware Specification

What the console is, whatever runs it. It is for those who program the chips directly, write an emulator, or want to [build one](building.md). A game in [Lua](../make/lua.md) needs none of this.

> **Not locked yet.** The specification can still change. [What may be added](https://github.com/Oliodh/Starling/issues) is discussed in the issues.

## The Chips

| Part | What |
| --- | --- |
| Processor | 68000 at 10.74 MHz ([reference](68000.md)) |
| RAM | 256 KB |
| Video | Two HuC6270 with 64 KB each ([reference](huc6270.md)), a HuC6202 that puts their pictures over each other, and a HuC6260 with 512 colors |
| Sound | The sound generator of the HuC6280, revision A: six voices, two with noise ([reference](huc6280.md)) |
| Saves | EEPROM with 8 KB, as the 24C65 ([reference](storage-chips.md)) |
| Cartridge | ROM of up to 4 MB |
| Pads | Two, with the buttons of the SNES pad |

## Clocks

Everything comes from one master clock of 236.25 / 11 = 21.477 MHz.

| Part | Master clocks | Frequency |
| --- | --- | --- |
| 68000 | 2 | 10.739 MHz |
| Sound generator | 6 | 3.580 MHz |
| One line of the picture | 1,365 | 15.73 kHz |
| One frame | 262 or 263 lines, as set in the HuC6260 | About 60 Hz |

The processor has 682.5 clocks in a line and about 179,000 in a frame.

## Memory Map

The bus has 24 address bits and 16 data bits, with the high byte first. The two highest address bits choose the area:

| A23-A22 | Address | Area |
| --- | --- | --- |
| 00 | `$000000`-`$3FFFFF` | ROM |
| 01 | `$400000`-`$7FFFFF` | Unused. Reads as `$FFFF` |
| 10 | `$800000`-`$BFFFFF` | Chips |
| 11 | `$C00000`-`$FFFFFF` | RAM, 256 KB that repeat. Programs use `$FC0000`-`$FFFFFF` |

Addresses after the end of the ROM read as `$FFFF` too.

### Chips

| Address | |
| --- | --- |
| `$800000`, `$800002` | First HuC6270: register number and status, data |
| `$800010`, `$800012` | Second HuC6270 |
| `$800021`-`$80002D` | HuC6202, a register on every odd address |
| `$800041`-`$80004B` | HuC6260, the same way |
| `$800061`-`$800073` | Sound generator, the same way |
| `$800080`, `$800082` | Pads, 16 bits each |
| `$800091` | EEPROM: bit 0 is the data line and bit 1 the clock |
| `$8000C1` | Page of 256 KB where the ROM starts after the instruction `RESET` |
| `$800100`-`$8001FF` | Data of the first HuC6270 again, for `MOVEM` |
| `$800200`-`$8002FF` | Data of the second HuC6270 again |

The HuC6270 is on all 16 data lines. The other chips have 8 bits and are on the lower half of the bus, so they are at odd addresses. Writes to an even byte address do not reach them. Other addresses in this area are reserved.

### Time

An access takes four clocks of the processor, everywhere. Only the HuC6270 can make it longer: the processor waits until the chip is ready.

## Interrupts

| Level | From | Vector |
| --- | --- | --- |
| 6 | First HuC6270 | Autovector, `$78` |
| 4 | Second HuC6270 | Autovector, `$70` |

Nothing else interrupts. A HuC6270 interrupts for what its control register allows, such as the end of the picture or a line. Reading its status ends the interrupt.

## Pads

A bit is 1 while its button is held. The console reads both pads once in every frame, so the value does not change in the middle of one.

| Bit | 15 | 14 | 13 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3-0 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Button | B | Y | Select | Start | Up | Down | Left | Right | A | X | L | R | 0 |

## Saves

The EEPROM is on two lines, as on an I2C bus. Write 1 to let a line go high and 0 to pull it low. Read bit 0 of `$800091` with the data line high to see what the chip answers. Both lines are high when the console is turned on. The program moves every bit itself.

## Cartridge

| Address | |
| --- | --- |
| `$000000` | Vectors of the 68000: the first stack pointer and the first address of the program, then the exceptions |
| `$000100` | `STARLING`, eight letters |
| `$000110` | Title, up to 32 letters, with a 0 after a shorter one |

That is all that a ROM needs. A program that does not use the [library](../make/c.md#what-the-library-uses) has the whole machine for itself.

### Pages

A ROM can hold several programs, each starting on a page of 256 KB. A menu that starts them works like this:

1. Write the number of the page, 0 to 15, to `$8000C1`.
2. Execute `RESET`, from RAM, since the ROM changes places.
3. Address `$000000` is now the start of that page. Load the stack pointer from it, and jump to the address at `$000004`.

`RESET` also resets the HuC6202 and both HuC6270, and silences the sound generator. It does not change the RAM, the colors or the processor.

## What a Program Shows

The usual picture has 256 x 224 dots, which is what the library sets up. The size comes from registers in the video chips, so a program can choose another one: the [PC](../use/programs/8088-pc.md) does so for its text with 80 columns.

- Each HuC6270 has a background of tiles that scrolls, and 64 sprites of up to 32 x 64 dots, with 16 on a line. Two chips make 128 sprites, and 32 on a line
- The HuC6202 decides which chip is in front
- The HuC6260 has 256 colors for backgrounds and 256 for sprites, out of 512
