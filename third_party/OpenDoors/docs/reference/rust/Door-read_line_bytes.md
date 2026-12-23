# `Door::read_line_bytes` (Rust)

Read an echoed line with an inclusive byte filter.

## Synopsis

```rust
pub fn read_line_bytes(&mut self, capacity: usize, range: RangeInclusive<u8>) -> Result<Vec<u8>>
```

## Description

Use `std::ops::RangeInclusive<u8>`, usually written `b'0'..=b'9'` or `0..=255`. Unaccepted and excess bytes are ignored. Backspace erases one byte. CR completes the line and echoes CR LF. The legacy byte queue discards LF. The Rust buffer keeps accepted NUL and high bytes without any string conversion. Use `read_line` for decoded text and LF-only input.

## Errors

An empty range or a capacity outside 1 through `i32::MAX` returns `Error::InvalidParameter`. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let digits = door.read_line_bytes(2, b'0'..=b'9')?;
```

## See also

[`Door::read_key_byte`](Door-read_key_byte.md),
[`Door::read_line`](Door-read_line.md),
[`Door::edit_field`](Door-edit_field.md),
[`od_input_str`](../api/od_input_str.md),
[Rust errors](index.md#errors)
