# A-Net Race (anetrace)

A-Net Race — a throwback BBS-style racing game inspired by Spy Hunter. This repository contains the game server/door and client code (Node.js) used to run the game, local multiplayer, and BBS integration.

Author: Jerry Reed  
License: MIT (see LICENSE)

## Highlights / Features
- Node.js-based game engine (anetrace.js)
- AI and multiplayer logic split into modular files (ai.js, multiplayer.js)
- Race, progression, powerups and track feature systems (race_logic.js, progression.js, powerups.js, trackfeatures.js)
- Renderer and client logic (car_renderer.js)
- Service/daemon and configuration support (service.js, server.ini)
- Door/xtrn install support file included (anetrace_install-xtrn.ini)
- Packaged build support via `pkg` (package.json configured for node18-win-x64)

## Repo layout (key files)
- anetrace.js — main entry point / game binary script
- service.js — background service wrapper for running server instances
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
- package.json — packaging (pkg) config

## Requirements
- Node.js 18.x (LTS recommended) — runtime for development and some deployments
- npm — to install any dependencies
- Optional (for Windows standalone builds): pkg (https://github.com/vercel/pkg)

Note: package.json contains configuration for building a Windows x64 executable using pkg (target node18-win-x64). The repository does not currently include a prebuilt binary.

## Quickstart (development)
1. Clone the repository:
   git clone https://github.com/anetonline/anetrace.git
2. Enter the project directory:
   cd anetrace
3. Install dependencies (if any listed in package.json):
   npm install
4. Run the server/game:
   - For a single-process run:
     node anetrace.js
   - To run the background service:
     node service.js

If your environment provides a global `anetrace` command (via `npm link` or packaged binary), you can use that instead.

## Building a standalone Windows executable (optional)
1. Install pkg (if you don't have it):
   npm install -g pkg
2. From the repository root run:
   pkg package.json --targets node18-win-x64 --output dist/anetrace-win.exe
3. The built executable will appear in dist/ (per package.json configuration).

The package.json already includes a `pkg` configuration section with assets and scripts used during packaging.

## Configuration
- server.ini — edit to configure host, ports, limits, or any runtime settings used by service.js / anetrace.js.
- anetrace_install-xtrn.ini — example file for door/xtrn registration with BBS software (example metadata). Edit the fields to match your BBS node and installation paths.
- Any per-site or per-BBS integration should be done by copying the example INI and updating the values to your environment.

## Running as a daemon/service
- Linux: use a process manager such as systemd, pm2, or forever to keep the server running.
  Example with pm2:
    npm install -g pm2
    pm2 start anetrace.js --name anetrace
- Windows: run the packaged exe or create a Task Scheduler task to run node anetrace.js on startup.

## BBS / Door Integration
- Use the included anetrace_install-xtrn.ini as a template for xtrn/door registration (synchronet or other BBS software).
- The door will typically call the packaged executable or run `node anetrace.js` with appropriate environment and STDIN/STDOUT mapped by the BBS.
- Ensure server.ini settings match the door invocation environment (paths, user database mapping, logging).

## Troubleshooting
- If modules fail to load, re-run `npm install`.
- For permission issues on UNIX systems, confirm execute bits on scripts or run with `node anetrace.js`.
- Check server logs (wherever service.js or your process manager writes them) for stack traces and missing dependency messages.

## Development & Contribution
- Contributions welcome; please open issues and pull requests for bugs, improvements, or feature requests.
- Follow the existing modular structure when adding functionality (keep AI, rendering, and gameplay concerns separated).
- Update the tests and documentation where appropriate.

## License
This project is licensed under the MIT License — see LICENSE for details.
