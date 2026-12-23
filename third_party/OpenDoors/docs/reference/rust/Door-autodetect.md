# `Door::autodetect` (Rust)

Probe the caller for missing ANSI and RIP capabilities and return the updated snapshot.

## Synopsis

```rust
pub fn autodetect(&mut self) -> Result<Terminal>
```

Related type · [`Terminal`](types.md#terminal)

## Description

Each missing capability can cost 660 ms and discard queued input before and after the probe. V6 recognizes `ESC [` for ANSI and a case-insensitive RIP signature. Silence leaves the flag unchanged. With a zero line rate, V6 enables ANSI immediately and skips RIP. AVATAR and the stored RIP version remain unchanged.

## Errors

A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let terminal = door.autodetect()?;
if terminal.ansi { door.clear_screen()?; }
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::set_ansi`](Door-set_ansi.md),
[`Door::set_rip`](Door-set_rip.md),
[`od_autodetect`](../api/od_autodetect.md),
[Rust errors](index.md#errors)
