# `Bitmap.SetPointerVisible` (Go)

Show or hide the OS pointer over the bitmap.

## Synopsis

```go
func (b *Bitmap) SetPointerVisible(visible bool) error
```

## Description

The pointer starts visible. Pass false to draw your own cursor in the
frame. Movement, buttons and wheel events continue to arrive. The OS
pointer remains available over the title bar and borders. Closing the
bitmap restores the text display’s pointer.

## Return value

Nil when the backend accepts the visibility request.

## Errors

Unsupported pointer control gives `ErrUnsupported`. A closing window or display failure can give `ErrNative`. All copies expire at the end of the bitmap callback (`ErrSessionEnded`).

## Example

Use `b` inside the callback passed to [Door.WithBitmap](Door-WithBitmap.md).

```go
if err := b.SetPointerVisible(false); err != nil {
    return err
}
_, _, err := b.Wait(time.Second)
return err
```

## See also

[`Bitmap.Wait`](Bitmap-Wait.md),
[`Bitmap.Present`](Bitmap-Present.md),
[`od_local_bitmap_set_pointer_visible`](../api/od_local_bitmap_set_pointer_visible.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
