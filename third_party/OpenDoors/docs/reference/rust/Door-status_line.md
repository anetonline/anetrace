# `Door::status_line` (Rust)

Read the stored display selection.

## Synopsis

```rust
pub fn status_line(&mut self) -> Result<StatusLine>
```

Related type · [`StatusLine`](types.md#statusline)

## Description

The native field records the last selected display. Its initial value on hosts without a console is not a capability probe.

## Errors

An ended session returns `Error::SessionEnded`.

## Example

```rust
let current = door.status_line()?;
```

## See also

[`Door::set_status_line`](Door-set_status_line.md)
