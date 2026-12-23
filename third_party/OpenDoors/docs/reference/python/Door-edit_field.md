# `Door.edit_field` (Python)

Edit a formatted byte field and return the text and navigation action.

## Synopsis

```python
door.edit_field(
    format: str, initial: bytes | None = None, options: FieldOptions = FieldOptions()
) -> EditedField
```

Related types · [`EditedField`](types.md#editedfield) · [`FieldOptions`](types.md#fieldoptions)

## Description

Use the [native format grammar](../api/od_edit_str.md#format-string) for up to 80
positions, counting quoted literals. Supply initial bytes to edit or omit them for a
new value. V6 truncates initial contents to the width. Escape restores the starting
value when cancellation is allowed. Password masking affects display only. See
[all switches](types.md#fieldoptions).

Use `FieldOptions(cp437=True)` for Latin letters and case conversion.
Greek letters and drawing characters can be entered in `*` positions.
Use `FieldOptions(unrestricted=True)` to accept non-C0 bytes unchanged in
every editable position. Both modes map remote UTF-8 input to CP437 on
UTF-8 connections. See the [native byte classes](../api/od_edit_str.md#eight-bit-input).

## Return value

An `EditedField` containing bytes and an `EditAction` of ACCEPTED, CANCELLED,
PREVIOUS or NEXT.

## Errors

The field and trailing working cell must fit before the final column. Empty or
oversized formats, bad positions and embedded NUL are invalid. The format and mask
use CP437. Finish partial input first.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import EditAction, FieldOptions

options = FieldOptions(row=2, column=4, allow_cancel=True)
field = door.edit_field("###'-'####", options=options)
if field.action is EditAction.ACCEPTED:
    number = field.bytes
```

## See also

[`Door.read_line_bytes`](Door-read_line_bytes.md),
[`Door.edit_multiline`](Door-edit_multiline.md),
[`od_edit_str`](../api/od_edit_str.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
