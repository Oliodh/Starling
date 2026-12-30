---
title: "A complete game"
description: "Make a whole platform game for the Starling-16: plan, pictures, levels, jumping, enemies, lives, sound, saves, testing and sharing."
parent: "Make games"
nav_order: 2
---

# A Complete Game

This guide makes *Moss Cave*: a platform game with a title screen, two levels that scroll, gems, spikes, bugs to jump on, lives, music and a saved best score. After that you know all you need for a game of your own.

![Moss Cave: a hero on a ledge, with gems, spikes and a bug below](/img/moss-cave.png)

Do [your first game](starling-16-first-game.md) before this one. The finished game is [`examples/platform.s16`](https://github.com/Oliodh/Starling/blob/main/examples/platform.s16), about 440 lines with its pictures. Download it, open it in Hemulator and play it first. Then keep it open beside this page. **The pieces of code here are taken from it**, and do not run on their own.

## 1. Plan It

Write down the game in a few sentences before you program:

> Walk and jump through a cave. Take every gem, and the door opens. Bugs walk on the ledges: jump on them, or lose a life. Two levels.

Then decide what each thing is on the console. This choice matters more than any other:

| Layer | Good for | In this game |
| --- | --- | --- |
| **Map** | What stands still and fills the level | Walls, gems, spikes, the door |
| **Sprites** | What moves | The hero and the bugs |
| **Drawings** | Text and panels that change seldom | Points, the title |

Gems stand still, so they are in the map. Then a hundred gems cost no more than one, and only the few things that move are sprites.

Think about the limits early, too: 128 sprites on the screen and about 16 beside each other, 219 pictures of 16 x 16 dots, and 16 rows with 15 colors each. A small game that is finished is better than a big one that is not, so start with one level and one enemy.

## 2. Names for Numbers

The program begins with names, so that the rest can be read:

```lua
local TITLE, PLAYING, OVER = 1, 2, 3
-- Pictures in the map
local WALL, GEM, SPIKES, DOOR = 1, 2, 3, 4
-- Pictures of sprites. In the map they say where somebody starts.
local HERO, BUG = 5, 8
local WIDE, HIGH = 40, 14
local LEVELS = 2
```

After them come the variables that change: where the hero is, how many lives there are, and so on. `local` at the top of the file makes them faster than global ones when a function uses them often, and a misspelled name is found at once.

## 3. Screens

A game is always in one **state**: the title, playing, or over. A variable says which one, and `update` does what fits:

```lua
function update()
  if state == TITLE then
    if btnp("start") then
      level, lives, score = 1, 3, 0
      start_level()
    end
  elseif state == OVER then
    if btnp("start") then show_title() end
  else
    walk()
    jump_and_fall()
    move_bugs()
    if state == PLAYING then touch_map() end
  end
end
```

Each state has a function that begins it. It draws the text once, since drawings stay:

```lua
function show_title()
  state = TITLE
  loadmap("empty")
  cls(1)
  print("MOSS CAVE", 56, 56, 11, 2)
  print("Best: " .. best, 96, 96, 6)
  print("Press Start", 84, 136, 7)
  music(0, theme, 10, "triangle", 0.5)
end
```

- Use `btnp` for menus, not `btn`. Otherwise one press goes through several screens.
- `loadmap("empty")` takes a map with nothing in it. The last level would stay behind the title without it.
- To put text in the middle: a letter is 8 dots wide, and 16 in size 2. *MOSS CAVE* is 9 × 16 = 144 dots, so it begins at (256 - 144) / 2 = 56.

## 4. Draw the Levels

A level is text. Each letter is a place of 16 x 16 dots, so the screen shows 16 x 14 of them. This level is 40 wide, two and a half screens:

```
@tile # 1
@tile * 2
@tile ^ 3
@tile D 4
@tile H 5
@tile B 8

@map cave
########################################
#......................................#
#......................................#
#......................................#
#.................*....................#
#...............####...................#
#...........*.........*................#
#..........####......###...............#
#.....*..............................*.#
#....###........###................###.#
#...........B...................*......#
#........######................####....#
#.H...*.............^....B....^......D.#
########################################
```

`H` and `B` are where the hero and the bugs start. They become sprites, so when a level starts, the program goes through the whole map, remembers their places and takes them away:

```lua
  for ty = 0, HIGH - 1 do
    for tx = 0, WIDE - 1 do
      local what = mget(tx, ty)
      if what == GEM then
        gems += 1
      elseif what == HERO then
        start_x, start_y = tx * 16, ty * 16
        mset(tx, ty, 0)
      elseif what == BUG then
        add(bugs, {x = tx * 16, y = ty * 16, step = 0.5})
        mset(tx, ty, 0)
      end
    end
  end
```

Now you can change a level, or make a new one, without changing the program. The gems are counted here too, so any number will do.

**Places and dots:** a place in the map times 16 gives dots. Dots `// 16` give the place. You need this everywhere.

## 5. Walls

One function asks what is at a dot, and another whether the hero has room:

```lua
function is_wall(px, py)
  return mget(px // 16, py // 16) == WALL
end

function is_free(px, py)
  return not (is_wall(px + 3, py) or is_wall(px + 12, py)
    or is_wall(px + 3, py + 15) or is_wall(px + 12, py + 15))
end
```

It looks at the four corners. The hero's picture is 16 wide, but the body in it only 10, from 3 to 12. A box that is a little smaller than the picture feels fair, and lets the hero fall into a hole that is one place wide.

Four corners are enough as long as nothing is bigger than 16 dots or moves more than 16 in a frame.

## 6. Walking

```lua
function walk()
  local step = 0
  if btn("left") then step = -1.5 end
  if btn("right") then step = 1.5 end
  walks = step ~= 0
  if walks then looks_left = step < 0 end
  if is_free(x + step, y) then x += step end
end
```

Ask **before** you move. If there is no room, stay. `walks` and `looks_left` are only for the picture, later.

Sideways and up and down are done one after the other. That is why the hero slides along a wall instead of getting stuck.

## 7. Jumping

Gravity is a speed that grows. `fall` is how many dots the hero falls in a frame, and a jump makes it negative:

```lua
function jump_and_fall()
  if on_ground and btnp("a") then
    fall = -4.5
    sfx("jump")
  end
  -- Let go of the button early for a small jump.
  if fall < -2 and not btn("a") then fall = -2 end

  fall = min(fall + 0.25, 5)
  on_ground = false
  if is_free(x, y + fall) then
    y += fall
  elseif fall > 0 then
    y = (y + fall + 15) // 16 * 16 - 16
    fall = 0
    on_ground = true
  else
    y = (y + fall) // 16 * 16 + 16
    fall = 0
  end
end
```

If there is a wall below, the hero is put exactly on top of it. If it is above, exactly under it. Without this there would be a gap of a few dots.

These three numbers are how the game feels, so play with them:

| Number | Here | More of it |
| --- | --- | --- |
| Jump | 4.5 | Higher |
| Gravity | 0.25 | Heavier and quicker |
| Greatest speed | 5 | Falls faster. Keep it below 16 |

The height of a jump is about jump × jump / (2 × gravity): here 4.5 × 4.5 / 0.5 = 40 dots, so two places and a bit. Put ledges at most two places above each other, and leave gaps of two or three.

## 8. Gems, Spikes and the Door

What stands in the map needs no list. Look at the place where the middle of the hero is:

```lua
function touch_map()
  local tx, ty = (x + 8) // 16, (y + 8) // 16
  local what = mget(tx, ty)
  if what == GEM then
    mset(tx, ty, 0)
    gems -= 1
    score += 10
    sfx("coin")
    show_status()
  elseif what == SPIKES then
    lose_life()
  elseif what == DOOR and gems == 0 then
    sfx("powerup")
    level += 1
    if level > LEVELS then
      show_over("YOU WON!")
    else
      start_level()
    end
  end
end
```

`mset` with 0 takes the gem away. `show_status` writes the points again, only here, when they change:

```lua
function show_status()
  print("Gems " .. gems .. "  Lives " .. lives .. "  Score " .. score .. " ", 8, 8, 7, 1, 1)
end
```

The last 1 is the color behind the letters. It covers the old number. The space at the end does the same when a number gets shorter, as from 10 to 9.

## 9. Enemies

The bugs are in a list, each one a table with its place and its step:

```lua
function move_bugs()
  for i = #bugs, 1, -1 do
    local bug = bugs[i]
    local front = bug.x + 8 + sgn(bug.step) * 8
    if is_wall(front, bug.y + 8) or not is_wall(front, bug.y + 17) then
      bug.step = -bug.step
    end
    bug.x += bug.step

    if hit(x + 3, y, 10, 16, bug.x + 2, bug.y + 6, 12, 10) then
      if fall > 0 and y < bug.y - 4 then
        remove(bugs, i)
        fall = -3
        score += 20
        sfx("bounce")
        show_status()
      else
        lose_life()
        return
      end
    end
  end
end
```

- A bug turns around at a wall, and where the ground ends. It looks at one dot in front of it, and one below that.
- `hit` compares the box of the hero with that of the bug. If the hero comes from above, the bug is gone and the hero bounces. Otherwise it costs a life.
- The loop goes backwards, since a bug can be removed in it.
- After `lose_life`, `return` leaves at once. Otherwise two bugs could take two lives in the same frame.

## 10. Show It All

```lua
  camera(mid(0, flr(x) - 120, WIDE * 16 - 256), 0)
  map()
  for _, bug in ipairs(bugs) do
    spr(BUG + frame() // 8 % 2, bug.x, bug.y, bug.step < 0)
  end
  local picture = HERO
  if not on_ground then
    picture = HERO + 2
  elseif walks then
    picture = HERO + frame() // 6 % 2
  end
  spr(picture, x, y, looks_left)
```

- `camera` keeps the hero in the middle. `mid` stops it at both ends of the level.
- Everything after `camera` uses places in the level, not on the screen.
- `frame() // 8 % 2` is 0 for 8 frames and then 1 for 8 frames. That is the whole animation.
- Draw only toward one side. `looks_left` turns the picture around.

`draw` only shows things. Moving and counting belong in `update`. If both are mixed, mistakes are hard to find.

## 11. Pictures

The pictures are text, too. Some advice for 16 x 16 dots:

- **Begin with the shape** in one color. If you can tell what it is, add the rest.
- **Few colors**: one main color, one darker for the shadow and one lighter for the light are enough for most things.
- **Things you can touch stand out.** The gems are bright and the walls are not, so nobody has to ask.
- **Two pictures are enough** for walking. A third one for jumping does a lot.
- **`@palette`** changes the colors. *Moss Cave* makes the green and the brown of the ground less bright:

```
@palette
3 245B36
4 6D4924
11 49B649
```

This changes the color everywhere in row 0, for text and drawings too. A picture that needs colors of its own can use another row, see [Sprites](starling-16-lua.md#sprites).

## 12. Sound and Music

There are six voices. A plan for who gets which one avoids that sounds cut each other off:

| Voice | Use |
| --- | --- |
| 0, 1 | Melody and bass |
| 2, 3 | Free for harmony |
| 4, 5 | Sound effects and drums: only these have noise |

- Give every important thing a sound: jump, gem, bounce, die. The game feels better at once.
- A tune of two lines that repeats goes far. Keep its volume at half or less, so that the sounds are heard.
- `stop()` before the end of the game makes the silence part of it.

## 13. Save the Best Score

```lua
  if score > best then
    best = score
    save(0, best)
  end
```

`init` gets it back with `best = load(0) or 0`. An empty slot is `nil`, and `or 0` takes care of that. Save when something is over, never in every frame.

## Test It

You know your game too well, so test it on purpose:

- **Play it from start to end after every change**, not only the part you changed. Press Start several times, too: are the points, the lives and the bugs back?
- **Can every gem be reached?** In both levels, also after a bug is gone?
- **Do the wrong things**: hold all arrows, jump into corners, touch the door too early, lose the last life on the last gem.
- **Let somebody else play** and say nothing. Where they stop is where the game is unclear or too hard.

When something is strange:

- **Show the numbers.** A line such as `print(flr(x) .. " " .. flr(y) .. "   ", 8, 200, 7, 1, 1)` in `update` shows what the program thinks. It is slow, so take it away afterwards
- **Stop on purpose.** `fail("no gems left")` stops the game there, with your text and the line
- **Begin where the mistake is.** Set `level = 2` at the start instead of playing the first level each time
- **Is it slow?** See [If a game is slow](starling-16-lua.md#if-a-game-is-slow). The usual reason is a `print` or `rectfill` in every frame

## Share It

Send the `.s16` file. It is the whole game, and whoever gets it can read it and learn from it.

You can also make a ROM, which has no program text in it, with the program [`starling`](c.md#the-program-starling):

```
starling build platform.s16 platform.rom
```

Rename it to `.s16`, and Hemulator opens it in the same way. A ROM has the library and the finished program in it, so a newer compiler does not change how it works.

Before you share it, check that:

- `-- title:` on the first line has the right name
- the title screen or the first lines say which buttons to use
- the pictures and music are your own, or you may use them

Would you like it in this repository? [Tell us about it](https://github.com/Oliodh/Starling/issues).

## Now Make It Yours

From easy to hard:

1. Change the pictures and the colors, and draw a third level. `LEVELS` and `start_level` need to know about it
2. Let the hero jump a second time in the air
3. Add a gem that gives a life
4. Make a bug that flies, up and down with `sin(frame() * 0.05)`
5. Put mountains [behind the map](starling-16-lua.md#layers-and-strips), and let them move slower than the ground
6. Add a boss that needs three hits

Other kinds of games use the same parts. A **shooter** has a list of shots and one of enemies, as in [*Star Blaster*](https://github.com/Oliodh/Starling/blob/main/examples/built-in/blaster.s16). A game **seen from above** has the walls of this one, without gravity: see [Walls from a map](making-games.md#walls-from-a-map). A **puzzle** may need only a map and a cursor.
