# `Door::last_key_source` (Rust)

Read the legacy byte queue’s source flag.

## Synopsis

```rust
pub fn last_key_source(&mut self) -> Result<InputSource>
```

Related type · [`InputSource`](types.md#inputsource)

## Description

The initial value is `Remote`, even before any input. Byte-key and native answer reads update this flag, including for discarded LF bytes. Decoded and byte events carry their own source. The legacy flag can also report `Remote` for a Unix stdio stream.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let byte = door.read_key_byte()?;
let source = door.last_key_source()?;
```

## See also

[`Door::read_key_byte`](Door-read_key_byte.md),
[`Door::answer_byte`](Door-answer_byte.md),
[`od_get_key`](../api/od_get_key.md),
[Rust errors](index.md#errors)
