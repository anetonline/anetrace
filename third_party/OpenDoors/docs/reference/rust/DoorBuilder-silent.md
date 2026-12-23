# `DoorBuilder::silent` (Rust)

Suppress the name prompt and request silent presentation.

## Synopsis

```rust
pub fn silent(mut self) -> Self
```

## Description

This affects presentation only. It leaves the choice of caller record and transport
intact. A local program can still read keys and display text. Call this when the
launcher already identifies the caller or when running a local example without a
prompt.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

This setter cannot fail. It makes no native call.

## Example

```rust
let cfg = Door::builder().silent();
```

## See also

[`DoorBuilder::local`](DoorBuilder-local.md),
[`DoorBuilder::parse_args`](DoorBuilder-parse_args.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
