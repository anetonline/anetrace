# `Door::run_program` (Rust)

Run a child program and wait for its exit status.

## Synopsis

```rust
pub fn run_program(&mut self, program: &Program) -> Result<i16>
```

Related type · [`Program`](types.md#program)

## Description

Build a [`Program`](Program-new.md) with individual arguments and an optional replacement environment. V6 suspends and restores resources and clears stale input. A nonzero status is a valid result. V6 narrows the result to a signed 16-bit value on Windows. A narrowed value of minus one is indistinguishable from failure.

## Errors

Invalid arguments and pending decoded input are rejected before launch. Launch failure returns `Error::Io` or a native diagnostic. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let child = Program::new("scoretool").args(["--report", "scores.dat"]);
let status = door.run_program(&child)?;
```

## See also

[`Door::launch_program`](Door-launch_program.md),
[`Door::set_spawn_freeze_time`](Door-set_spawn_freeze_time.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Rust errors](index.md#errors)
