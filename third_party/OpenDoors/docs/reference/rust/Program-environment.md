# `Program::environment` (Rust)

Replace the complete child environment.

## Synopsis

```rust
pub fn environment<K: Into<OsString>, V: Into<OsString>>(self, pairs: impl IntoIterator<Item = (K, V)>) -> Self
```

Related type · [`Program`](types.md#program)

## Description

Each key must be nonempty and contain no equals sign. Supply keys and values separately. An empty iterator clears the environment. Omitting this call preserves inheritance. The last replacement wins.

## Errors

Validation occurs on launch. Native strings must contain no NUL and use ASCII on Windows.

## Example

```rust
let program = Program::new("scoretool").environment([("MODE", "daily")]);
```

## See also

[`Door::run_program`](Door-run_program.md),
[`Door::launch_program`](Door-launch_program.md)
