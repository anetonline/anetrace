# `Door::set_spawn_freeze_time` (Rust)

Choose how waited child programs affect the caller’s remaining time.

## Synopsis

```rust
pub fn set_spawn_freeze_time(&mut self, freeze: bool) -> Result<()>
```

## Description

Set true to suspend V6 time charges during a waited program. This leaves independent launcher deadlines in place. The Unix shell path and asynchronous launches bypass this setting.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_spawn_freeze_time(true)?;
```

## See also

[`Door::spawn_freeze_time`](Door-spawn_freeze_time.md),
[`Door::run_program`](Door-run_program.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Rust errors](index.md#errors)
