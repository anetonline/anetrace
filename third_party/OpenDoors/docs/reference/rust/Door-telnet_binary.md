# `Door::telnet_binary` (Rust)

Sample the effective Telnet BINARY directions.

## Synopsis

```rust
pub fn telnet_binary(&mut self) -> Result<Option<TelnetStatus>>
```

Related type · [`TelnetStatus`](types.md#telnetstatus)

## Description

This query reads current transport state without sending a negotiation or waiting for
the peer. Receive and transmit are relative to the door. `TelnetStatus.mode` is
`TelnetBinary::None`, `Receive`, `Transmit` or `Both`. The reported flag records
whether a valid peer STATUS reply has arrived. Before then, the inherited fallback
applies.

Input can process a report that changes either direction. Check again after reads. A
later report cannot repair previously translated NVT bytes. IAC escaping stays active
in BINARY mode.

## Return value

`Ok(Some(TelnetStatus))` with `mode` and `reported`, or `Ok(None)` off Telnet.

## Errors

An absent status is expected on a plain socket or a local session. A failed query can
report `Error::Native`. An operation that triggers native shutdown reports
`Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
if let Some(status) = door.telnet_binary()? {
    if status.mode != TelnetBinary::Both {
        return Err(Error::Unsupported("bidirectional BINARY required"));
    }
}
```

## See also

[`Door::read_raw`](Door-read_raw.md),
[`Door::write_raw`](Door-write_raw.md),
[`DoorBuilder::telnet_binary_fallback`](DoorBuilder-telnet_binary_fallback.md),
[`od_get_telnet_binary`](../api/od_get_telnet_binary.md),
[Rust errors](index.md#errors)
