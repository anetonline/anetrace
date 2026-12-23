# `Bitmap::close` (Rust)

Restore the operator text surface.

## Synopsis

```rust
pub fn close(self)
```

Related type · [`Bitmap`](types.md#bitmap)

## Description

Closing consumes the guard and returns the retained text cells, cursor and status area to the window. Dropping the guard has the same effect.

## Errors

V6 reports no close status. Automatic native shutdown also releases an open bitmap.

## Example

```rust
let image = door.open_bitmap(opendoors::BitmapMode::new(2, 2, 2))?;
image.close();
```

## See also

[`Door::open_bitmap`](Door-open_bitmap.md),
[`Bitmap::wait`](Bitmap-wait.md)
