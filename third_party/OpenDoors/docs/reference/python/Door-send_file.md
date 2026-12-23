# `Door.send_file` (Python)

Display a file selected for the caller’s terminal.

## Synopsis

```python
door.send_file(path: str | os.PathLike[str]) -> None
```

## Description

Supply a nonempty path to a trusted file. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. A period in the last component selects an
explicit filename. Otherwise the native library tries `.rip`, `.avt`, `.ans` and
`.asc` in that order, skipping unsupported formats. For example, provide `WELCOME.ans`
and `WELCOME.asc` and request `WELCOME`. The automatic base path must fit in 1020
bytes.

The file can contain display and pause commands. To accept a selection before the file
finishes, use the hotkey menu method.

## Return value

Returns `None` on success.

## Errors

Bad paths can report `ValueError` or `UnicodeError`. Failure to open a file normally
reports `NativeError`. A successful return does not guarantee delivery.

## Example

`door` is inside its `with` block.

```python
door.send_file("WELCOME")
```

## See also

[`Door.menu`](Door-menu.md),
[`Door.write_emulated`](Door-write_emulated.md),
[`Door.terminal`](Door-terminal.md),
[`od_send_file`](../api/od_send_file.md),
[Python exceptions](index.md#ownership-and-errors)
