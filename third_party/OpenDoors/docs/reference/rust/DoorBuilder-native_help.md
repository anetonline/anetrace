# `DoorBuilder::native_help` (Rust)

Replace native command help.

## Synopsis

```rust
pub fn native_help(mut self, text: impl Into<String>) -> Self
```

## Description

V6 displays the text on stdout or in a Windows message box and exits. A registered help callback takes precedence. The text is held through parsing.

## Errors

When native arguments are supplied, an embedded NUL fails validation.
The default strict policy rejects characters outside CP437. With
[`EncodingErrors::Replace`](DoorBuilder-encoding_errors.md), each becomes
`?`. Native text help exits with status one.

## Example

```rust
let builder = Door::builder().native_help("Use -LOCAL to start locally.");
```

## See also

[`DoorBuilder::on_native_help`](DoorBuilder-on_native_help.md),
[`DoorBuilder::native_args`](DoorBuilder-native_args.md)
