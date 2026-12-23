# `Door.write_encoded` (Python)

Display a counted buffer of CP437 bytes.

## Synopsis

```python
door.write_encoded(data: bytes, to: Destination = Destination.BOTH) -> None
```

## Description

Choose `Destination.BOTH` to update the screen model and send to the caller, or
`Destination.REMOTE` to suppress the local echo and screen update. The buffer can
contain NUL. Ordinary controls affect the display but the model does not interpret
ANSI sequences on this path. Use the emulation method for terminal commands.

Outgoing UTF-8 conversion and Telnet framing still apply. Success gives neither a
delivery acknowledgment nor a resume offset. Use raw I/O for byte protocols.

## Return value

Returns `None` on success.

## Errors

`Destination.LOCAL` reports `Unsupported`. A remote-only write in a local session
reports `Unsupported`. A count exceeding the native signed integer range reports
`ValueError`. Pass `bytes`, since `bytearray` raises `TypeError`.

## Example

`door` is inside its `with` block.

```python
door.write_encoded(b"A\x00B")
```

## See also

[`Door.write_emulated`](Door-write_emulated.md),
[`Door.write_raw`](Door-write_raw.md),
[`Door.print`](Door-print.md),
[`od_disp`](../api/od_disp.md),
[Python exceptions](index.md#ownership-and-errors)
