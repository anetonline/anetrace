# `Door.menu` (Python)

Display a file and wait for a valid hotkey.

## Synopsis

```python
door.menu(path: str | os.PathLike[str], choices: str) -> str | None
```

## Description

Supply a nonempty display path and a nonempty sequence of printable ASCII choices.
Omit the extension to select a compatible variant. A valid key can interrupt display
before the end of the file. Otherwise the call waits for a choice. Matching ignores
case and returns the spelling in the choices. The binding excludes Enter and other
controls even though the C menu can accept them. Use native path bytes on Unix and
ASCII paths on Windows. Embedded NULs are invalid.

## Return value

A one-character string or `None` when the file cannot open. Use the missing-file
result to draw a plain fallback menu.

## Errors

Invalid choices report `ValueError`. Other native failures can report `NativeError`.
Complete any partial character and consume any replayed key first. Otherwise the call
reports `Unsupported`. Clearing input explicitly discards both and all queued
type-ahead.

## Example

`door` is inside its `with` block.

```python
key = door.menu("MAIN", "PQ")
if key is None:
    door.print("Play or quit? [PQ] ")
    key = door.answer("PQ")
```

## See also

[`Door.send_file`](Door-send_file.md),
[`Door.answer`](Door-answer.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Python exceptions](index.md#ownership-and-errors)
