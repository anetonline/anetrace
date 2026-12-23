# `Door.hotkey_menu` (Python)

Accept a single-byte choice during display or optionally wait afterwards.

## Synopsis

```python
door.hotkey_menu(path: Path, choices: bytes, *, wait: bool = True) -> int | MenuResult
```

Related types · [`MenuResult`](types.md#menuresult)

## Description

Accept byte choices during file output. With `wait=True`, keep waiting after the last
line. Pass `wait=False` for display only if no choice arrives. File selection follows
`send_file`. Enter is CR. High bytes are allowed.

## Return value

The selected integer byte in the supplied case, `MenuResult.MISSING` if the file
cannot open or `MenuResult.DISPLAYED` after display without selection.

## Errors

NUL is invalid. Waiting requires at least one non-LF choice. File display can fail if
a decoded character is incomplete.

## Example

Inside an active `Door` context, with the session named `door`.

```python
result = door.hotkey_menu("main", b"PQ", wait=False)
if result == ord("P"):
    door.println("Play")
```

## See also

[`Door.answer_byte`](Door-answer_byte.md),
[`Door.menu`](Door-menu.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
