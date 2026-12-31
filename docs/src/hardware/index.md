---
title: "Hardware reference"
description: "The hardware of the Starling-16: its specification, a reference for each chip, and whether it could be built."
has_children: true
nav_order: 5
aliases: [/references/]
---

# Hardware Reference

The console never existed, but all of its chips did. Hemulator emulates them as in the [PC Engine](https://github.com/Hexagon/hemulator/blob/main/docs/src/user/systems/pc-engine.md) and the [Mega Drive](https://github.com/Hexagon/hemulator/blob/main/docs/src/user/systems/mega-drive.md), so a game runs as it would on such a machine. Nobody has built one yet.

- **[Specification](specification.md)**: the chips, clocks, memory map, interrupts, pads, saves and cartridge
- **[Build one](building.md)**: could the console be made, and where to begin

What the library of Lua and C keeps in memory is in [Games in C](../make/c.md#what-the-library-uses).

## References for Each Chip

These pages are from [Hemulator](https://github.com/Hexagon/hemulator), under the [MIT license](https://github.com/Oliodh/Starling/blob/main/docs/LICENSE). They tell how that emulator does each chip, which also helps if you want to write another one or build the console.

- [68000](68000.md): the processor
- [HuC6270, HuC6260 and HuC6202](huc6270.md): video
- [HuC6280](huc6280.md): the sound generator is a part of this processor
- [Storage chips](storage-chips.md): the EEPROM for saves
