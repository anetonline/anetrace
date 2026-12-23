# `BitmapMode::aspect` (Rust)

Choose an image aspect ratio.

## Synopsis

```rust
pub const fn aspect(self, width: u32, height: u32) -> Self
```

Related type · [`BitmapMode`](types.md#bitmapmode)

## Description

The display fits the requested width-to-height ratio into the operator window. Logical pixel dimensions stay the same.

## Errors

Both parts must be positive when opening the mode.

## Example

```rust
let mode = opendoors::BitmapMode::new(320, 200, 16).aspect(4, 3);
```

## See also

[`BitmapMode::new`](BitmapMode-new.md),
[`Door::open_bitmap`](Door-open_bitmap.md)
