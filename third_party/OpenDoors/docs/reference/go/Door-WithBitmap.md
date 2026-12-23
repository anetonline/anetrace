# `Door.WithBitmap` (Go)

Temporarily switch the operator window to indexed graphics.

## Synopsis

```go
func (d *Door) WithBitmap(mode BitmapMode, work func(*Bitmap) error) error
```

## Description

Use a window-capable SDK with the `opendoors_system` build tag. A local
or remote session can use the operator window. The remote display remains
a terminal. Supported backends include in-process X11, Wayland and Windows console GDI. A silent or console-only session has no bitmap window.

| BitmapMode field | Meaning |
| --- | --- |
| `Size image.Point` | Positive logical width and height in pixels. The product must fit in an unsigned 32-bit value. |
| `Aspect image.Point` | Desired display proportions. Leave both components zero to use `Size`, or supply two positive values. Each component must fit in 32 bits. |
| `Colors int` | Palette size, 1–256. Each pixel stores a zero-based index. |

One bitmap can be active at a time. Use the handle only during the callback. All copies expire together. Return from the callback to close
the bitmap and restore the text surface, cursor and status line. Cleanup
also runs on panic. A session exit closes the display itself.

## Return value

The callback error, or the open error if the callback could not start.

## Errors

Invalid dimensions, palette size or a nil callback give `ErrInvalidParameter`. An unavailable backend gives `ErrUnsupported`. Opening a second bitmap or native setup failure can give `ErrNative`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Inside the session callback use `image`, `image/color` and `time` from the standard library.

```go
mode := od.BitmapMode{Size: image.Pt(320, 200), Aspect: image.Pt(4, 3), Colors: 2}
return d.WithBitmap(mode, func(b *od.Bitmap) error {
    img := image.NewPaletted(image.Rect(0, 0, 320, 200),
        color.Palette{color.Black, color.White})
    img.SetColorIndex(160, 100, 1)
    if err := b.Present(img); err != nil {
        return err
    }
    _, _, err := b.Wait(2 * time.Second)
    return err
})
```

## See also

[`Bitmap.Present`](Bitmap-Present.md),
[`Bitmap.Wait`](Bitmap-Wait.md),
[`Bitmap.SetPointerVisible`](Bitmap-SetPointerVisible.md),
[`od_local_bitmap_open`](../api/od_local_bitmap_open.md),
[`od_local_bitmap_close`](../api/od_local_bitmap_close.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
