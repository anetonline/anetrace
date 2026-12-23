# `DoorBuilder::disable_dtr_command` (Rust)

Set the exit modem command.

## Synopsis

```rust
pub fn disable_dtr_command(mut self, command: impl Into<String>) -> Self
```

## Description

An empty string selects the V6 default. The value is used for modem cleanup when the session policy permits it.

## Errors

Initialization validates the 39-byte CP437 limit and rejects embedded NUL.

## Example

```rust
let builder = Door::builder().disable_dtr_command("~+++~AT&D0|ATO|");
```

## See also

[`Door::set_disable_dtr_command`](Door-set_disable_dtr_command.md),
[`Door::set_dtr`](Door-set_dtr.md)
