---
title: "Make games"
description: "The guide to making games for the Starling-16, from the first moving picture to a finished game, in Lua or C."
has_children: true
nav_order: 3
---

# Make Games

A game for the Starling-16 is one text file. You need a text editor, and [Hemulator](https://hemulator.56k.guru/download/) to run it. Read these in order if you are new:

1. **[Your first game](starling-16-first-game.md)**: something that moves, then stars to catch, points and music. About half an hour
2. **[A complete game](complete-game.md)**: a platform game with scrolling levels, enemies, lives and a saved best score, and how to plan, test and share a game of your own
3. **[Recipes and pitfalls](making-games.md)**: small pieces to copy, and what often goes wrong

To look things up:

- **[Language reference](starling-16-lua.md)**: every function, with examples, and what each error message means
- **[Games in C](c.md)**: when Lua is not fast enough
- **[Hardware specification](../specification.md)**: chips, memory map and timing

In the repository there are a [template](https://github.com/Oliodh/Starling/blob/main/template/game.s16), [examples](https://github.com/Oliodh/Starling/tree/main/examples) with the source of the built-in games, and a [project for C](https://github.com/Oliodh/Starling/tree/main/c-kit).
