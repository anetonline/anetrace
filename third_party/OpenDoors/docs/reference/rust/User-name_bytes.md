# `User::name_bytes` (Rust)

Read the exact caller-name bytes used by legacy records.

## Synopsis

```rust
pub fn name_bytes(&self) -> &[u8]
```

Related type · [`User`](types.md#user)

## Description

The binding captures the name before converting it to application text. This matters
for files such as [Vote records](../../guides/examples.md#vote) that compare an
original byte field. Do not re-encode a replacement character or use a terminal
charset to guess the original name.

## Return value

A byte slice borrowed from the `User` snapshot.

## Errors

This is an infallible snapshot accessor. It does not refresh the caller.

## Example

Read a snapshot using `door`.

```rust
let u = door.user()?;
let name = u.name_bytes().to_vec();
door.println(format_args!("Record key length: {}", name.len()))?;
```

## See also

[`Door::user`](Door-user.md),
[`UserId::as_bytes`](UserId-as_bytes.md),
[Rust errors](index.md#errors)
