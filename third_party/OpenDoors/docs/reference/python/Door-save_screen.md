# `Door.save_screen` (Python)

Capture the entire session screen and display state.

## Synopsis

```python
door.save_screen() -> SavedScreen
```

## Description

The snapshot owns character and attribute bytes, cursor position, window boundaries,
current attribute and scrolling state. Remote sessions use the virtual screen, which
can be larger than the local display. A local snapshot records scrolling as enabled.
The binding queries the required size, so no caller-supplied buffer is needed.

Keep this opaque value inside the session. Capture again after a resize. It is
unsuitable for persistent storage or transfer to another door.

## Return value

A `SavedScreen` for this session.

## Errors

An unavailable screen or failed native capture can report `NativeError`. Stop if the
session ends instead of trying to restore an incomplete capture.

## Example

`door` is inside its `with` block.

```python
saved = door.save_screen()
door.println("Press a key to return")
door.read_key()
door.restore_screen(saved)
```

## See also

[`Door.restore_screen`](Door-restore_screen.md),
[`Door.terminal`](Door-terminal.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[`od_save_screen_ex`](../api/od_save_screen_ex.md),
[Python exceptions](index.md#ownership-and-errors)
