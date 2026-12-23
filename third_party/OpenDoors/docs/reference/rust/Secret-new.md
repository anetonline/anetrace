# `Secret::new` (Rust)

Wrap private caller data for an edit.

## Synopsis

```rust
pub fn new(value: T) -> Self
```

Related type · [`Secret`](types.md#secret)

## Description

`Secret<T>` owns a value and redacts it during debug formatting. It performs
no encryption, memory wiping or checksum calculation. Cloning a caller
snapshot also copies its private fields.

## Errors

Construction is infallible. [Caller edits](Door-edit_user.md) check the
password byte limit when applying changes to the live session.

## Example

```rust
let empty = opendoors::Secret::new(Vec::<u8>::new());
assert!(empty.expose().is_empty());
```

## See also

[`Secret::expose`](Secret-expose.md), [`Door::user`](Door-user.md)
