# `Door.file_display` (Python)

File paging, controls, modem simulation and listing colors.

## Synopsis

```python
door.file_display: FileDisplay
door.file_display = value
```

Related types · [`FileDisplay`](types.md#filedisplay)

## Description

Assign a modified snapshot to change paging, pause and stop controls, RemoteAccess
code handling, modem simulation or listing attributes. Initial values can reflect
launcher preferences. Use `replace` again for nested colors.

## Return value

The current `FileDisplay` value.

## Errors

Supply `FileDisplay` with Boolean switches and five unsigned attribute bytes. Invalid
fields are rejected before the new settings are applied.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace

display = door.file_display
colors = replace(display.colors, title=14)
door.file_display = replace(display, colors=colors, page_pausing=False)
```

## See also

[`Door.list_files`](Door-list_files.md),
[`od_list_files`](../api/od_list_files.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
