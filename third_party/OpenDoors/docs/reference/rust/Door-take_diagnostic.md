# `Door::take_diagnostic` (Rust)

Read and clear the native diagnostic.

## Synopsis

```rust
pub fn take_diagnostic(&mut self) -> Result<Option<i16>>
```

## Description

Returns the previous signed V6 diagnostic, or `None` for zero. Each operation still reports its own result.

## Errors

Returns `SessionEnded` after shutdown.

## Example

```rust
let previous = door.take_diagnostic()?;
```

## See also

[`Door::last_diagnostic`](Door-last_diagnostic.md)
