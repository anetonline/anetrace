# `Door.config_file` (Python)

Selected configuration path, if enabled.

## Synopsis

```python
door.config_file: pathlib.Path | None
```

## Description

Configuration processing is off by default. Pass `config_file=True` for optional
door.cfg or a path for required configuration. This reports the selected name even
when an optional file was absent.

## Return value

A `pathlib.Path`, or `None` when configuration is disabled.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
path = door.config_file
if path is not None:
    print(path)
```

## See also

[`Door.config_keyword`](Door-config_keyword.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
