# `Door.spawn_freeze_time` (Python)

Whether a waited child freezes the caller clock.

## Synopsis

```python
door.spawn_freeze_time: bool
door.spawn_freeze_time = value
```

## Description

Assign a Boolean to select whether the caller clock freezes during a waited child.
The Unix shell path through `run_command()` bypasses this setting. It has no effect
on a background launch.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.spawn_freeze_time = True
```

## See also

[`Door.run_program`](Door-run_program.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
