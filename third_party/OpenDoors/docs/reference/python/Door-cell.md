# `Door.cell` (Python)

Read one character and attribute without moving the cursor.

## Synopsis

```python
door.cell(row: int, column: int) -> Cell
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The library decodes one
CP437 screen byte to a character even on a UTF-8 connection. The attribute is the byte
stored at that location, which can differ from the current drawing attribute. The read
leaves the character and attribute unchanged.

## Return value

A `Cell(character, attribute)` named tuple.

## Errors

A location outside the current window reports `ValueError`. Failure to read the screen
can report `NativeError`.

## Example

`door` is inside its `with` block.

```python
first = door.cell(0, 0)
door.set_attribute(first.attribute)
```

## See also

[`Door.cursor`](Door-cursor.md),
[`Door.set_attribute`](Door-set_attribute.md),
[`Door.save_screen`](Door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[Python exceptions](index.md#ownership-and-errors)
