# `Door::open_bitmap` (Rust)

Open indexed graphics on the operator display.

## Synopsis

```rust
pub fn open_bitmap(&mut self, mode: BitmapMode) -> Result<Bitmap<'_>>
```

Related types · [`Bitmap`](types.md#bitmap) · [`BitmapMode`](types.md#bitmapmode)

## Description

The guard borrows the session and restores the text surface on drop, including during unwinding. One bitmap can be active. X11, Wayland and Windows GDI can provide this display in local or remote sessions. The caller keeps using the terminal. Silent mode and builds without a graphical display cannot open bitmaps.

## Errors

`Error::Unsupported` permits a text fallback. Invalid dimensions, palette size or aspect ratio return `Error::InvalidParameter`. A second open or display failure reports `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mode = opendoors::BitmapMode::new(2, 2, 2);
let mut image = door.open_bitmap(mode)?;
image.present(&[0, 1, 1, 0], 2, &[[0, 0, 0], [255, 255, 255]])?;
let _event = image.wait(opendoors::InputWait::Poll)?;
image.close();
```

## See also

[`Door::terminal`](Door-terminal.md),
[`od_local_bitmap_open`](../api/od_local_bitmap_open.md),
[Rust errors](index.md#errors)
