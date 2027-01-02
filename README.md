<img width="1329" height="968" alt="image" src="https://github.com/user-attachments/assets/4ffe3438-b8fe-4393-8c2f-ac201cc77f9e" />

<img width="1320" height="997" alt="image" src="https://github.com/user-attachments/assets/1a478494-1696-4e32-a5ad-2b6c54922dc3" />


# ANetRACE 2.3

A pseudo-3D racing door game for BBS systems, by StingRay of A-Net Online BBS.

Version 2 is a complete rewrite of the original JavaScript ANetRACE as a
native C door, built on OpenDoors. It runs on any BBS that writes a
DOOR32.SYS (or another standard drop file), on Linux, Raspberry Pi and Windows.

- A real behind-the-car road: bends, hills, rumble strips, scenery, sunsets,
  skylines, fog and rain, drawn in CP437 half-blocks at 12.5 frames a second,
  in 16, 256 or 24-bit color, and in **HD** on SyncTERM 1.10a or newer and RGTerm: real
  pixel-art cars, effects and a showroom garage.
- Sound effects, an engine note that follows your speed, and four original
  music tracks, on SyncTERM.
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

## License

ANetRACE is released under the MIT license, copyright (c) 2026 Jerry Reed
(StingRay): see [LICENSE](LICENSE).

The third-party code in `third_party/` keeps its own licenses.

ANetRACE uses OpenDoors (https://github.com/RealDeuce/OpenDoors); see
`docs/OPENDOORS-LICENSE.txt` in the release archives.

## What's new in 2.4.3

- Two players who finish at the same moment both get their line on the board.
- A file that can't be read for a moment (a backup, a virus scanner, another node)
  is tried again, and never replaced by an empty one. Players, scores and settings
  stay as they were.
- The package now lists the licenses of the libraries built into the program, in
  `THIRD-PARTY.txt`.

## What's new in 2.4.2

- HD now works in RGTerm too. In SyncTERM 1.10a you can turn it on yourself; Auto
  stays with 24-bit color there, because moving pictures flicker in HD. SyncTERM 2.0
  is as it was.
- A finished race counts, even if the line drops right after the finish.
- Fixes for a player who is on two nodes at once: the newest call carries on, and the
  older one says so and stops. Nobody gets locked out.
- On a slow line a caller no longer misses out on HD, sound and music because the
  terminal's answer came late.
- On FreeBSD and macOS the game now keeps its players and sends its scores from its own
  folder, however the BBS starts it. Linux and Windows always did.

## What's new in 2.4.1

- **Windows:** faster for callers. The game no longer draws everything a second time
  in the window on the BBS computer, so that window stays blank during a call.
- If the BBS gave the caller's speed as 0 in DOOR32.SYS, the game ran on the BBS
  computer's own screen and the caller saw nothing. It now goes to the caller.
- Gamepad buttons are named on the screen only while you use the gamepad. Before,
  having one plugged in was enough. Thanks to Deuce, SyncTERM's author, for the report.

## What's new in 2.4.0

- **Gamepads and joysticks**, in the newest SyncTERM 2.0: the stick steers a
  little or a lot, the triggers brake and boost.
  Menus work with one too. The keyboard is as it was, and terminals without gamepads
  notice nothing. Thanks to Deuce, SyncTERM's author, for the suggestion.

## What's new in 2.3.5

- **Synchronet sysops can install it with one command**: the package now has an
  `install-xtrn.ini`. See [the install guide](docs/INSTALL.md). Thanks to Rob Swindell for
  suggesting it.

## What's new in 2.3.4

- A line that paused for a second lost the rest of what was on its way: HD could
  switch itself off after a minute of waiting, or the screen was left garbled.
  Now the door waits for the line and carries on.

## What's new in 2.3.3

- HD cars had black boxes around them in SyncTERMs built with JPEG XL. They
  are cut out properly now.

## What's new in 2.3.2

- **HD in nearly every SyncTERM screen mode**: VGA 80x25, EGA 80x25, 80x28,
  80x43, 80x50, 80x60 and the 132 column modes, as well as 80x25. Before, HD
  only came on with 8x16 characters, and in the other modes the door quietly
  showed 24-bit color instead. Thanks to Xbit for finding it.
- Where SyncTERM still can't show HD, Options and the V key now say so, and
  what to change.
- **Up and W no longer fire the blaster**: pressing them to go faster wasted
  your ammo. **F** fires.
- **FreeBSD and macOS versions.**
- In the garage, two car descriptions no longer run off the right edge.

## What's new in 2.3.1

- HD cars could vanish when the whole screen was redrawn: answer No to
  "Quit race?" on the starting grid and your own car was gone until it
  moved. They are now always drawn again.
- The door starts when the path to DOOR32.SYS is longer than 59 characters.
  Before, it stopped with "Unable to read door information (drop) file".
- The Windows version tells the score hub its real version number.

## What's new in 2.3.0

- **HD graphics** on SyncTERM 1.10a or newer and RGTerm (Colors: HD, or V to cycle). Every car is
  real pixel art: your five cars each have their own body, lean into turns,
  light up when you brake, spit nitro flames, smoke when badly damaged and
  burn out when wrecked. Rivals, traffic and trucks are drawn at every
  distance, along with sparks, smoke and blaster bolts. The garage becomes
  a spotlit showroom. A car behind something nearer (a tree, a crest, a
  sign) is drawn in half-blocks instead, so nothing is ever drawn on top of
  what should hide it. The art is sent once (about 260 KB) and SyncTERM
  keeps it for your BBS.
- **Sound.** Synthesized effects for the countdown, crashes, bumps,
  pickups, cash, repairs, nitro, the blaster, laps, checkpoints and the
  grass; an engine note that climbs with your speed and higher still on
  nitro; win and lose jingles. SyncTERM versions without the audio commands
  get the old ANSI-music beeps.
- **Music** on SyncTERM 2.0 and RGTerm: four original tracks, for the menus, two for
  racing (alternating by track) and one for the results. It loops without
  a gap and plays quieter under the engine.
- **Options** is on the title menu (O), with Sound, Engine and Music
  switches beside Colors and Detail, kept per player. The title screen
  shows which display you're on (16, 256, 24-bit or HD) and that **V**
  changes it; V in a race says what it switched to.
- Cars in 16, 256 and 24-bit color have visible tires and a shadow on the
  road; on flat road the tire row was cut off half the time, which left
  cars floating.
- A caller hanging up at the wrong moment could kill the door before it
  cleaned up (a broken-pipe signal from inside OpenDoors); it is now
  ordinary lost carrier.
- The countdown and lap messages moved up into the sky, out of the way of
  the cars ahead.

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
  alternated with light gray, which hid gray and white cars), and lane
  dashes start a little nearer, leaving the horizon clean.

## What's new in 2.1.2

- On Windows, a DOOR.SYS drop file no longer makes the door quit at once. The fix-up meant for DOOR32.SYS (comm type 0 means a local session, so the baud is zeroed) also matched DOOR.SYS, whose first line "COM0:" reads as 0, and turned it into a broken DOOR32.SYS copy (errorlevel 3). Only a file named DOOR32.SYS is changed now.
