# `Door.repeat` (Python)

Display a character up to 255 times.

## Synopsis

```python
door.repeat(character: str, count: int) -> None
```

## Description

The character must fit a CP437 cell even on UTF-8 connections. Supply 0–255 copies.
Zero does nothing. AVATAR can use a repeat command. Prefer printable characters
because local output can stop at NUL.

## Return value

Returns `None` on success.

## Errors

Invalid counts or a string of the wrong length are rejected. Strict encoding raises
`UnicodeError` for an unrepresentable character. Replacement mode uses a question
mark.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.repeat("─", 40)
```

## See also

[`Door.print`](Door-print.md),
[`Door.write_encoded`](Door-write_encoded.md),
[`od_repeat`](../api/od_repeat.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
