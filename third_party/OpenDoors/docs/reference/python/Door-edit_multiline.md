# `Door.edit_multiline` (Python)

Edit a byte document, optionally calling menu on Escape or Ctrl-Z.

## Synopsis

```python
door.edit_multiline(
    initial: bytes = b'', options: MultilineOptions = MultilineOptions(),
    menu: Callable[[bytes], MenuAction] | None = None
) -> EditedText
```

Related types · [`EditedText`](types.md#editedtext) · [`MenuAction`](types.md#menuaction) · [`MultilineOptions`](types.md#multilineoptions)

## Description

Use `MultilineOptions(cp437=True)` to allow all high bytes as text.
This maps remote UTF-8 input to CP437 on UTF-8 connections. The returned
buffer contains CP437 bytes. Editing commands still apply.

Escape and Ctrl-Z finish with the current text. If given, `menu(data)` receives a
copy of the current bytes at either exit key. Return RESUME to keep editing or EXIT
to finish. This callback can use ordinary door I/O. Restore any overwritten cells
before resuming. PARAGRAPHS wraps for display, LINES stores wrapped breaks,
NO_WORD_WRAP keeps explicit breaks and FTSC hides control lines.

## Return value

An `EditedText` with final bytes and usable capacity, excluding the terminator.

## Errors

Use ANSI or AVATAR and an area at least two cells wide and high within the active
window. Initial bytes must fit capacity without NUL. Allocation including the
terminator must fit 32 bits. Nested editing or partial input raises `Unsupported`.
Callback errors propagate after editor cleanup.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import MenuAction, MultilineOptions, Rect

def finish(data: bytes) -> MenuAction:
    print(f"Edited {len(data)} bytes")
    return MenuAction.EXIT

options = MultilineOptions(area=Rect(1, 1, 60, 12), grow=True)
document = door.edit_multiline(options=options, menu=finish)
```

## See also

[`Door.edit_field`](Door-edit_field.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
