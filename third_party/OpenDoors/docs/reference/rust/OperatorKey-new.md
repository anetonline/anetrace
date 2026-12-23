# `OperatorKey::new` (Rust)

Construct an operator key.

## Synopsis

```rust
pub const fn new(scan: u8, ascii: u8) -> Self
```

Related type · [`OperatorKey`](types.md#operatorkey)

## Description

The scan code identifies the physical key. The low byte holds ASCII or zero for an extended key. Both bytes zero give `OperatorKey::DISABLED`.

## Errors

All byte pairs can be represented.

## Example

```rust
let alt_c = opendoors::OperatorKey::new(0x2e, 0);
```

## See also

[`Door::operator_keys`](Door-operator_keys.md),
[`Door::bind_key`](Door-bind_key.md)
