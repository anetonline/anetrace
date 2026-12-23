# `DoorBuilder::encoding` (Rust)

Choose the default connection encoding.

## Synopsis

```rust
pub fn encoding(self, encoding: Encoding) -> Self
```

Related type · [`Encoding`](types.md#encoding)

## Description

Select `Encoding::Cp437` or `Encoding::Utf8`. In [local mode](DoorBuilder-local.md)
this overrides Unix locale detection. In launcher mode an explicit BBSDEV
terminal encoding overrides this choice. Check the terminal snapshot after
startup. Display cells remain
CP437 and local keyboard bytes are decoded as CP437. This option does not change the
encoding of caller fields or raw transfers.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

This setter cannot fail. It makes no native call.

## Example

```rust
let cfg = Door::builder().encoding(Encoding::Utf8);
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::write_encoded`](Door-write_encoded.md),
[`DoorBuilder::encoding_errors`](DoorBuilder-encoding_errors.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
