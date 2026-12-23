# `Door::drop_file_info` (Rust)

Identify the source of caller and BBS information.

## Synopsis

```rust
pub fn drop_file_info(&mut self) -> Result<DropFileInfo>
```

Related type · [`DropFileInfo`](types.md#dropfileinfo)

## Description

`format` identifies the [selected record](../control/connection.md#od_info_type). `extended` indicates an EXITINFO.BBS record. `remote_access` indicates the RemoteAccess 1.x or 2.x extensions. `DropFileFormat::None` indicates no file, and `Other(byte)` preserves unknown codes. These properties are read-only because V6 uses them to select the shutdown writer. A supported field can still be blank or contain a host placeholder.

## Errors

An ended session returns `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let source = door.drop_file_info()?;
if source.extended {
    let user = door.user()?;
    let changed = user.login_security != i32::from(user.security);
    let _ = changed;
}
```

## See also

[`Door::user`](Door-user.md),
[`Door::system`](Door-system.md),
[`od_init`](../api/od_init.md),
[Rust errors](index.md#errors)
