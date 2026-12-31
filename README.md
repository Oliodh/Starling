# Starling

The home of the Starling-16, a made-up 16-bit console that runs in [Hemulator](https://github.com/Hexagon/hemulator): its games, programs, guides and hardware specification.

![Three games for the console: a platform game, a space shooter and a motorcycle game](docs/src/img/games.png)

**Everything about the console is on [starling.56k.guru](https://starling.56k.guru)**: how to use it, games to download, how to make your own, and how the hardware works. This page is about the repository.

## What Is Where

| Folder | |
| --- | --- |
| [`examples/`](examples) | The small games of the guides, and the finished ones in [`games/`](examples/games) |
| [`template/`](template) | A start for a game of your own, in Lua |
| [`c-kit/`](c-kit) | The same for C |
| [`chip8/`](chip8) | Source of the CHIP-8 emulator |
| [`8088/`](8088) | Source of the PC that runs MS-DOS 2.0 |
| [`roms/`](roms) | Both of them, built and ready to open |
| [`docs/`](docs) | Source of the site, and of the library that every game uses |

The emulator itself and the compiler are in [Hemulator's repository](https://github.com/Hexagon/hemulator/tree/main/crates/systems/starling).

## Build

Games in Lua need no build: Hemulator opens the `.s16` file as it is. The rest:

| What | Command | Needs |
| --- | --- | --- |
| CHIP-8 emulator | `python3 chip8/tools/build.py` | Python 3 |
| PC with an 8088 | `make -C 8088` | `m68k-linux-gnu-gcc`, `nasm`, Python 3 |
| Game in C | `make -C c-kit CROSS=m68k-linux-gnu-` | `m68k-linux-gnu-gcc`, the [program `starling`](docs/src/make/c.md#the-program-starling) |
| The site | See [`docs/`](docs) | `ombryt` |

The first two write to `roms/`. Those files are in the repository and the site offers them for download, so commit them together with the source.

## Contribute

Ideas, mistakes and games of your own are welcome in the [issues](https://github.com/Oliodh/Starling/issues) or as a pull request.

- **Games** in `examples/games/` are the originals, and the site gets its downloads from there
- **Guides**: if you change code in *Your first game* or *A complete game*, change the same game in `examples/` too
- **The site** is published from `main`

Problems with the emulator or the compiler belong in [Hemulator's issues](https://github.com/Hexagon/hemulator/issues).

## Licenses

What comes from Hemulator is under the MIT license in [`docs/LICENSE`](docs/LICENSE); [`docs/README.md`](docs/README.md) tells what that is. The files of MS-DOS are from Microsoft, under [their MIT license](8088/dos/microsoft/LICENSE).
