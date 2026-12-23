# `BitmapMode::new` (Rust)

Describe a local indexed image.

## Synopsis

```rust
pub const fn new(width: u32, height: u32, colors: u16) -> Self
```

Related type · [`BitmapMode`](types.md#bitmapmode)

## Description

Width and height count logical pixels. Each pixel occupies one byte and the palette holds 1 through 256 RGB triples. The default aspect ratio uses the logical dimensions.

## Errors

Construction is infallible. Opening checks dimensions and palette size.

## Example

```rust
let mode = opendoors::BitmapMode::new(160, 100, 4);
```

## See also

[`BitmapMode::aspect`](BitmapMode-aspect.md),
[`Door::open_bitmap`](Door-open_bitmap.md)
