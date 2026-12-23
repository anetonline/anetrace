# `Door.answer` (Python)

Wait for a printable choice without echo.

## Synopsis

```python
door.answer(choices: str) -> str
```

## Description

Supply a nonempty sequence of printable ASCII characters (codes 32–126). The call
consumes keys until an ASCII character matches, ignoring case. Navigation keys and
unrelated characters are skipped. Enter cannot be included. Use a decoded key read to
implement a default on Enter. The call neither displays a prompt nor adds a newline.

## Return value

A one-character `str` using the first matching spelling in the choices. For `"YN"`,
pressing lowercase y returns uppercase Y.

## Errors

An empty set, control character or non-ASCII choice reports `ValueError`. Malformed
remote UTF-8 reports `UnicodeError` in strict mode. Replacement mode yields U+FFFD.
Carrier loss may report `Disconnected` or `SessionEnded` if the kernel has already
shut down.

## Example

`door` is inside its `with` block.

```python
door.print("Play again? [YN] ")
if door.answer("YN") == "Y":
    door.println("Starting")
```

## See also

[`Door.read_key`](Door-read_key.md),
[`Door.read_line`](Door-read_line.md),
[`Door.menu`](Door-menu.md),
[`od_get_input`](../api/od_get_input.md),
[Python exceptions](index.md#ownership-and-errors)
