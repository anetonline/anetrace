# `Door::last_diagnostic` (Rust)

Inspect the native diagnostic slot.

## Synopsis

```rust
pub fn last_diagnostic(&mut self) -> Result<Option<i16>>
```

## Description

Zero maps to `None`. This is a transient observation. A call may leave the previous code intact or overwrite it during cleanup. Use each operation’s own result for error handling.

## Errors

An ended session reports `Error::SessionEnded`.

## Example

```rust
let code = door.last_diagnostic()?;
```

## See also

[`Door::poll`](Door-poll.md)
