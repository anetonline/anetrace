# `Door::request_status_redraw` (Rust)

Queue a complete status redraw.

## Synopsis

```rust
pub fn request_status_redraw(&mut self) -> Result<()>
```

## Description

V6 consumes the request on its next console kernel pass. Call `poll` to service that pass.

## Errors

Windows GUI, expanded consoles and Unix return `Error::Unsupported`. An ended session returns `Error::SessionEnded`.

## Example

```rust
door.request_status_redraw()?;
door.poll()?;
```

## See also

[`Door::force_status_update`](Door-force_status_update.md),
[`Door::status_redraw_pending`](Door-status_redraw_pending.md)
