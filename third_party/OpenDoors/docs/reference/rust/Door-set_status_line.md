# `Door::set_status_line` (Rust)

Select a status display.

## Synopsis

```rust
pub fn set_status_line(&mut self, line: StatusLine) -> Result<()>
```

Related type · [`StatusLine`](types.md#statusline)

## Description

Choose `Normal`, `Alternate1` through `Alternate7` or `Hidden`. V6 ignores changes while status updates are disabled by the session policy.

## Errors

Windows GUI, expanded consoles and Unix return `Error::Unsupported`. An ended session returns `Error::SessionEnded`.

## Example

```rust
door.set_status_line(opendoors::StatusLine::Hidden)?;
```

## See also

[`Door::status_line`](Door-status_line.md),
[`Door::request_status_redraw`](Door-request_status_redraw.md)
