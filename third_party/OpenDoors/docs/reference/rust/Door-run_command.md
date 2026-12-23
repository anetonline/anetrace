# `Door::run_command` (Rust)

Run trusted, preformatted command text and wait for completion.

## Synopsis

```rust
pub fn run_command(&mut self, command: impl AsRef<OsStr>) -> Result<()>
```

## Description

Unix invokes the system shell. Windows splits the program at the first space and forwards the preformatted tail. Use [`run_program`](Door-run_program.md) for individual literal arguments or paths with spaces. Keep caller-supplied data out of command text. Ordinary nonzero child statuses still indicate a successful launch.

## Errors

A command containing NUL is invalid. Windows requires ASCII and may clear queued input. Unix reports shell exit status 127 as a launch failure. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
#[cfg(unix)]
door.run_command("true")?;
#[cfg(windows)]
door.run_command("cmd.exe /c exit 0")?;
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::spawn_freeze_time`](Door-spawn_freeze_time.md),
[`od_spawn`](../api/od_spawn.md),
[Rust errors](index.md#errors)
