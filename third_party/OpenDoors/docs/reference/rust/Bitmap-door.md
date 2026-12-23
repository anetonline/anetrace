# `Bitmap::door` (Rust)

Temporarily borrow the session while graphics are active.

## Synopsis

```rust
pub fn door(&mut self) -> &mut Door
```

Related type · [`Bitmap`](types.md#bitmap)

## Description

Use ordinary door input and output to communicate with a remote caller. The bitmap has its own queue for operator events.

## Errors

Borrowing cannot fail. Individual session calls can report shutdown.

## Example

```rust
let mut image = door.open_bitmap(opendoors::BitmapMode::new(2, 2, 2))?;
image.door().println("Operator display active.")?;
```

## See also

[`Bitmap::wait`](Bitmap-wait.md),
[`Door::open_bitmap`](Door-open_bitmap.md)
