# `Program::args` (Rust)

Append a sequence of literal arguments.

## Synopsis

```rust
pub fn args(self, values: impl IntoIterator<Item = impl Into<OsString>>) -> Self
```

Related type · [`Program`](types.md#program)

## Description

Arguments retain their order, including empty strings. Argument zero is supplied separately.

## Errors

Validation occurs on launch. Native strings must contain no NUL and use ASCII on Windows.

## Example

```rust
let program = Program::new("scoretool").args(["--title", "June scores"]);
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::launch_program`](Door-launch_program.md)
