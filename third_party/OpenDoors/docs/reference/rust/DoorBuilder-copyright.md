# `DoorBuilder::copyright` (Rust)

Set the program copyright.

## Synopsis

```rust
pub fn copyright(mut self, notice: impl Into<String>) -> Self
```

## Description

V6 displays this CP437 notice in the Windows About dialog. The setting is available in program metadata on all targets.

## Errors

Initialization validates the encoding, the 39-byte limit and the absence of NUL.

## Example

```rust
let builder = Door::builder().copyright("2026 Example BBS");
```

## See also

[`DoorBuilder::program`](DoorBuilder-program.md),
[`Door::program_info`](Door-program_info.md)
