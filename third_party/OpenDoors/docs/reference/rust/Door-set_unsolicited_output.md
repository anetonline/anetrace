# `Door::set_unsolicited_output` (Rust)

Set the unsolicited output policy and return the previous setting.

## Synopsis

```rust
pub fn set_unsolicited_output(&mut self, enabled: bool) -> Result<bool>
```

## Description

Disabling output defers kernel messages and operator requests. Explicit writes and callbacks remain active. Enabling output can run the kernel immediately. For temporary changes use the scoped helper so the previous policy is restored on errors and unwinding.

## Errors

Restoring output can trigger native shutdown and return `Error::SessionEnded`. Other native errors carry the diagnostic code.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let previous = door.set_unsolicited_output(false)?;
door.set_unsolicited_output(previous)?;
```

## See also

[`Door::with_unsolicited_output_disabled`](Door-with_unsolicited_output_disabled.md),
[`Door::suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Rust errors](index.md#errors)
