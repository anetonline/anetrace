# `Program::new` (Rust)

Create a child program description.

## Synopsis

```rust
pub fn new(path: impl Into<OsString>) -> Self
```

Related type · [`Program`](types.md#program)

## Description

Pass an executable name or path. Bare names use platform search rules, which may include the current directory. An absolute path avoids this lookup. The child inherits the environment unless replaced.

## Errors

Validation occurs on launch. Native strings must contain no NUL and use ASCII on Windows.

## Example

```rust
let program = Program::new("scoretool");
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::launch_program`](Door-launch_program.md)
