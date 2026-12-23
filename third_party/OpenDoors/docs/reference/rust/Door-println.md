# `Door::println` (Rust)

Display literal text on both screens and end the line.

## Synopsis

```rust
pub fn println(&mut self, text: impl fmt::Display) -> Result<()>
```

## Description

Pass a value implementing `std::fmt::Display`. Use `format_args!` for interpolated
output. Existing newlines are preserved. The call appends CR LF. Pass `""` for a blank
line.

Percent signs and backticks in the result are literal. Control characters retain their
terminal effects. Text becomes CP437 screen cells. The native library performs any
UTF-8 wire conversion. Success cannot confirm delivery to the peer.

## Return value

Returns `Ok(())` on success.

## Errors

In strict mode, text outside CP437 reports `Error::Encoding` before any part of this
display block is sent. Replacement mode writes `?` for each unavailable glyph. An
operation that triggers native shutdown reports `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.println(format_args!("Score: {}", 42))?;
```

## See also

[`Door::print`](Door-print.md),
[`Door::write_encoded`](Door-write_encoded.md),
[`Door::set_color`](Door-set_color.md),
[`od_disp`](../api/od_disp.md),
[Rust errors](index.md#errors)
