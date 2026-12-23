# `Door::program_info` (Rust)

Read program identification.

## Synopsis

```rust
pub fn program_info(&mut self) -> Result<ProgramInfo>
```

Related type · [`ProgramInfo`](types.md#programinfo)

## Description

The owned `ProgramInfo` contains the current program name, version and copyright, decoded from the bounded CP437 fields.

## Errors

Returns `SessionEnded` after shutdown.

## Example

```rust
let program = door.program_info()?;
door.println(format_args!("{} {}", program.name, program.version))?;
```

## See also

[`DoorBuilder::program`](DoorBuilder-program.md),
[`DoorBuilder::copyright`](DoorBuilder-copyright.md)
