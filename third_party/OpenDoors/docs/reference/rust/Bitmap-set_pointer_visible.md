# `Bitmap::set_pointer_visible` (Rust)

Control pointer visibility over the image.

## Synopsis

```rust
pub fn set_pointer_visible(&mut self, visible: bool) -> Result<()>
```

Related type · [`Bitmap`](types.md#bitmap)

## Description

The pointer begins visible. Hiding it leaves all mouse events enabled. Returning to text restores the pointer.

## Errors

A backend without pointer control reports `Error::Unsupported`. A closing window or failed update reports `Error::Native`.

## Example

```rust
let mut image = door.open_bitmap(opendoors::BitmapMode::new(2, 2, 2))?;
image.set_pointer_visible(false)?;
```

## See also

[`Bitmap::wait`](Bitmap-wait.md),
[`Bitmap::close`](Bitmap-close.md)
