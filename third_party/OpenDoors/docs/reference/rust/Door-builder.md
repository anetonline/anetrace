# `Door::builder` (Rust)

Create a configuration for the next caller.

## Synopsis

```rust
pub fn builder() -> DoorBuilder
```

## Description

Creating a builder leaves the native library untouched. The default configuration uses
launcher discovery, strict text conversion, no door-specific time cap and no
notification queue. Set defaults before parsing launcher arguments. Each setting
consumes the previous builder and returns the updated value. Bind the result or
continue the chain.

## Return value

A new `DoorBuilder` with no live session.

## Errors

No native error is possible at this step. Validation and the one-session check happen
when opening the door.

## Example

```rust
let cfg = Door::builder().program("Quiz", "1.0").local().silent();
cfg.run(|d| d.println("Ready"))?;
```

## See also

[`DoorBuilder::parse_args`](DoorBuilder-parse_args.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[`DoorBuilder::run`](DoorBuilder-run.md),
[Rust errors](index.md#errors)
