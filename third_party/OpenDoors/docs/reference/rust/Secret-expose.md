# `Secret::expose` (Rust)

Borrow a private field explicitly.

## Synopsis

```rust
pub fn expose(&self) -> &T
```

Related type · [`Secret`](types.md#secret)

## Description

The returned reference borrows a password byte vector or signed checksum
from the caller snapshot. Its ordinary debug formatting can disclose
the value. Avoid printing or logging this reference.

## Errors

The borrow cannot fail. [Check the file format](Door-drop_file_info.md)
before interpreting a blank field.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let user = door.user()?;
let _has_password_bytes = !user.password.expose().is_empty();
```

For a legacy BBS using CP437, decode a separate `String` when required.
Choose the file encoding independently of the connection encoding. This
new string has no debug redaction. Decoding preserves any control characters
retained by the native reader.

```rust
let user = door.user()?;
let password: String = opendoors::Encoding::Cp437.decode(user.password.expose())?;
```

## See also

[`Secret::new`](Secret-new.md), [`Door::user`](Door-user.md)
