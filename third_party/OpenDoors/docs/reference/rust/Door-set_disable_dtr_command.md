# `Door::set_disable_dtr_command` (Rust)

Replace the exit modem command.

## Synopsis

```rust
pub fn set_disable_dtr_command(&mut self, command: &str) -> Result<()>
```

## Description

This changes the command used during modem cleanup. To change DTR immediately use `set_dtr`.

## Errors

Reports a closed session, encoding failure, embedded NUL or more than 39 encoded bytes. Validation leaves the old command intact.

## Example

```rust
door.set_disable_dtr_command("~+++~AT&D0|ATO|")?;
```

## See also

[`Door::communications`](Door-communications.md),
[`Door::set_dtr`](Door-set_dtr.md),
[`DoorBuilder::disable_dtr_command`](DoorBuilder-disable_dtr_command.md)
