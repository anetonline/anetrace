# `Door::spawn_freeze_time` (Rust)

Read the time accounting policy for waited children.

## Synopsis

```rust
pub fn spawn_freeze_time(&mut self) -> Result<bool>
```

## Description

A true flag asks OpenDoors to pause its time deductions while waiting. The Unix shell path and asynchronous launches bypass this setting.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let freeze = door.spawn_freeze_time()?;
```

## See also

[`Door::set_spawn_freeze_time`](Door-set_spawn_freeze_time.md),
[`Door::run_program`](Door-run_program.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Rust errors](index.md#errors)
