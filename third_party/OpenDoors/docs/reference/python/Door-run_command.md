# `Door.run_command` (Python)

Run trusted native command text and wait.

## Synopsis

```python
door.run_command(command: str) -> None
```

## Description

Unix invokes the system shell. Windows splits at the first space and forwards the
remainder as a command tail. Keep caller data out of command text. Prefer
`run_program()` for paths with spaces, literal arguments or exit status.

## Return value

Returns `None` on success.

## Errors

NUL is invalid. Windows requires ASCII. Unix reports shell status 127 as a launch
failure. Ordinary nonzero child status can still be successful.

## Example

Inside an active `Door` context, with the session named `door`.

```python
import os

if os.name == "posix":
    door.run_command("echo finished >> local.log")
```

## See also

[`Door.run_program`](Door-run_program.md),
[`Door.spawn_freeze_time`](Door-spawn_freeze_time.md),
[`od_spawn`](../api/od_spawn.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
