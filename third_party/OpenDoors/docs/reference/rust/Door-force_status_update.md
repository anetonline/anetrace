# `Door::force_status_update` (Rust)

Run the console kernel for an incremental update.

## Synopsis

```rust
pub fn force_status_update(&mut self) -> Result<()>
```

## Description

For an active display the selected personality receives its update operation. This can also service other cooperative events.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. GUI and expanded displays do not support status selection.

## Example

```rust
door.force_status_update()?;
```

## See also

[`Door::request_status_redraw`](Door-request_status_redraw.md),
[`Door::poll`](Door-poll.md)
