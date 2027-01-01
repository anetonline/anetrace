# Installing ANetRACE

## 1. Copy the files

Unpack the archive for your system into a folder of its own, for example
`/sbbs/xtrn/anetrace/` (Linux, FreeBSD, macOS) or `C:\sbbs\xtrn\anetrace\` (Windows).

| Archive | Use on |
|---|---|
| `anetrace_v2.4.2_linux-x64-static.tar.gz` | 64-bit Linux (any distribution - no libraries needed) |
| `anetrace_v2.4.2_linux-arm64-pi.tar.gz` | Raspberry Pi 3 or newer running 64-bit Raspberry Pi OS, other ARM64 Linux |
| `anetrace_v2.4.2_freebsd-x64.tar.gz` | 64-bit FreeBSD 14 or newer (no libraries needed) |
| `anetrace_v2.4.2_macos.tar.gz` | macOS 11 or newer, Apple silicon or Intel |
| `anetrace_v2.4.2_win64.zip` | 64-bit Windows |
| `anetrace_v2.4.2_win32.zip` | 32-bit Windows, or if the 64-bit one won't start |

On Linux, FreeBSD and macOS, make sure the program is executable:
`chmod +x anetrace`.

The macOS program isn't signed with an Apple developer certificate. If macOS
refuses to open it after a download, run this once in its folder:
`xattr -d com.apple.quarantine anetrace`.

The door must be started **in its own folder** (the "start-up directory").
It creates a `data/` folder there for the high scores; the BBS user the door
runs as needs write access to it.

## 2. Add it to your BBS

ANetRACE reads a **DOOR32.SYS** drop file and talks to the caller's socket
through it. Pass the drop file with `-D`.

### Synchronet

**The quick way:** put the files in `xtrn/anetrace`, go to Synchronet's `exec`
directory and run (`./jsexec` on Linux and other Unix systems)

    jsexec install-xtrn.js ../xtrn/anetrace

or, as sysop while online, `;exec ?install-xtrn ../xtrn/anetrace`. It reads the
door's `install-xtrn.ini`, asks which section you want it in, and adds it with
the settings below. If ANetRACE is already on your menu you don't need this:
just replace the program.

**By hand**, in SCFG > External Programs > Online Programs:

| Setting | Value |
|---|---|
| Name | `ANetRACE` |
| Internal Code | `ANETRACE` |
| Start-up Directory | `../xtrn/anetrace` |
| Command Line | `anetrace%. -D %f` |
| Multiple Concurrent Users | Yes |
| Native Executable/Script | Yes |
| BBS Drop File Type | DOOR32.SYS |
| Place Drop File In | Node Directory |

Synchronet turns `%.` into `.exe` on Windows and into nothing elsewhere.

Either way Synchronet runs a native door works: with the caller's socket
named in DOOR32.SYS, or with the door's standard input/output connected to
the caller (DOOR32.SYS then says comm type 0, handle -1, and ANetRACE uses
stdio). Leave "Pause After Execution" off.

### Mystic

Menu command `D3` (DOOR32 door), data:
`/mystic/doors/anetrace/anetrace -D %Pdoor32.sys` (Windows: `anetrace.exe -D %Pdoor32.sys`)
with the door's folder as the working directory.

### ENiGMA 1/2

```
anetrace: {
    module: abracadabra
    config: {
        name: ANetRACE
        dropFileType: DOOR32
        cmd: /path/to/anetrace/anetrace
        args: [ "-D", "{dropFilePath}" ]
        cwd: /path/to/anetrace
        io: stdio
    }
}
```

It has to be `io: stdio`: with `io: socket`, callers see a blank screen.

### Other BBS software

Anything that writes DOOR32.SYS (or another drop file OpenDoors reads:
DOOR.SYS, DORINFO1.DEF, CHAIN.TXT, SFDOORS.DAT, ...) will work. Point `-D`
at the drop file. Some systems write DOOR32.SYS with comm type 2 and
handle -1 to mean "use standard input/output"; ANetRACE recognises that and
uses stdio instead of a socket.

## 3. Try it locally

    ./anetrace -L          (Windows: anetrace.exe -L)

starts a local session in your own terminal (an 80x24 or larger window).

## Player data and leaderboards

Everything lives in `data/` and is shared by every node:

- `data/players/` - one small text file per player: level, XP, perks, cash,
  cars, personal bests, awards.
- `data/board-<track>.txt` - the top 10 on each track (best 3-lap time on a
  circuit, best score on a highway), one line per racer.
- `data/ghosts/` - each player's best Time Trial run on each circuit.
- `data/anetrace-scores.ans` - every track's top two as an ANSI screen,
  rewritten whenever a leaderboard changes. Show it from a menu or a logon
  script if you like.

A caller who drops in the middle of a race keeps everything they had before
it started.

## InterBBS score sharing (optional)

ANetRACE can share scores with other BBSes through the A-Net Score Hub,
https://scores.a-net.online (the same hub PUMPKO uses). Two InterBBS boards
appear under Leaders -> I: **career points** and the **best Highway Run
score**, with each racer's BBS beside their name.

**Turn it on** from the door's folder, once:

    ./anetrace --enroll "Your BBS Name"        (Windows: anetrace.exe --enroll "Your BBS Name")

Use the same 1-20 character BBS name you use everywhere else (PUMPKO's
setup has the same limit). This registers your BBS with the hub and saves a
private credential in
`hub/sync.json` (Linux: readable only by you). That's all. Never publish
or share that file.

- **Already enrolled for PUMPKO?** The hub won't enroll the same BBS name
  twice. Copy PUMPKO's `hub/sync.json` into ANetRACE's `hub/` folder and
  change `"game"` to `"anetrace"`; the same identity works for both games.
- **Turn it off:** delete `hub/sync.json`. Nothing is sent without it.

**How scores travel.** After each race the door appends a line to
`data/interbbs-outbox.tsv`. When a caller enters and leaves the door,
`anetrace --sync` runs in the background: it sends anything new, signed
with your credential, and downloads fresh InterBBS boards. A checkpoint
(`data/interbbs-sync.cursor`) only moves on once the hub has accepted a
score, so a dropped connection or a hub outage just means the next sync
sends it, and nothing can be counted twice. You can also run
`./anetrace --sync` from cron or the Windows Task Scheduler if you like.

**Requirements.** Linux and Raspberry Pi: `curl` (for HTTPS, using the
system's certificate store). FreeBSD: `pkg install curl`. macOS: nothing
extra (`curl` is included). Windows: nothing extra (it uses WinHTTP;
Windows 7 needs TLS 1.2 enabled and current root certificates).

**Diagnostics:** `./anetrace --sync` prints what happened;
`./anetrace --interbbs-test` only refreshes the boards (sends nothing).
Background syncs print nowhere, so the result of the last one is kept in
`data/interbbs-sync.log`.

The outbox, checkpoint and boards use the same files and formats as PUMPKO
(`data/interbbs-outbox.tsv`, `data/interbbs-story.tsv`, `interbbs-daily.tsv`),
so the hub's own tools work on them too. ANetRACE's two boards travel as the
hub's "story" (career points) and "daily" (best Highway Run) boards.

Daily challenges follow the UTC calendar, like PUMPKO's, so every BBS on the
hub has the same challenge on the same day.

### Upgrading from ANetRACE 1.x (the JavaScript version)

Version 2 is a new program in C: it does not need Synchronet's JavaScript and
installs as a normal native door. Your players don't have to start over:

1. Copy the old game's `anetrace_data/players/` folder into the new door's
   folder, so you have `anetrace/anetrace_data/players/player-<number>.json`.
2. The first time each caller runs version 2, their old level, XP, perks,
   race and win totals and career score are carried over, plus a starting
   purse for the new Garage. A record is only taken if the alias in it still
   matches the caller on that user number.

Old leaderboards and ghosts aren't converted (the tracks and timing are new).
The 1.x InterBBS JSON service (`server.ini`) is replaced by the A-Net Score
Hub described above.
Once everyone has come over you can delete `anetrace_data/`.

## Requirements and notes

- Callers need an ANSI terminal of at least 80x24 with the CP437 character
  set (SyncTERM, NetRunner, Mystic/ENiGMA web clients, PuTTY with CP437...).
  Callers without ANSI are told so and can still choose to try.
- SyncTERM callers get more: HD graphics and sound effects from 1.10a on,
  and music on 2.0. RGTerm gets all three. The door asks the terminal what it can do and sends these
  only to a terminal that says yes; every other terminal gets plain ANSI and
  nothing else. HD art and music go into SyncTERM's cache for your BBS (the
  first visit sends about 260 KB of art and 16 KB of music), so they are
  sent once, not every call.
- ANetRACE sends only the screen cells that change, usually 15-25 KB/s while
  racing at 12.5 frames a second and far less in the menus. Callers on slow
  links can press O on the title screen for low detail (no ground stripes,
  rain or distant scenery), which saves about a fifth.
- The caller's time limit and inactivity timeout are enforced by OpenDoors.
- Several callers can race at once; each races their own field of AI
  rivals, and they meet on the leaderboards and the daily challenge.
- In Windows local mode (`-L`) OpenDoors' status line is turned off so the
  sysop's window shows the same 24 rows the caller sees.
