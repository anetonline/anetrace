# `Program::arg0` (Rust)

Override the program name passed in argument zero.

## Synopsis

```rust
pub fn arg0(self, value: impl Into<OsString>) -> Self
```

Related type · [`Program`](types.md#program)

## Description

The default name is the path used to start the program. Changing the child-visible name leaves the executable path untouched.

## Errors

Validation occurs on launch. Native strings must contain no NUL and use ASCII on Windows.

## Example

```rust
let program = Program::new("scoretool").arg0("report");
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::launch_program`](Door-launch_program.md)
