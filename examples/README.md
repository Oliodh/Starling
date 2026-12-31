# Games

| File | |
| --- | --- |
| [`hello.s16`](hello.s16), [`stars.s16`](stars.s16) | The programs of [Your first game](../docs/src/guides/starling-16-first-game.md) |
| [`platform.s16`](platform.s16) | *Moss Cave*, the game of [A complete game](../docs/src/guides/complete-game.md) |
| [`built-in/menu.s16`](built-in/menu.s16) | The menu that the console shows without a cartridge |
| [`built-in/blaster.s16`](built-in/blaster.s16) | *Star Blaster* |
| [`built-in/bricks.s16`](built-in/bricks.s16) | *Brick Bounce* |
| [`built-in/jump.s16`](built-in/jump.s16) | *Pip's Big Jump* |
| [`built-in/torque.s16`](built-in/torque.s16) | *Night Torque* |

**These are the originals. Change the games here.** Hemulator has the built-in ones compiled into it, from copies of a certain commit. To let it have a new version, push the change here first. Then, in [Hemulator](https://github.com/Hexagon/hemulator):

```bash
python3 .github/scripts/starling_games.py update
```

```bash
cargo test -p emu_starling
```

The same script takes over `hello.s16`, `stars.s16` and the programs in the [language reference](../docs/src/guides/starling-16-lua.md), since the tests of Hemulator run them.

`tools/check_docs.py --build` compiles all of the games, if you have the program [`starling`](../docs/src/guides/c.md).
