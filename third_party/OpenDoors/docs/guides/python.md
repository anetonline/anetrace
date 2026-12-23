# Writing a Python door

The Python package is an unpublished candidate. It uses a private PyO3
extension built on the [safe Rust library](rust.md). The wheel includes
the OpenDoors console library. A wheel installation needs a matching
platform and GIL-enabled CPython 3.11 or later. See the
[verification record](https://github.com/RealDeuce/OpenDoors/blob/master/python/VERIFICATION.md)
for the combinations actually tested.

For method signatures and return values, see the [Python API reference](../reference/python/index.md).

## Run Hello

Use a virtual environment. Point `WHEEL_DIR` at a directory containing
the appropriate candidate wheel, such as `build/python-dist` after
verification. The following command installs from that directory offline.

```sh
python -m pip install --no-index --only-binary=:all: --find-links "$WHEEL_DIR" opendoors
```

Save this script as `hello.py`.

```python
from opendoors import Door

with Door.from_args(name="Hello", version="1.0", errors="replace") as door:
    door.print("Hello world! This is a very simple OpenDoors program.\n\r")
    door.print("Press any key to return to the BBS!\n\r")
    door.read_key()
```

Run `python hello.py --local --silent` in a terminal and press a key.
On Unix leave `OPENDOORS_LOCAL_DISPLAY` unset for interactive input.
If installation reports no compatible wheel, check the operating system,
architecture, Python implementation and ABI tag. To build from source,
see the [package README](https://github.com/RealDeuce/OpenDoors/tree/master/python).

## Configure the launcher

Launch a **fresh process for each caller**. Give the BBS an absolute path
to the virtual environment's Python executable and the script. Use a
writable working directory for the door's data. Select a launcher that
passes the caller's actual transport to the child.

| Launch | Example |
| --- | --- |
| BBSDEV | Have the BBS set `BBSDEV_DRP` to the full record path and run `/doors/env/bin/python /doors/hello.py`. |
| Legacy | Run `/doors/env/bin/python /doors/hello.py --drop /nodes/3/door.sys` with the configured I/O channel. |
| DOOR32 | Run `C:\Doors\env\Scripts\python.exe C:\Doors\hello.py -d C:\Node3\door32.sys` with the socket inherited. A file alone cannot transfer the socket. |

For [DOORDROP.INI](../reference/control/connection.md#doordropini-sessions),
set `DOORDROP_INI` to the absolute path before starting the door. This also
works for paths longer than 59 bytes. Identity fields use UTF-8 even on
CP437 connections.

Use trusted BBS files and handles. `--local` ignores all drop files.
Otherwise `BBSDEV_DRP` takes precedence over a supplied path. The last
`-l`/`--local` or `-d`/`--drop` wins. `--silent` suppresses the local
name prompt and requests silent presentation. `-n`/`--node` supplies a
default from 1 to 65535. The launcher can override it. `-t`/`--time`
caps whole minutes through 1440, with zero disabling the cap.
`--telnet-binary` accepts `none`, `rx`, `tx` or `both` from the door's
perspective. Help exits with status 0 and invalid usage with status 2.

For custom arguments, parse the application's flags first.

```python
import argparse
from opendoors import Door

parser = argparse.ArgumentParser(add_help=False, allow_abbrev=False)
parser.add_argument("--title", default="Welcome")
options, remaining = parser.parse_known_args()
with Door.from_args(remaining, name="Greeting", version="1") as door:
    door.println(options.title)
```

Use `Door(local=True, silent=True)` to control startup directly. Options
include `drop`, `node`, `max_time`, `encoding`, `errors`, `registry`,
`log_file`, `notifications` and `telnet_binary`. Pass actual booleans for
`local`, `silent` and `notifications`. Parse configuration strings such as
`"false"` before constructing a door. Use `datetime.timedelta` for durations.
Paths accept path-like objects. V6 limits program name and
version to 39 CP437 bytes each, drop paths to 59 bytes and logs to 79
bytes. Use ASCII paths on Windows.

## Ownership and errors

Keep the door instance on the thread that entered the context. Leave the
`with` block to return to the BBS, or call `door.hangup()` to disconnect.
A native startup failure can exit the process. See [ownership and
errors](../reference/python/index.md#ownership-and-errors) for shutdown
and exception handling.

On Unix, pass `host_managed_sighup=True` when the application handles
`SIGHUP`. A listener thread can call the static
[`Door.notify_hangup()`](../reference/python/Door-notify_hangup.md)
without accessing the door instance.

## Asyncio

The same package provides [`AsyncDoor`](../reference/python/AsyncDoor.md).
Use one interface per process. Only entering an async session starts a worker.
On Unix, arrange for the host to handle `SIGHUP` before opening the door.
The example uses the Unix event loop's signal handler to report a disconnect.

```python
import asyncio
import os
import signal
from opendoors import AsyncDoor

async def main():
    loop = asyncio.get_running_loop()
    if os.name == "posix":
        loop.add_signal_handler(signal.SIGHUP, AsyncDoor.notify_hangup)
    try:
        async with AsyncDoor.from_args(name="Welcome") as door:
            await door.println("Press a key within five seconds.")
            try:
                key = await asyncio.wait_for(door.read_key(), timeout=5)
            except TimeoutError:
                await door.println("Time is up.")
            else:
                await door.println(f"You pressed {key}.")
    finally:
        if os.name == "posix":
            loop.remove_signal_handler(signal.SIGHUP)

asyncio.run(main())
```

Read properties with awaitable methods, for example `await door.user()`.
Operations are serialized through completion. A blocked read lets other
asyncio tasks run. To use the same door for a different operation, finish
or cancel the read first. The worker polls OpenDoors during unrelated
awaits, so time limits and inactivity warnings still apply.

## Moving from C

Use the [caller and clock properties](../reference/python/index.md#caller-and-clock)
instead of reading native globals. Python [screen coordinates](../reference/python/terminal.md#screen)
start at zero. Call `door.poll()` during long computations and drain
[notifications](../reference/python/services.md#notifications) if you
enable them.

## Read input and exchange bytes

Use [`read_event`](../reference/python/terminal.md#keyboard) for a key and
its source. For a protocol client, switch to [raw I/O](../reference/python/services.md#raw-transfers)
after completing or discarding partial text. Keep the entire exchange
inside `with door.suppress_unsolicited_output():`.

## Try the examples

The [scripts](https://github.com/RealDeuce/OpenDoors/tree/master/python/examples)
run directly with the installed package. From the repository root, use a
fresh working directory for the files each example creates.

```sh
mkdir -p build/python-demo
cd build/python-demo
python -I ../../python/examples/hello.py --local
python -I ../../python/examples/ski.py --local
python -I ../../python/examples/vote.py --local
```

### Grand Slalom

Press **Enter** to start, **Q** to steer left and **W** to steer right.
Stay between the banks. The course moves every 100 ms and narrows with
a beep every 100 frames. ANSI and AVATAR terminals show the block graphics.
ANSI also shows the skier's trail. Plain terminals use slashes and an
`o` for the skier.

Press **H** at the menu to see the top 15 scores and their local dates.
**E** returns to the BBS with exit status **10**, as in the C game.
The [shared Ski score file](examples.md#ski) uses the dated `SKI2`
format. Keep older `SKI1` scores and the C game's `skigame.dat` in a
separate directory. Python leaves incompatible files untouched.

### Vote

Press **A** to add a question. Enter up to 15 answers and finish with a
blank line. Choose whether callers can add their own answers, then
confirm the save. Press **V** to vote or **R** to review results.
Select a question with a single key from **1** through **9** or **A**
through **H**. Use **N** and **P** to change pages and **Q** to leave the
list. Type an answer number and press **Enter** to vote.

By default, callers can review only questions they have answered.
Put `ViewUnanswered Yes` in `door.cfg` to show all results. To supply
a custom main menu, use OpenDoors [menu files](../reference/python/Door-menu.md)
with the base name `VOTE`. At the main menu, **P** pages the operator,
**E** returns to the BBS and **H** asks for confirmation before hanging up.

Vote uses the [C example's records](examples.md#vote). Give simultaneous
callers distinct remote nodes and use the same
[reservation registry](../reference/python/services.md#shared-files).

### Other examples

Trivia needs the standard `sqlite3` module. It records scores for known
IDs in `trivia.sqlite` and offers guest play otherwise.
Binary requires a dedicated [ODBIN1 client](examples.md#binary).

## Work with snapshots and context managers

Use the [startup options](../reference/python/startup.md) as ordinary
keyword arguments. On Unix, local sessions recognize a UTF-8 character
locale unless you specify an encoding. The first nonempty setting among
`LC_ALL`, `LC_CTYPE` and `LANG` determines the default. Screen cells
still use CP437.

A property such as [user](../reference/python/Door-user.md) gives you a
frozen copy. Assign a changed copy to update the live record. The
[active drop format](../reference/python/Door-drop_file_info.md) determines
what the BBS can receive on shutdown.

```python
from dataclasses import replace
from datetime import timedelta
from opendoors import Door, Inactivity

with Door.from_args(inactivity=Inactivity(timedelta(minutes=5))) as door:
    if door.user.screen_length == 0:
        door.user = replace(door.user, screen_length=door.terminal.rows)
    door.println(f"Hello, {door.user.name}!")
```

For a [temporary window](../reference/python/Door-window.md),
[popup](../reference/python/Door-popup.md), [bitmap](../reference/python/Door-bitmap.md)
or [reservation](../reference/python/Door-reservation.md), use another
`with` block. The door stays available. Let each inner context finish
before leaving the session.

```python
from datetime import timedelta
from opendoors import Door, Rect

with Door.from_args(registry="game.syn") as door:
    if door.ansi and door.terminal.columns >= 32 and door.terminal.rows >= 6:
        with door.window(Rect(1, 1, 30, 5), "Scoreboard"):
            door.set_cursor(3, 3)
            with door.reservation("scores", timedelta(seconds=2)):
                with open("scores.dat", "ab") as scores:
                    scores.write(b"1\n")
            door.println("Score recorded")
            door.read_key()
```

For more examples see [configured.py](https://github.com/RealDeuce/OpenDoors/blob/master/python/examples/configured.py)
for configuration lines, [terminal.py](https://github.com/RealDeuce/OpenDoors/blob/master/python/examples/terminal.py)
for input deadlines, [operator.py](https://github.com/RealDeuce/OpenDoors/blob/master/python/examples/operator.py)
for callbacks and [bitmap.py](https://github.com/RealDeuce/OpenDoors/blob/master/python/examples/bitmap.py)
for local graphics. The [operations index](../reference/python/operations.md)
links to signatures, errors and examples by task.
