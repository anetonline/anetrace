# `Door::status_redraw_pending` (Rust)

Check the queued full redraw flag.

## Synopsis

```rust
pub fn status_redraw_pending(&mut self) -> Result<bool>
```

## Description

Reading this flag leaves the request intact. A hidden display or disabled updates can prevent visible changes.

## Errors

An ended session returns `Error::SessionEnded`.

## Example

```rust
let pending = door.status_redraw_pending()?;
```

## See also

[`Door::request_status_redraw`](Door-request_status_redraw.md)
