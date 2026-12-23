# `Bitmap.Present` (Go)

Display a complete indexed frame and its palette.

## Synopsis

```go
func (b *Bitmap) Present(frame *image.Paletted) error
```

## Description

Pass an `*image.Paletted` with the dimensions and exact palette count
requested at open. Nonzero origins and padded subimages work. The stride
must cover a row and the pixel slice must cover the last visible pixel.
Each visible index must refer to a non-nil palette entry. The binding uses
the high bytes of the premultiplied RGB values returned by `RGBA`. Use
opaque colors for predictable output. Padding bytes do not select colors.

## Return value

Nil after the backend consumes the pixels and palette. Both may be reused immediately. A rejected frame leaves the last good frame visible.

## Errors

Bad geometry, short storage, a nil color or an invalid index gives `ErrInvalidParameter`. Stride and buffer length must fit in 32 bits. A closing display can give `ErrNative`. All copies expire at the end of the bitmap callback (`ErrSessionEnded`).

## Example

Inside a 320×200 two-color bitmap callback use `image` and `image/color`.

```go
palette := color.Palette{color.Black, color.White}
img := image.NewPaletted(image.Rect(0, 0, 320, 200), palette)
for x := range 320 {
    img.SetColorIndex(x, 100, 1)
}
return b.Present(img)
```

## See also

[`Door.WithBitmap`](Door-WithBitmap.md),
[`Bitmap.Wait`](Bitmap-Wait.md),
[`od_local_bitmap_present`](../api/od_local_bitmap_present.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
