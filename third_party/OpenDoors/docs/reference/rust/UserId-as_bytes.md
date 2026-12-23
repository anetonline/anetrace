# `UserId::as_bytes` (Rust)

Obtain the caller’s opaque storage key.

## Synopsis

```rust
pub fn as_bytes(&self) -> &[u8]
```

Related type · [`UserId`](types.md#userid)

## Description

Preserve the complete byte sequence. Avoid character conversion, trimming and case
folding. The native identifier can be transient, so the binding has already copied it
into the snapshot.

## Return value

A slice borrowed from `UserId`. Use `to_vec()` to retain it beyond the owner.

## Errors

This accessor cannot fail. Check the optional `User.id` before accessing the bytes.

## Example

Start with the active door `door`.

```rust
let u = door.user()?;
let key = u.id.as_ref().map(|id| id.as_bytes().to_vec());
if key.is_none() { door.println("Guest")?; }
```

## See also

[`Door::user`](Door-user.md),
[`User::name_bytes`](User-name_bytes.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Rust errors](index.md#errors)
