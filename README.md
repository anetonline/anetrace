# ANetRACE 2.1

A pseudo-3D racing door game for BBS systems, by StingRay of A-Net Online BBS.

Version 2 is a complete rewrite of the original JavaScript ANetRACE as a
native C door, built on OpenDoors. It runs on any BBS that writes a
DOOR32.SYS (or another standard drop file), on Linux, Raspberry Pi and Windows.

- A real behind-the-car road: bends, hills, rumble strips, scenery, sunsets,
  skylines, fog and rain, drawn in CP437 half-blocks at 12.5 frames a second.
- **Grand Prix** against 7 named rivals, **Time Trial** against your own
  ghost, and **Highway Run** against the clock through traffic.
- 8 tracks across 8 themes, from Neon Loop to The Mainframe, where The
  Sysop is waiting.
- Blaster, nitro, pickups, cones, barrels and oil slicks.
- Levels, perks, 5 cars to buy, 14 awards, a daily challenge shared by the
  whole BBS, leaderboards on every track and an ANSI bulletin.
- InterBBS score sharing through the A-Net Score Hub: career and highway
  leaderboards across every participating BBS.
- Players from version 1 keep their level, XP and perks.

| Document | |
|---|---|
| [docs/INSTALL.md](docs/INSTALL.md) | setting it up on your BBS, upgrading from 1.x |
| [docs/PLAYING.md](docs/PLAYING.md) | controls, modes, tracks, cars, perks |
| [docs/BUILDING.md](docs/BUILDING.md) | compiling it yourself |

Quick local try: `./anetrace -L` (Windows: `anetrace.exe -L`) in an 80x24
or larger terminal.

ANetRACE uses OpenDoors (https://github.com/RealDeuce/OpenDoors); see
`docs/OPENDOORS-LICENSE.txt` in the release archives.

## What's new in 2.1.4

- **Menu hotkeys work again.** On the title screen, A went left and D went
  right instead of opening Awards and Daily: the letters W/A/S/D (and the
  digits 2/4/6/8) were also read as arrow keys. Menus now move only with
  the arrow keys, so every letter opens its option. On the track screen,
  1 and 2 always pick Grand Prix and Time Trial. Steering in a race still
  works with A/D and 4/6.
- The Help screen showed "* / D", "-own" and "/" where it meant "A / D",
  "Down" and "F".

## What's new in 2.1.3

- **Cars and objects ahead are easier to see.** Far-off cars and trucks
  are drawn from hand-made small sprites instead of a shrunken copy of the
  big one, so even a few pixels wide they keep a roof, a body and two tail
  lights instead of turning into a shimmering smear. Every vehicle has a
  dark outline, and positions are rounded so they don't jitter.
- The road is one dark shade on every track (the Day and Desert tracks
  alternated with light grey, which hid grey and white cars), and lane
  dashes start a little nearer, leaving the horizon clean.

## What's new in 2.1.2

- On Windows, a DOOR.SYS drop file no longer makes the door quit at once. The fix-up meant for DOOR32.SYS (comm type 0 means a local session, so the baud is zeroed) also matched DOOR.SYS, whose first line "COM0:" reads as 0, and turned it into a broken DOOR32.SYS copy (errorlevel 3). Only a file named DOOR32.SYS is changed now.
