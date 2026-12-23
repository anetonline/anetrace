# `Door::set_file_display` (Rust)

Apply file display and emulation settings.

## Synopsis

```rust
pub fn set_file_display(&mut self, display: FileDisplay) -> Result<()>
```

Related type · [`FileDisplay`](types.md#filedisplay)

## Description

Start with the current snapshot. The caller can pause or stop output when permitted. Page pauses apply to ordinary display files and listings. Modem simulation slows emulated output. Enable RemoteAccess and QuickBBS substitutions only for trusted material. Listing attributes affect FILES.BBS output.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mut settings = door.file_display()?;
settings.colors.title = 0x1e;
settings.page_pausing = false;
door.set_file_display(settings)?;
```

## See also

[`Door::file_display`](Door-file_display.md),
[`Door::send_file`](Door-send_file.md),
[`Door::list_files`](Door-list_files.md),
[`od_list_files`](../api/od_list_files.md),
[Rust errors](index.md#errors)
