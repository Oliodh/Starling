# Documentation

The pages are in [`src`](src), and the site is made of them by [ombryt](https://ombryt.56k.guru), as that of Hemulator. Its parts:

| | |
| --- | --- |
| [`console.md`](src/console.md) | What the console is |
| [`use`](src/use) | How to use it in Hemulator, with `games` and `programs` |
| [`make`](src/make) | How to make games: guides, recipes, language, C, compiler |
| [`hardware`](src/hardware) | Specification, chips, and how to build one |

A page that moves gets its old address in `aliases`, so that links to it still work.

To see the site here, with the downloads that it links to:

```
pip install ombryt
cp -r roms docs/src/
cp examples/games/*.s16 docs/src/roms/
ombryt -C docs serve
```

[`library`](library) is the source of what `spr`, `print`, `music` and the others do.

`src/console.md`, `src/hardware`, most of `src/make`, `library`, `../examples` and `../c-kit` are from [Hexagon/hemulator](https://github.com/Hexagon/hemulator), commit `35e130c` (30 December 2026), with `jump.s16` from [#1388](https://github.com/Hexagon/hemulator/pull/1388), under the MIT license: see [LICENSE](LICENSE). Titles and links were changed. The originals of the chip references and the library may be newer. The games in `../examples/games` and the guides are no longer in Hemulator: this repository has the originals.
