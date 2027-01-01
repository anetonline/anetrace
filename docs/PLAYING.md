# Playing ANetRACE

You're behind the wheel, looking down the road. The car accelerates on
its own; you steer, brake, boost and shoot.

## Controls

| Key | Does |
|---|---|
| Left / Right, or A / D | steer (tap for a nudge, hold to keep turning) |
| Down, or S | brake |
| Space | nitro boost (uses the blue bar, which refills slowly) |
| Up or W | off the brake (the car speeds up on its own) |
| F | fire the blaster (yellow ammo count) |
| P | pause |
| Q | quit the race (asks first) |

**Gamepad** (it takes the newest SyncTERM 2.0): the left stick steers, a little
or a lot; the left trigger brakes; the right trigger, X, B or RB is nitro; A
fires; Start pauses. In the menus A chooses and B goes back.

Bends throw the car to the outside, so steer against them. The sharpest
ones have chevron signs before them; brake a little if you need to. The
grass slows you right down, and running into roadside objects stops you dead
and costs damage. When the damage bar fills you **wreck**: a few seconds
lost, then you're back on the road at half damage.

## Modes

- **Grand Prix**: 3 laps against 7 rivals. You start last on the grid.
  Better places pay more cash and XP.
- **Time Trial**: 3 laps on your own against a ghost of your best run on
  that circuit. Beat it and the new run becomes your ghost.
- **Highway Run** (highway tracks): race the clock through traffic.
  Checkpoints add time. Passing cars builds a combo multiplier, up to x8,
  that resets if you hit something. Your score is distance, passes and
  combos.

## On the road

| Pickup | |
|---|---|
| Yellow box | refills your ammo |
| Blue can | +50 nitro |
| Green cross | repairs 40% of the damage bar |
| Gold $ | $100 cash (and 500 points on a highway) |

Cones and barrels hurt, so shoot them first. Oil slicks send you sliding. A
blaster hit sends any car spinning and slows it down: clear a path, or knock
a rival out of the way on the last lap.

## The tracks

| Track | Kind | Opens at level |
|---|---|---|
| Neon Loop | circuit | 1 |
| Cyber Highway | highway | 1 |
| Neon Circuit | circuit | 3 |
| Chrome Canyon | circuit | 5 |
| Midnight Expressway | highway | 6 |
| Shadow Pines (fog) | circuit | 7 |
| Digital Rush (rain) | circuit | 9 |
| The Mainframe | circuit | 12 |

On The Mainframe you race **The Sysop**, who starts on pole.

## Getting better

Every race earns XP and cash. XP fills your level bar; each new level gives
a **perk point** and may open a track or a car.

**Perks** (up to 3 each, from the title screen's Perks page):

| Perk | Per level |
|---|---|
| Reinforced Tires | +10 damage before a wreck |
| Turbo Boost | +15% nitro top speed |
| Quick Repair | slowly repairs damage while you drive |
| Lucky Pass | +5 points for every car you pass |
| Steady Hands | sharper steering, less slide in bends |
| Weapon Upgrade | +5 blaster rounds |

**Cars** (buy them in the Garage once your level allows):

| Car | Level | Price | Strong point |
|---|---|---|---|
| Blue Racer | 1 | free | balanced, forgiving |
| Red Fury | 3 | $2,500 | acceleration |
| Green Machine | 5 | $6,000 | grip and armor |
| Black Phantom | 8 | $12,000 | speed and a bigger magazine |
| Gold Vector | 12 | $20,000 | best at everything |

**The daily challenge** is the same for everyone, on every BBS, each (UTC) day, for
example "win the Neon Circuit Grand Prix" or "pass 20 cars on Cyber
Highway". It pays a big XP and cash bonus, once a day.

**Awards**: 14 of them, from First Finish to Sysop Slayer, each worth bonus
XP. The Awards page shows which you have.

**Leaders** shows the top 10 on each track: the fastest 3-lap time on a
circuit, the best score on a highway. If your BBS shares scores, press
**I** there for the InterBBS boards: career points and the best Highway Run
score, against racers on other BBSes.

## Options, colors and sound

Press **O** on the title screen for Options. The top line names your
terminal and what it can show.

- **Detail**: FULL, or LOW (no ground stripes, rain or distant scenery). Low
  sends less data and looks a little plainer.
- **Colors**: Auto, 16, 256 or 24-bit. With 256 or 24-bit colors every track
  gets its own palette: smooth skies and sunsets, a glowing sun, real fog
  that rolls in, and a haze that fades the road, the scenery and the cars
  ahead into the distance. *Auto* uses the most your terminal says it can
  show: 24-bit for SyncTERM in its graphical modes and terminals known for
  it, 256 for other modern terminals, 16 for everything else.
- **HD** (SyncTERM 1.10a or newer running in a window, or RGTerm): the 24-bit
  world with real pixel-art cars, effects and a showroom garage. The first
  time, the game sends the art (about 260 KB; a few seconds) and SyncTERM
  keeps it, so later visits start at once. It works in SyncTERM's PC screen
  modes: 80x25 (also LCD, VGA and EGA 80x25), 80x28 up to 80x60, and the 132
  column ones. **80x25** fills the window best. SyncTERM keeps the mode
  separately for each BBS: edit the BBS's entry in its directory (F2) and set
  Screen Mode there. Where HD isn't possible, Options says what to change.
- **Sound**, **Engine** and **Music** (SyncTERM): effects, the engine note,
  and the music. Any of them can be switched off; your choices are kept.
  SyncTERM 2.0 and RGTerm play everything; older SyncTERMs play the effects (or simple
  beeps), without music. Other terminals get no sound.

Press **V** on the title screen or during a race to switch between 16, 256,
24-bit and HD; the game remembers your choice.

## Slow connection?

Choose LOW detail and 16 colors. 24-bit color sends about twice as much as
16 colors during a race; HD sends about as much as 24-bit once the art has
been sent the first time.

## HD in SyncTERM 1.10

In SyncTERM 1.10 moving pictures flicker in HD, so Auto stays with 24-bit color
there. You can still pick HD yourself. SyncTERM 2.0 and RGTerm show it smoothly.
