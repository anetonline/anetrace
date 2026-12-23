# `DoorBuilder::program` (Rust)

Set the name and version shown by the door.

## Synopsis

```rust
pub fn program(self, name: impl Into<String>, version: impl Into<String>) -> Self
```

## Description

Pass a nonempty name and a version string. The version may be empty. Both values are
copied and converted from UTF-8 to CP437 when preparing the session. Each field has
room for 39 encoded bytes plus its terminator. Changing the encoding error policy
before startup also affects these fields.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

An empty name, embedded NUL or oversized field gives `Error::InvalidParameter`. Strict
conversion gives `Error::Encoding` for unrepresentable text. Validation leaves the
process unclaimed.

## Example

```rust
let cfg = Door::builder().program("Quiz", "2.1");
```

## See also

[`DoorBuilder::encoding_errors`](DoorBuilder-encoding_errors.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
