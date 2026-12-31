# starling

The home of the [Starling-16](docs/src/console.md), a fictional 16-bit console made of real chips: what it is, how it works, and games and programs for it. In theory, it [could be built](docs/src/building.md).

[Hemulator](https://github.com/Hexagon/hemulator) is the first emulator that runs it.

![MS-DOS 2.0 on the Starling-16](docs/src/img/pc-dos.png)

**Documentation: [starling.56k.guru](https://starling.56k.guru)**

**Want to make a game?** Copy [`template/game.s16`](template/game.s16) and read [the guide](docs/src/guides/index.md).

**Something missing or wrong in the console or its documentation?** [Open an issue](https://github.com/Oliodh/Starling/issues). Mistakes in the emulator itself belong to [Hemulator](https://github.com/Hexagon/hemulator/issues).

| Folder | What |
| --- | --- |
| [`roms/`](roms) | Finished programs, ready to open in Hemulator |
| [`template/`](template) | A start for your own game |
| [`examples/`](examples) | Example games, and the [built-in ones](examples/README.md) |
| [`docs/`](docs) | The site: guides, language reference and [hardware specification](docs/src/specification.md) |
| [`c-kit/`](c-kit) | A project for games in C |
| [`chip8/`](chip8) | A CHIP-8 emulator, ready to play |
| [`8088/`](8088) | A PC with an 8088 that runs MS-DOS 2.0 |
| [`tools/`](tools) | A check of the programs in the guides |
