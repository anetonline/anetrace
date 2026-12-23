# `Door::menu` (Rust)

Display a file and wait for a valid hotkey.

## Synopsis

```rust
pub fn menu(&mut self, path: impl AsRef<Path>, choices: &str) -> Result<Option<char>>
```

## Description

Supply a nonempty display path and a nonempty sequence of printable ASCII choices.
Omit the extension to select a compatible variant. A valid key can interrupt display
before the end of the file. Otherwise the call waits for a choice. Matching ignores
case and returns the spelling in the choices. The binding excludes Enter and other
controls even though the C menu can accept them. Use native path bytes on Unix and
ASCII paths on Windows. Embedded NULs are invalid.

## Return value

`Ok(Some(key))` or `Ok(None)` if the file cannot open. Use the missing-file result to
draw a plain fallback menu.

## Errors

Invalid choices report `Error::InvalidParameter`. Other native failures can report
`Error::Native`. Complete any partial character and consume any replayed key first.
Otherwise the call reports `Error::Unsupported`. Clearing input explicitly discards
both and all queued type-ahead.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let key = match door.menu("MAIN", "PQ")? {
    Some(key) => key,
    None => {
        door.print("Play or quit? [PQ] ")?;
        door.answer("PQ")?
    }
};
```

## See also

[`Door::send_file`](Door-send_file.md),
[`Door::answer`](Door-answer.md),
[`Door::clear_input`](Door-clear_input.md),
[`od_hotkey_menu`](../api/od_hotkey_menu.md),
[Rust errors](index.md#errors)
