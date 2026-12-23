# `Door::send_file_section` (Rust)

Display a named section of a terminal file.

## Synopsis

```rust
pub fn send_file_section(&mut self, path: impl AsRef<Path>, section: &str) -> Result<()>
```

## Description

Omit the file extension for automatic selection. Supply the name without `@#`. V6 matches a case-sensitive prefix and displays following lines up to the next marker or end of file. A stop key ends display successfully. Use trusted files.

## Errors

The section must fit 253 CP437 bytes. A missing section returns `Error::SectionNotFound`. NUL, conversion failures and missing files return separate errors. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.send_file_section("MENU", "HELP")?;
```

## See also

[`Door::send_file`](Door-send_file.md),
[`Door::file_display`](Door-file_display.md),
[`od_send_file_section`](../api/od_send_file_section.md),
[Rust errors](index.md#errors)
