# `Bitmap::present` (Rust)

Display an indexed frame.

## Synopsis

```rust
pub fn present(&mut self, pixels: &[u8], stride: u32, palette: &[[u8; 3]]) -> Result<()>
```

Related type · [`Bitmap`](types.md#bitmap)

## Description

Supply top-to-bottom rows. Stride includes padding, which is ignored. The buffer needs at least `(height - 1) * stride + width` bytes. Each visible index selects a red, green and blue triple. V6 finishes copying before return. Both slices can be reused immediately.

## Errors

Invalid geometry, length, color count or index reports `Error::InvalidParameter` without replacing the frame. Presentation after a close event reports a native failure.

## Example

```rust
let mut image = door.open_bitmap(opendoors::BitmapMode::new(2, 2, 2))?;
image.present(&[0, 1, 99, 1, 0], 3, &[[0, 0, 0], [0, 255, 0]])?;
```

## See also

[`Door::open_bitmap`](Door-open_bitmap.md),
[`Bitmap::wait`](Bitmap-wait.md)
