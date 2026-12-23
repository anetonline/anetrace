# `Door::send_file` (Rust)

Display a file selected for the caller’s terminal.

## Synopsis

```rust
pub fn send_file(&mut self, path: impl AsRef<Path>) -> Result<()>
```

## Description

Supply a nonempty path to a trusted file. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. A period in the last component selects an
explicit filename. Otherwise the native library tries `.rip`, `.avt`, `.ans` and
`.asc` in that order, skipping unsupported formats. For example, provide `WELCOME.ans`
and `WELCOME.asc` and request `WELCOME`. The automatic base path must fit in 1020
bytes.

The file can contain display and pause commands. To accept a selection before the file
finishes, use the hotkey menu method.

## Return value

Returns `Ok(())` on success.

## Errors

Bad paths can report `Error::InvalidParameter` or `Error::Encoding`. Failure to open a
file normally reports `Error::Native`. A successful return does not guarantee
delivery.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.send_file("WELCOME")?;
```

## See also

[`Door::menu`](Door-menu.md),
[`Door::write_emulated`](Door-write_emulated.md),
[`Door::terminal`](Door-terminal.md),
[`od_send_file`](../api/od_send_file.md),
[Rust errors](index.md#errors)
