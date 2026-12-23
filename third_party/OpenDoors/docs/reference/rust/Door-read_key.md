# `Door::read_key` (Rust)

Read a decoded key without its source.

## Synopsis

```rust
pub fn read_key(&mut self) -> Result<Key>
```

Related type · [`Key`](types.md#key)

## Description

This consumes one key and discards the local or remote origin. Ordinary controls
remain characters. The native translator recognizes terminal sequences and remote
NUL-prefixed scan codes. Use raw input to preserve protocol bytes.

Match `Key::Char(c)`, `Key::Function(n)` (1–12) or `Key::Extended(scan)`. Include a
fallback since the enum is non-exhaustive. Named special keys include `ShiftTab`,
`Home`, `End`, `Up`, `Down`, `Left`, `Right`, `PageUp`, `PageDown`, `Insert` and
`Delete`.

## Return value

`Ok(Key)` after a complete key arrives.

## Errors

Malformed remote UTF-8 reports `Error::Encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `Error::Disconnected` or `Error::SessionEnded`
if the kernel has already shut down.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if let Key::Char('q') = door.read_key()? { door.println("Quit")?; }
```

## See also

[`Door::read_event`](Door-read_event.md),
[`Door::answer`](Door-answer.md),
[`Door::read_raw`](Door-read_raw.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
