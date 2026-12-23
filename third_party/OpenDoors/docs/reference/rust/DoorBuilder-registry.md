# `DoorBuilder::registry` (Rust)

Select the shared registry for named reservations.

## Synopsis

```rust
pub fn registry(self, path: impl Into<PathBuf>) -> Self
```

## Description

Give every cooperating process the same path on a filesystem with coherent byte-range
locks. The registry identifies each remote node separately. All local sessions use one
identity. A duplicate active identity can prevent startup. Use native path bytes on
Unix and ASCII paths on Windows. Embedded NULs are invalid.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

The builder checks the path when preparing the session. Invalid lengths or NULs report
`Error::InvalidParameter`. Non-ASCII Windows paths report `Error::Encoding`. Native
registration errors can consume the initialization attempt.

## Example

```rust
let cfg = Door::builder().registry("QUIZ.SYN");
```

## See also

[`Door::with_reservation`](Door-with_reservation.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[`od_reserve_configure`](../api/od_reserve_configure.md),
[Rust errors](index.md#errors)
