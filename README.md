# ANetRACE 2.2

A pseudo-3D racing door game for BBS systems, by StingRay of A-Net Online BBS.

Version 2 is a complete rewrite of the original JavaScript ANetRACE as a
native C door, built on OpenDoors. It runs on any BBS that writes a
DOOR32.SYS (or another standard drop file), on Linux, Raspberry Pi and Windows.

- A real behind-the-car road: bends, hills, rumble strips, scenery, sunsets,
  skylines, fog and rain, drawn in CP437 half-blocks at 12.5 frames a second,
  in 16, 256 or 24-bit color.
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

## What's new in 2.2.0

- **256-color and 24-bit color.** Every track has its own palette: a
  synthwave dusk on the Neon tracks, a burning desert sunset, a moonlit
  forest, wet nights, blue sky and green phosphor. Smooth sky gradients, a
  glowing sun, fog that rolls in instead of a hard wall, and a distance haze
  that fades the road, scenery and cars ahead toward the horizon. Sprites
  get a softer, richer palette; rain is see-through. The 16-color look is
  unchanged.
- **Options screen** (O on the title): it names your terminal, and holds
  Detail and the new **Colors** setting (Auto / 16 / 256 / 24-bit), kept per
  player. **V** switches colors on the title screen and during a race.
- **Your terminal is asked what it is.** SyncTERM is named with its version
  and gets bright backgrounds (better colors even in 16-color mode); modern
  terminals are named from their replies. A terminal that answers nothing
  is sent nothing else, and terminal replies can no longer turn into stray
  keypresses.
- **Starts in its own folder.** A BBS that starts the door from its own
  folder (Mystic) no longer splits the door's files: unless the folder
  already holds the door's data, the door moves into its program's folder.
- The fixed-up DOOR32.SYS copy now lives in a private temporary folder and
  is always removed.
- **OpenDoors updated** to the current RealDeuce/OpenDoors (6.4.0 and
  later). It fixes the telnet Enter key itself, so the door no longer patches
  OpenDoors, and adds DOORDROP.INI and BBSDEV.DRP drop files.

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
