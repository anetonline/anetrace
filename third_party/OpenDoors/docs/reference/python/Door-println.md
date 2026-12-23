# `Door.println` (Python)

Display literal text on both screens and end the line.

## Synopsis

```python
door.println(text: str = '') -> None
```

## Description

Pass a Python `str`. Use an f-string to insert values. The binding keeps any newline
characters already present. Omitting text writes a blank line. The call appends CR LF.

Percent signs and backticks in the result are literal. Control characters retain their
terminal effects. Text becomes CP437 screen cells. The native library performs any
UTF-8 wire conversion. Success cannot confirm delivery to the peer.

## Return value

Returns `None` on success.

## Errors

In strict mode, text outside CP437 reports `UnicodeError` before any part of this
display block is sent. Replacement mode writes `?` for each unavailable glyph. An
operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
score = 42
door.println(f"Score: {score}")
```

## See also

[`Door.print`](Door-print.md),
[`Door.write_encoded`](Door-write_encoded.md),
[`Door.set_color`](Door-set_color.md),
[`od_disp`](../api/od_disp.md),
[Python exceptions](index.md#ownership-and-errors)
