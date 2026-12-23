# `DoorBuilder::args` (Rust)

Parse an explicit sequence of launcher arguments.

## Synopsis

```rust
pub fn args<I, S>(self, args: I) -> Result<Self>
where
    I: IntoIterator<Item = S>,
    S: Into<OsString>,
```

## Description

The iterator must exclude the executable name. Items convert into `OsString`,
preserving native Unix path bytes. Apply program defaults first. The last local or
drop option wins. Supply each value as a separate argument. Accepted options and
ranges appear in the [launcher table](../../guides/rust.md#startup-and-caller-data).
Unknown options, missing values and out-of-range numbers are rejected. The parser does
not call native initialization.

## Return value

`Ok(builder)` containing the parsed configuration.

## Errors

Help returns `Error::HelpRequested`. Use `USAGE` for the synopsis. Other invalid
arguments report `Error::InvalidParameter`.

## Example

```rust
let cfg = Door::builder().args(["--drop", "door.sys", "--node", "2"])?;
cfg.run(|d| d.println("Ready"))?;
```

## See also

[`DoorBuilder::parse_args`](DoorBuilder-parse_args.md),
[`DoorBuilder::drop_file`](DoorBuilder-drop_file.md),
[`DoorBuilder::node`](DoorBuilder-node.md),
[Rust errors](index.md#errors)
