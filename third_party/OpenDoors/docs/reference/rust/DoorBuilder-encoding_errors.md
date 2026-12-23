# `DoorBuilder::encoding_errors` (Rust)

Choose how to handle invalid or unrepresentable text.

## Synopsis

```rust
pub fn encoding_errors(self, policy: EncodingErrors) -> Self
```

Related type · [`EncodingErrors`](types.md#encodingerrors)

## Description

`EncodingErrors::Strict` is the default. Use `EncodingErrors::Replace` to substitute a
question mark for an unavailable CP437 character and U+FFFD for malformed UTF-8 input.
This includes display echo during line editing. Replacement does not relax length
limits or allow embedded NULs in C strings.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

The setter succeeds immediately. In strict mode a later conversion failure reports
`Error::Encoding` before the affected display block is sent.

## Example

```rust
let cfg = Door::builder().encoding_errors(EncodingErrors::Replace);
```

## See also

[`Door::print`](Door-print.md),
[`Door::read_line`](Door-read_line.md),
[`DoorBuilder::program`](DoorBuilder-program.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
