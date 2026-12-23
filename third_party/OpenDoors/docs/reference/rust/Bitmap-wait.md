# `Bitmap::wait` (Rust)

Read an operator event.

## Synopsis

```rust
pub fn wait(&mut self, wait: InputWait) -> Result<Option<BitmapEvent>>
```

Related types · [`Bitmap`](types.md#bitmap) · [`BitmapEvent`](types.md#bitmapevent) · [`InputWait`](types.md#inputwait)

## Description

`Poll`, `Forever` and `Timeout(duration)` select immediate, infinite or bounded waits. `Until(deadline)` computes a relative timeout at entry using the session clock. None means no event. `Key` contains a `ByteKey`. `Mouse` provides `Move`, `Button` or a `Wheel` with signed horizontal and vertical deltas. Held buttons include left, middle, right and both side buttons. Position is a zero-based pixel pair or None outside the image. Release the bitmap on `Close`.

## Errors

Overlong finite waits report `Error::InvalidParameter`. Waiting again after close reports `Error::Native`. A session ending in the kernel reports `Error::SessionEnded`.

## Example

```rust
let mut image = door.open_bitmap(opendoors::BitmapMode::new(2, 2, 2))?;
let event = image.wait(opendoors::InputWait::Poll)?;
```

## See also

[`Bitmap::door`](Bitmap-door.md),
[`Bitmap::close`](Bitmap-close.md),
[`Door::elapsed`](Door-elapsed.md)
