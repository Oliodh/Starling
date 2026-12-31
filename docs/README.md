# Documentation

The pages are in [`src`](src), and the site is made of them by [ombryt](https://ombryt.56k.guru). **This is the original**: Hemulator only has a short page that links here. A push to `main` publishes the site.

To see the site here:

```bash
pip install ombryt
cp -r roms docs/src/roms
ombryt serve docs
```

`tools/check_docs.py` checks that the code in the guides is the same as in `examples`. With `--build` it also compiles every program in the documentation, which needs the program [`starling`](src/guides/c.md).

[`library`](library) is the source of what `spr`, `print`, `music` and the others do.

## Where It Comes From

The console, its games, its first guides, `library` and `../c-kit` began in [Hexagon/hemulator](https://github.com/Hexagon/hemulator), under the MIT license: see [LICENSE](LICENSE). The guides were moved here on 30 December 2026, and the games the day after.

`src/references` is about the emulated chips in Hemulator, which other consoles use too. Those pages are copies from commit `3dd9ca9` with other titles and links, and the originals may be newer. `library` and `../c-kit` belong to the compiler, which is in Hemulator, so their originals are there. The kit is what `starling new` makes.
