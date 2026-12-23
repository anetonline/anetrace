# `Door::hotkey_menu` (Rust)

Display a file with single-byte choices and an optional wait.

## Synopsis

```rust
pub fn hotkey_menu(&mut self, path: impl AsRef<Path>, choices: &[u8], wait: MenuWait) -> Result<MenuResult>
```

Related types · [`MenuResult`](types.md#menuresult) · [`MenuWait`](types.md#menuwait)

## Description

`MenuWait::DuringDisplay` accepts choices during output and returns `MenuResult::Displayed` on completion without a selection. `MenuWait::Wait` keeps waiting after display. Both return `MenuResult::Selected(byte)` in the spelling supplied, or `MenuResult::Missing` if the file cannot be opened. Enter is CR. File selection follows [`send_file`](Door-send_file.md).

## Errors

NUL is invalid. Waiting requires at least one non-LF choice. Invalid choices or paths and native display failures return errors. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let result = door.hotkey_menu("MAIN", b"12Q\r", MenuWait::Wait)?;
if result == MenuResult::Selected(b'Q') { return Ok(()); }
```

## See also

[`Door::answer_byte`](Door-answer_byte.md),
[`Door::menu`](Door-menu.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Rust errors](index.md#errors)
