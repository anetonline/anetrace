# `Door::terminal` (Rust)

Copy the advertised screen dimensions and capabilities.

## Synopsis

```rust
pub fn terminal(&mut self) -> Result<Terminal>
```

Related type · [`Terminal`](types.md#terminal)

## Description

The reported dimensions describe the session screen. A smaller active window can still
limit drawing. Check ANSI capability before cursor positioning. RIP capability is
independent. The effective encoding includes launcher overrides and
[locale detection for local Unix sessions](DoorBuilder-local.md). It governs outgoing
display conversion and remote text input. Display cells remain CP437. Read a new snapshot to observe changed
settings.

## Return value

`Ok(Terminal)` with `columns` and `rows` as `u16`, `ansi`, `avatar`, `rip` and
`eight_bit` as booleans, `rip_version` as the RemoteAccess version byte
(zero when unavailable) and `encoding` as `Encoding`. The eight-bit flag
reports character framing independently of encoding and Telnet BINARY.

## Errors

This reads the session state without probing the peer. Borrow the active door on the
opening thread. It cannot cross threads. An operation that triggers native shutdown
reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let t = door.terminal()?;
if t.ansi && t.columns >= 40 { door.set_cursor(0, 39)?; }
```

## See also

[`Door::autodetect`](Door-autodetect.md),
[`Door::set_eight_bit`](Door-set_eight_bit.md),
[`Door::connection`](Door-connection.md),
[`Door::set_cursor`](Door-set_cursor.md),
[`Door::read_line`](Door-read_line.md),
[Rust errors](index.md#errors)
