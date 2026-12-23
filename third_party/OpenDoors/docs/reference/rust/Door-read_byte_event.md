# `Door::read_byte_event` (Rust)

Read a wire byte, CP437 byte or extended key with its source.

## Synopsis

```rust
pub fn read_byte_event(&mut self, mode: InputMode, wait: InputWait) -> Result<Option<ByteEvent>>
```

Related types · [`ByteEvent`](types.md#byteevent) · [`InputMode`](types.md#inputmode) · [`InputWait`](types.md#inputwait)

## Description

`ByteEvent` carries `source: InputSource` and `key`, either `ByteKey::Byte(u8)` or `ByteKey::Extended(Key)`. `InputMode::Normal` translates escape sequences and control shortcuts such as Ctrl-E for Up. `RawControl` preserves those control bytes. `Raw` returns each remote byte including Escape and NUL. Local extended keys can still arrive. No mode pairs CR and LF. These modes return saved bytes first.

`Cp437` translates control shortcuts. `Cp437RawControl` preserves controls.
Both skip malformed UTF-8 and unmapped characters under a single deadline.
A CP437 poll can stop after 64 samples. Use [`read_event`](Door-read_event.md)
for Unicode characters.

`InputWait::Poll` checks the queue and `Forever` waits indefinitely. `Timeout(Duration)` bounds the initial wait. Translation can add up to 250 ms between bytes. `Until(Duration)` uses a session deadline for the entire operation. Timeouts yield `None`. The legacy last-source flag remains unchanged.

## Errors

Relative waits must round up to fewer than `u32::MAX` milliseconds. Absolute deadlines have the limits of [`read_event_until`](Door-read_event_until.md). A replayed event during a wire byte read yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if let Some(event) = door.read_byte_event(InputMode::Raw, InputWait::Poll)? {
    if event.key == ByteKey::Byte(0) { door.println("NUL")?; }
}
```

## See also

[`Door::read_key_byte`](Door-read_key_byte.md),
[`Door::read_raw`](Door-read_raw.md),
[`Door::read_event`](Door-read_event.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
