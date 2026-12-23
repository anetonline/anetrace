# `Bitmap.Wait` (Go)

Read a key, pointer event or close request from the operator window.

## Synopsis

```go
func (b *Bitmap) Wait(timeout time.Duration) (BitmapEvent, bool, error)
```

## Description

Use zero to poll or `od.WaitForever` to wait indefinitely. Positive durations round up to milliseconds, up to 4,294,967,294 ms.

During a remote call, continue to read the caller through the door’s input
methods. The `Kind` field has type `od.BitmapEventKind` and determines which
fields of `od.BitmapEvent` to inspect.

| Kind | Relevant fields |
| --- | --- |
| `od.BitmapCharacter` | `Key.Rune` decoded from a CP437 byte. |
| `od.BitmapExtendedKey` | `Key.Code` and, for an unrecognized code, `Key.Scan`. |
| `od.BitmapMouseMove`, `od.BitmapMouseButton` | `Position` in logical pixels and the current `Buttons` mask. |
| `od.BitmapMouseWheel` | The same pointer data plus signed horizontal and vertical changes in `Wheel.X` and `Wheel.Y`. |
| `od.BitmapClose` | A single request to close. Return from the callback before presenting or waiting again. |

Outside the image, including letterbox margins, `Position` is `(-1, -1)`.
The `Buttons` field has type `od.MouseButtons`. Test a button with
`e.Buttons & od.MouseLeft != 0`. The other masks are `od.MouseMiddle`,
`od.MouseRight`, `od.MouseX1` and `od.MouseX2`.

## Return value

A `BitmapEvent`, true and nil on input. Expiry gives a zero event, false and nil.

## Errors

An invalid duration gives `ErrInvalidParameter`. Waiting after a close request can give `ErrNative`. All copies expire at the end of the bitmap callback (`ErrSessionEnded`).

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `b` inside the callback passed to [Door.WithBitmap](Door-WithBitmap.md).

```go
for {
    e, ok, err := b.Wait(od.WaitForever)
    if err != nil {
        return err
    }
    if ok && (e.Kind == od.BitmapClose || e.Kind == od.BitmapCharacter) {
        return nil
    }
}
```

## See also

[`Door.WithBitmap`](Door-WithBitmap.md),
[`Bitmap.Present`](Bitmap-Present.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`od_local_bitmap_wait`](../api/od_local_bitmap_wait.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
