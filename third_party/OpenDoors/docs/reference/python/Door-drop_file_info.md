# `Door.drop_file_info` (Python)

Active drop-file format and extended record indicators.

## Synopsis

```python
door.drop_file_info: DropFileInfo
```

Related types · [`DropFileInfo`](types.md#dropfileinfo)

## Description

The format identifies the reader that supplied the session. Inspect `extended` and
`remote_access` to distinguish binary layouts. Future unknown format values are
preserved as integers. Persistence of caller edits depends on this format.

## Return value

The current `DropFileInfo` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
info = door.drop_file_info
if info.extended:
    print(info.format)
```

## See also

[`Door.user`](Door-user.md),
[`Door.system`](Door-system.md),
[`od_init`](../api/od_init.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
