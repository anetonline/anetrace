# Installation & Synchronet SCFG setup — A-Net Race (anetrace)

This file describes step-by-step installation into a Synchronet BBS External Programs directory and how to configure SCFG to run the door.

## Prerequisites
-SynchronetBBS Software Installed

## 1 — Obtain the files
Option A: Git clone
- git clone https://github.com/anetonline/anetrace.git
- cd anetrace

Option B: Download ZIP
- Download and extract the ZIP from https://github.com/anetonline/anetrace
- or A-Net Online's Software page - https://a-net-online/software
- Move the extracted folder where you want the door installed.

## 2 — Install into the BBS xtrn directory
Place the repository into your BBS external programs directory (example paths):
- UNIX: /sbbs/xtrn/anetrace
- Windows: C:\sbbs\xtrn\anetrace

Make sure the BBS user has read/write/execute access to the folder.

## 3 — Configure Synchronet SCFG → External Programs
Open SCFG on your Synchronet system and do the following:

░░░░║═══════════════════════════════════════════════════════[    ]╗═════╗░░░░
░░░░║  ║                     A-Net Race Hunter                    ║     ║░░░░
░░░░╠══╠══════════════════════════════════════════════════════════╣═════╣░░░░
░░░░║ │║ │Name                       A-Net Race Hunter            ║     ║░░░░
░░░░║ │║ │Internal Code              ANETRACE                     ║     ║░░░░
░░░░║ │║ │Start-up Directory         ../xtrn/anetrace             ║     ║░░░░
░░░░║ │║ │Command Line               ?anetrace.js                 ║     ║░░░░
░░░░║ │║ │Clean-up Command Line                                   ║     ║░░░░
░░░░║ │║ │Execution Cost             None                         ║     ║░░░░
░░░░║ │║ │Access Requirements                                     ║     ║░░░░
░░░░║ │║ │Execution Requirements                                  ║     ║░░░░
░░░░║ │║ │Multiple Concurrent Users  Yes                          ║     ║░░░░
░░░░║ │║ │I/O Method                 FOSSIL or UART               ║     ║░░░░
░░░░║ │║ │Native Executable          No                           ║     ║░░░░
░░░░║ │║ │Use Shell or New Context   No                           ║     ║░░░░
░░░░║ │║ │Modify User Data           No                           ║     ║░░░░
░░░░║ │║ │Execute on Event           No                           ║     ║░░░░
░░░░║ │║ │Pause After Execution      No                           ║     ║░░░░
░░░░║ │║ │Disable Local Display      No                           ║     ║░░░░
░░░░║ │║ │BBS Drop File Type         None                         ║     ║░░░░
░░░░╚════╚════════════════════════════════════════════════════════╝═════╝

## 4 — Test the door
- Launch the External Program from the BBS or SCFG test/run option.
- Check console output, BBS logs, and anetrace logs for errors.
- Make sure the BBS node's capture method matches the configured I/O mode.

## Troubleshooting
- “Module not found” — run `npm install` and ensure dependencies are present.
- Permissions — ensure the BBS account can run node/exe and access the directory.
- I/O problems — verify you chose the correct I/O mode in SCFG (Pipe vs Socket) and that Synchronet supports it on your platform.

## Example SCFG settings summary (example only)
- Title: A-Net Race (anetrace)
- Parameters: anetrace.js
- Start In: /sbbs/xtrn/anetrace


