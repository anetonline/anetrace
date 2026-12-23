OpenDoors Win32 SDK for Open Watcom 2.0
========================================

This x86 static library targets Windows 95 and Windows NT 4.0. One build
handles both systems. The console uses CP437 bytes on Windows 95 and
Unicode on NT. Tests run under both Wine profiles. Check the door on
the target operating system before deployment.

Start in the extracted SDK directory with the Open Watcom Win32 environment
configured. Include both WATCOM/h/nt and WATCOM/h in the header search path.

Console doors
-------------

For a door with main() in door.c, run these commands from the SDK root.

wcc386 -bt=nt -bm -3r -za99 -dWIN32 -dOD_WIN32_STATIC -dOD_WINDOWS_CONSOLE -i=include -fo=door.obj door.c
wlink system win95 runtime console=4.0 name door.exe file door.obj @odoors.rsp

OD_WINDOWS_CONSOLE selects the argc/argv form of od_parse_cmd_line().
The console executable runs on both targets.

Graphical doors
---------------

Build the included WinMain example with these commands.

wcc386 -bt=nt -bm -3r -za99 -dWIN32 -dOD_WIN32_STATIC -i=include -fo=hello.obj examples/ex_hello.c
wlink system win95 name hello.exe file hello.obj @odoors.rsp

Linking
-------

Keep -bm for the multithreaded runtime and -3r for register calling
conventions. Define OD_WIN32_STATIC for each source that uses OpenDoors.
The response file links lib/ODWin32.lib and the Winsock 1 import library
and embeds lib/ODRes.res in the executable. Its paths are relative to the
working directory. No OpenDoors DLL is needed.

See BUILDINFO.txt for the build identity and licenses/OpenDoors.txt for
the library license.
