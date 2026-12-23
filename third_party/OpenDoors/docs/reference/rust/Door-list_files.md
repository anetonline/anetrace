# `Door::list_files` (Rust)

Display a FILES.BBS index with native file matching and descriptions.

## Synopsis

```rust
pub fn list_files(&mut self, path: impl AsRef<Path>) -> Result<()>
```

## Description

Pass a directory, an explicit index file or an empty path for the current directory. Relative entries resolve against the index directory. V6 expands wildcards and marks unmatched entries offline. A stop key ends display successfully.

## Errors

Paths must fit 99 native bytes and contain no NUL. Windows requires ASCII. A missing index or native implementation limit returns an error. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.list_files("")?;
```

## See also

[`Door::file_display`](Door-file_display.md),
[`Door::set_file_display`](Door-set_file_display.md),
[`od_list_files`](../api/od_list_files.md),
[Rust errors](index.md#errors)
