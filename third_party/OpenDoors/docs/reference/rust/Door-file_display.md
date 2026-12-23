# `Door::file_display` (Rust)

Read file display behavior and listing attributes.

## Synopsis

```rust
pub fn file_display(&mut self) -> Result<FileDisplay>
```

Related type · [`FileDisplay`](types.md#filedisplay)

## Description

`FileDisplay` holds booleans for `page_pausing`, `allow_pause`, `allow_stop`, `remote_access_codes` and `simulate_modem`. `colors` holds `ListingColors` with `title`, `name`, `size`, `offline` and `comment` attribute bytes. Caller preferences or configuration may affect initial values.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let settings = door.file_display()?;
let title = settings.colors.title;
```

## See also

[`Door::set_file_display`](Door-set_file_display.md),
[`Door::list_files`](Door-list_files.md),
[`od_list_files`](../api/od_list_files.md),
[Rust errors](index.md#errors)
