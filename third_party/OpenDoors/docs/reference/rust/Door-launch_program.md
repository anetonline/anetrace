# `Door::launch_program` (Rust)

Start a child without waiting for it to finish.

## Synopsis

```rust
pub fn launch_program(&mut self, program: &Program) -> Result<()>
```

Related type · [`Program`](types.md#program)

## Description

Successful launch yields `()`. The child may outlive the session. Both
platforms use the native OpenDoors launcher. Unix reaps an intermediate
process. On Windows, OpenDoors quotes the arguments and closes the process
handle before returning. Use an updated Windows SDK or the bundled library
to pick up the handle cleanup fix.

## Errors

Invalid arguments and launch failures return errors. Success cannot report the later exit status. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let child = Program::new("scoretool").arg("--refresh");
door.launch_program(&child)?;
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::run_command`](Door-run_command.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Rust errors](index.md#errors)
