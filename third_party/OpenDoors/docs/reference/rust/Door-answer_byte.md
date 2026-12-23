# `Door::answer_byte` (Rust)

Wait for a one-byte choice with native case folding.

## Synopsis

```rust
pub fn answer_byte(&mut self, choices: &[u8]) -> Result<u8>
```

## Description

The first case-insensitive match returns the spelling in `choices`. Include control bytes such as CR or legacy high bytes directly. The shared queue skips LF, so include CR to accept Enter.

## Errors

Empty, NUL-containing or LF-only choices return `Error::InvalidParameter`. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let answer = door.answer_byte(b"YN\r")?;
```

## See also

[`Door::answer`](Door-answer.md),
[`Door::read_key_byte`](Door-read_key_byte.md),
[`od_get_answer`](../api/od_get_answer.md),
[Rust errors](index.md#errors)
