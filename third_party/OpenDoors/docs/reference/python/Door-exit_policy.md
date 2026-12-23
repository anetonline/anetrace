# `Door.exit_policy` (Python)

Exit codes and automatic termination policy.

## Synopsis

```python
door.exit_policy: ExitPolicy
door.exit_policy = value
```

Related types · [`ExitPolicy`](types.md#exitpolicy)

## Description

Assign `ExitPolicy` to choose automatic termination and the seven native exit codes.
The default leaves Python in control on ordinary automatic shutdown. Fatal startup
errors can still exit. Turning on `terminate_on_automatic_exit` lets V6 terminate
inside a call, bypassing Python cleanup.

## Return value

The current `ExitPolicy` value.

## Errors

Exit levels are unsigned bytes. A live policy change cannot affect startup failures
that have already occurred.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace

door.exit_policy = replace(door.exit_policy, terminate_on_automatic_exit=False)
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
