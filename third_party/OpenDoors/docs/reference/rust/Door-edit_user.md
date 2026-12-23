# `Door::edit_user` (Rust)

Update the active caller record.

## Synopsis

```rust
pub fn edit_user(&mut self, edit: impl FnOnce(&mut User)) -> Result<()>
```

Related type · [`User`](types.md#user)

## Description

The closure edits a fresh [caller snapshot](Door-user.md). OpenDoors receives only fields you change. Validation runs before any change reaches the session. A panic leaves it untouched. Changing a name or number can change the next derived identity. Read a fresh snapshot to see the resulting key and original name bytes.

Text uses UTF-8 for BBSDEV and CP437 otherwise. Field limits count encoded bytes. Password fields take up to 15 bytes. Array limits apply per line. The menu position can be at most 20 for QuickBBS or 50 for other records. Use [the balance setter](Door-set_time_remaining.md) for time remaining.

A successful edit changes memory. Shutdown writes only the fields supported by the active format. Older binary formats narrow some counts to 16 bits, and BBSDEV has no rewrite. Use [explicit shutdown](Door-finish.md) to observe file errors.

## Errors

Invalid lengths, NULs, line breaks, menu positions or a changed derived ID return `Error::InvalidParameter`. Strict encoding can return `Error::Encoding`. A closed session reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.edit_user(|user| {
    user.location = "Montréal".into();
    user.screen_length = 24;
})?;
```

## See also

[`Door::user`](Door-user.md),
[`Door::drop_file_info`](Door-drop_file_info.md),
[`Door::edit_system`](Door-edit_system.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
