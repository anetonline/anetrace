# `DoorBuilder::parse_args` (Rust)

Apply portable launcher options to a builder.

## Synopsis

```rust
pub fn parse_args(self) -> Result<Self>
```

## Description

Reads the OS argument list after the executable name. For an application that consumes
its own options first, pass the remaining values to `args` instead. The last local or
drop option wins. Supply each value as a separate argument. Accepted options and
ranges appear in the [launcher table](../../guides/rust.md#startup-and-caller-data).
Unknown options, missing values and out-of-range numbers are rejected. The parser does
not call native initialization.

## Return value

`Ok(builder)` with the selected settings.

## Errors

Help returns `Error::HelpRequested`. Use `USAGE` for the synopsis. Other invalid
arguments report `Error::InvalidParameter`.

## Example

```rust
let cfg = match Door::builder().parse_args() {
    Err(Error::HelpRequested) => {
        println!("Quiz {USAGE}");
        return Ok(());
    }
    other => other?,
};
cfg.run(|d| d.println("Welcome"))?;
```

## See also

[`DoorBuilder::args`](DoorBuilder-args.md),
[`DoorBuilder::run`](DoorBuilder-run.md),
[Rust errors](index.md#errors)
