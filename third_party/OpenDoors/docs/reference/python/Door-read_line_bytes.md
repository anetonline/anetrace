# `Door.read_line_bytes` (Python)

Echo bytes in the inclusive range. Enter completes and Backspace erases.

## Synopsis

```python
door.read_line_bytes(capacity: int, minimum: int = 0, maximum: int = 255) -> bytes
```

## Description

The bounds are inclusive. Excess and out-of-range input is ignored. Backspace erases
one byte. CR finishes and echoes CR LF. LF is discarded. Accepted NUL and high bytes
survive. Use `read_line()` for decoded text or LF-only input.

## Return value

A `bytes` value without the terminating CR.

## Errors

Capacity must be 1–2,147,483,647. Bounds must be ordered bytes. An unfinished decoded
character raises `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.print("Number ")
digits = door.read_line_bytes(4, ord("0"), ord("9"))
```

## See also

[`Door.read_key_byte`](Door-read_key_byte.md),
[`Door.read_line`](Door-read_line.md),
[`Door.edit_field`](Door-edit_field.md),
[`od_input_str`](../api/od_input_str.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
