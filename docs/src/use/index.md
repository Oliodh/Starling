---
title: "Use the console"
description: "How to use the Starling-16 in Hemulator: install it, open a game or program, the controls, and saves."
has_children: true
nav_order: 3
---

# Use the Console

The Starling-16 runs in [Hemulator](https://hemulator.56k.guru), a free emulator for Windows and Linux. It needs no BIOS or other files.

- **[Games](games/index.md)**: four games to download, with their controls
- **[Programs](programs/index.md)**: a PC with MS-DOS, and a CHIP-8 emulator

## Install Hemulator

[Download Hemulator](https://hemulator.56k.guru/download/) and start it. That page tells which file is for your computer.

> The [games on this site](games/index.md) need a version of Hemulator that is newer than 0.0.51.

## Open a Game or Program

1. Download a `.s16` file, from [Games](games/index.md) or [Programs](programs/index.md).
2. Press **Ctrl+O** in Hemulator and choose the file, or drop it on the window.

The console has no games of its own: without a cartridge it only shows a start screen. To see it, choose **File** > **New Machine** > **Other** > **Starling-16**.

It makes no difference whether the file is a game in Lua or a ROM. If a game in Lua has a mistake, the console shows it with its line.

## Controls

These are the keys that Hemulator starts with. A gamepad works as soon as it is plugged in.

| Starling-16 | Player 1 | Player 2 | Gamepad, as on an Xbox pad |
| --- | --- | --- | --- |
| Arrows | Arrow keys | I, J, K, L | D-pad or left stick |
| A | Z | U | B (right) |
| B | X | O | A (bottom) |
| X | A | Y | Y (top) |
| Y | S | H | X (left) |
| L | Q | T | LB or LT |
| R | W | R | RB or RT |
| Start | Enter | P | Start |
| Select | Left Shift | Right Shift | Back |

To change them, choose **View** > **Input Configuration...**.

| Useful keys | |
| --- | --- |
| Ctrl+P | Pause, and go on |
| Ctrl+R | Reset |
| Tab, held | Run at 400% |
| Ctrl+F11 | Fullscreen |
| F4 | Screenshot |

All of them are in [Hemulator's manual](https://hemulator.56k.guru/user/controls/).

## Saves

- **Saves of a game**: a game can keep things such as a best score. Hemulator writes them to a file by itself.
- **Save states**: **Ctrl+1** to **Ctrl+5** save the whole console at this moment, and **Ctrl+Shift+1** to **Ctrl+Shift+5** go back to it. This works with every game and program.

Both belong to the exact file. If you change a game in a text editor, it starts without its old saves.
