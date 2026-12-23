# `Door.write_emulated` (Python)

Interpret a trusted terminal display stream.

## Synopsis

```python
door.write_emulated(data: bytes, to: Destination = Destination.BOTH) -> None
```

## Description

Pass a NUL-free stream containing plain bytes, ANSI, AVATAR or supported BBS codes.
`Destination.BOTH` sends output to the caller and updates the virtual screen.
`Destination.LOCAL` affects only the local display and leaves a remote session’s
virtual screen unchanged. Control codes can substitute caller information or pause for
input. Keep untrusted text out of the stream.

## Return value

Returns `None` on success.

## Errors

Embedded NUL or an oversized stream reports `ValueError`. `Destination.REMOTE` reports
`Unsupported`. An operation that triggers native shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
door.write_emulated(b"\x1b[1;36mReady\x1b[0m")
```

## See also

[`Door.write_encoded`](Door-write_encoded.md),
[`Door.send_file`](Door-send_file.md),
[`Door.set_color`](Door-set_color.md),
[`od_disp_emu`](../api/od_disp_emu.md),
[Python exceptions](index.md#ownership-and-errors)
