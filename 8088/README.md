# PC with an 8088

A PC for the Starling-16 that runs MS-DOS 2.0. [How to use it, what works and how it is made](../docs/src/use/programs/8088-pc.md)

| Folder | |
| --- | --- |
| `src/` | 8088 interpreter, translator, and the PC with its BIOS |
| `console/` | Screen, keyboard for the pad, sound, and the start of the ROM |
| `bios/` | What programs see of the BIOS |
| `dos/` | Boot sector, `IO.SYS`, and files of MS-DOS 2.0 from Microsoft (MIT license) |
| `programs/` | What else is on the disk |
| `tools/` | Makes the disk |
| `tests/` | See the page above |

`make` builds `../roms/pc8088.s16`. It needs `m68k-linux-gnu-gcc`, `nasm` and Python 3.
