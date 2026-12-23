# `Door.from_args` (Python)

Parse launch options and return an unopened context manager.

## Synopsis

```python
Door.from_args(
    argv: Sequence[str] | None = None, *,
    name: str = 'Door',
    version: str = '',
    errors: Literal["strict", "replace"] = 'strict',
    registry: str | os.PathLike[str] | None = None,
    log_file: str | os.PathLike[str] | None = None,
    notifications: bool = False,
    encoding: Encoding | None = None,
    **options
) -> Door
```

## Description

Pass a sequence without the script name or omit `argv` to use `sys.argv[1:]`. Keyword
settings, including [advanced options](startup.md), are forwarded to the constructor. The [launcher
options](../../guides/python.md#configure-the-launcher) determine local mode, drop
path, silent mode, node, time and Telnet fallback. The last local or drop option wins.
Parse application-specific flags first. Abbreviations are disabled. Use
[`USAGE`](types.md#usage) to include the launcher options in your own help.

## Return value

An unentered `Door`. Parsing consumes no native initialization attempt.

## Errors

Help raises `SystemExit(0)`. Invalid options, an empty drop path or out-of-range
values raise `SystemExit(2)`. Constructor errors still propagate. A successful parse
cannot guarantee that the launcher record can be opened.

## Example

An explicit argument list makes this example independent of the launcher.

```python
from opendoors import Door

args = ["--local", "--silent", "--time", "15"]
with Door.from_args(args, name="Quiz", version="1") as door:
    door.println("Welcome")
```

## See also

[`Door`](Door.md),
[`Door.close`](Door-close.md),
[`Door.telnet_binary`](Door-telnet_binary.md),
[Python exceptions](index.md#ownership-and-errors)
