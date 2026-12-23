# `Door.launch_settings` (Python)

Effective paths, time cap and local launch flags.

## Synopsis

```python
door.launch_settings: LaunchSettings
```

Related types · [`LaunchSettings`](types.md#launchsettings)

## Description

Read the effective paths, local and silent flags, and maximum duration after the
launcher and configuration file have run. A discovered file need not appear in
`drop_file`. A zero cap becomes `None`, and the log path can be present even when
logging is disabled.

## Return value

The current `LaunchSettings` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
settings = door.launch_settings
if settings.max_time is not None:
    door.println(f"Session cap {settings.max_time}")
```

## See also

[`Door.drop_file_info`](Door-drop_file_info.md),
[`Door.program_info`](Door-program_info.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
