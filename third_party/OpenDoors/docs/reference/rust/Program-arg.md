# `Program::arg` (Rust)

Append one literal argument.

## Synopsis

```rust
pub fn arg(self, value: impl Into<OsString>) -> Self
```

Related type · [`Program`](types.md#program)

## Description

Spaces and quotes belong to this argument. Leave quoting to the launcher.

## Errors

Validation occurs on launch. Native strings must contain no NUL and use ASCII on Windows.

## Example

```rust
let program = Program::new("scoretool").arg("June scores");
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::launch_program`](Door-launch_program.md)
