# A-Net Race (anetrace)

A-Net Race — a throwback BBS-style racing game inspired by Spy Hunter. This repository contains the game door and client code used to run the game, local multiplayer, and BBS integration.

Author: Jerry Reed  
License: MIT (see LICENSE)

## Highlights / Features
- Modular game engine (anetrace.js)
- AI and multiplayer logic split into separate files (ai.js, multiplayer.js)
- Race, progression, powerups and track feature systems (race_logic.js, progression.js, powerups.js, trackfeatures.js)
- Renderer and client logic (car_renderer.js)
- Service/daemon and configuration support (service.js, server.ini)
- Door/xtrn install support file included (anetrace_install-xtrn.ini)

## Repo layout (key files)
- anetrace.js — main entry point / game script
- service.js — background service wrapper for running instances
- ai.js — AI opponents
- car_renderer.js — rendering helper for vehicles
- multiplayer.js — multiplayer server logic
- race_logic.js — race progression & rules
- progression.js — player progression & economy hooks
- economy.js — in-game economy
- powerups.js — powerup definitions/effects
- trackfeatures.js — track hazards & features
- qol.js — quality-of-life utilities
- commands.js — CLI / in-game command handling
- server.ini — basic runtime configuration
- anetrace_install-xtrn.ini — example door integration metadata
- art/ — artwork and assets (sprites, etc.)

## Requirements
- A system capable of running the included game binary/script.
- Synchronet BBS (or equivalent) to register the door via SCFG → External Programs.

## Installation (clone or ZIP)
You can install anetrace by cloning the repository or by downloading and extracting the ZIP. The instructions below show both options and how to register the door in Synchronet SCFG (External Programs).

1) Option A — Clone the repo
   - git clone https://github.com/anetonline/anetrace.git
   - cd anetrace

2) Option B — Download the ZIP
   - Download the repository ZIP from GitHub and extract it.
   - Place the extracted folder where you want to install the door.

3) Install into your BBS external programs directory
   - Move the repository files into your BBS external programs directory. Example UNIX path:
     /sbbs/xtrn/anetrace
   - On Windows, you might use a path like:
     C:\sbbs\xtrn\anetrace

4) Configure runtime files
   - Edit server.ini to adjust host, ports, and other runtime settings.
   - Edit anetrace_install-xtrn.ini for door registration metadata (node number, path, etc.).

5) Configure Synchronet (SCFG) — External Programs
   - Open SCFG on your Synchronet system.
   - Navigate to "External Programs".
   - Add a new program and configure it to launch the door:
     - Title: A-Net Race (anetrace)
     - Command:
       - If you have a packaged executable: full path to the executable (e.g. /sbbs/xtrn/anetrace/anetrace.exe)
       - If running the script with an interpreter available on your system: full path to the interpreter and set Parameters to the script name (see Parameters below).
     - Parameters:
       - If using an interpreter as the command: anetrace.js
       - If using a packaged executable: leave blank
     - Start (Working) Directory: the installed folder (e.g. /sbbs/xtrn/anetrace)
     - I/O Mode: choose the mode your BBS uses for doors (commonly a pipe-style I/O (stdin/stdout)). If your BBS is configured to use a socket or other capture method, set accordingly.
     - Additional options: set any environment variables or user mapping required by your site.
   - Save the External Program entry.

## Running & Service Management
- Run directly by launching the door executable/script from the anetrace folder (or via your interpreter if required).
- For continuous operation use a process manager or the OS service mechanism:
  - Linux: systemd, supervisord, or another service manager.
  - Windows: Scheduled Task or a service wrapper.
- Ensure the process runs under an appropriate, unprivileged user account and that file permissions are correct.

## BBS / Door Integration Notes
- Use the anetrace_install-xtrn.ini example as a starting point for xtrn registration.
- The BBS should launch the door with the proper working directory and I/O capture (stdin/stdout or the method your BBS uses).
- If using a packaged executable, point the SCFG entry to that executable; if launching a script via an interpreter, set the command to the interpreter and parameters to the script name.

## Troubleshooting
- Permission issues — ensure the BBS user can execute the script/executable and read/write necessary files.
- I/O problems — verify you chose the correct I/O mode in SCFG (Pipe vs Socket) and that Synchronet captures stdin/stdout for the process.
- Check BBS and door logs for errors and stack traces.

## Development & Contribution
- Contributions welcome; please open issues and pull requests for bugs, improvements, or feature requests.
- Keep functionality modular (AI, rendering, gameplay separated) and update documentation when adding features.

## License
This project is licensed under the MIT License — see LICENSE for details.
