---
title: "Build one"
description: "Could the Starling-16 be built? The chips, the parts that are missing, an FPGA version, and what nobody has tried yet."
parent: "Hardware reference"
nav_order: 6
---

# Could You Build a Starling-16?

In theory, yes. Every chip in it was made and is well known, and each one exists as a design for FPGAs. **Nobody has put them together yet**, so this page is a starting point and not a set of building instructions.

What it has to do is in the [hardware specification](specification.md). There are two ways to get there.

## With an FPGA

An FPGA is a chip that can be made to work as other chips. This is the realistic way, since the originals are hard to get new.

| Part | A design exists in |
| --- | --- |
| Both HuC6270, HuC6202, HuC6260 and the sound of the HuC6280 | [PCEGT_TangNano](https://github.com/dsayphen/PCEGT_TangNano), a SuperGrafx on the Tang Nano 20K |
| 68000 | [fx68k](https://github.com/ijor/fx68k) |
| Pads, microSD and HDMI | PCEGT_TangNano, too |

The Sipeed Tang Nano 20K is a small board with 20,736 logic cells, 8 MB of memory, HDMI and microSD.

| | On the Tang Nano 20K |
| --- | --- |
| The SuperGrafx alone | 69% of the logic, and 43 of 46 memory blocks |
| Starling-16, estimated | 83% of the logic. The 68000 takes the place of the processor in the HuC6280 |

So it might fit, but **that is an estimate**. The memory blocks are the tightest part. A bigger board removes the doubt.

These designs have the GPL license, and this repository has not. An FPGA version belongs in a repository of its own.

## With Real Chips

The bus was made with this in mind, but it is harder:

- **The sound generator is inside the HuC6280**, together with a processor. A board needs a whole HuC6280 whose processor passes on what the 68000 writes, or something that takes the place of the generator
- **The video chips** come from a PC Engine SuperGrafx, which is rare. The HuC6270 has a mode for a bus of 16 bits, which the 68000 needs
- **The 68000** has to be one for at least 12 MHz
- **The levels** are those of 5 volts. New memory and cartridges often have 3.3

Besides the chips, a board needs this logic. It fits in one small programmable chip:

| Logic | What it does |
| --- | --- |
| Clock | Divides 21.477 MHz by 2 for the processor and by 6 for the sound |
| Addresses | Chooses ROM, chips or RAM from A23 and A22, and a chip from the lower bits |
| Waiting | Answers an access after four clocks, or when the HuC6270 is ready |
| Interrupts | Gives level 6 and 4, and asks for autovectors |
| Pads | Reads two SNES pads once in every frame, and turns the bits around: a pad says 0 for a held button, and the console says 1 |
| Pages | Keeps the page of the ROM, and takes over the new one at `RESET` |

## How to Begin

1. **Try whether it fits.** Put the 68000 and the video chips in one FPGA project, and see if it fits and is fast enough. Everything else depends on this
2. **Show one color.** A ROM of a few instructions that writes to the HuC6260 tests the processor, the bus and the picture
3. **Run the [first game](../make/first-game.md)**, made into a ROM with `starling build`
4. **Compare with an emulator.** The same ROM has to do the same thing on both. Where they differ, the specification needs a better answer

If you try it, please [tell how it goes](https://github.com/Oliodh/Starling/issues), also if it does not work. The plans for the hardware are there, too.
