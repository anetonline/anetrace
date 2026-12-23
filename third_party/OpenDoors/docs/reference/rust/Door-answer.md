# `Door::answer` (Rust)

Wait for a printable choice without echo.

## Synopsis

```rust
pub fn answer(&mut self, choices: &str) -> Result<char>
```

## Description

Supply a nonempty sequence of printable ASCII characters (codes 32–126). The call
consumes keys until an ASCII character matches, ignoring case. Navigation keys and
unrelated characters are skipped. Enter cannot be included. Use a decoded key read to
implement a default on Enter. The call neither displays a prompt nor adds a newline.

## Return value

`Ok(char)` using the first matching spelling in the choices. For `"YN"`, pressing
lowercase y returns uppercase Y.

## Errors

An empty set, control character or non-ASCII choice reports `Error::InvalidParameter`.
Malformed remote UTF-8 reports `Error::Encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `Error::Disconnected` or `Error::SessionEnded`
if the kernel has already shut down.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.print("Play again? [YN] ")?;
if door.answer("YN")? == 'Y' { door.println("Starting")?; }
```

## See also

[`Door::read_key`](Door-read_key.md),
[`Door::read_line`](Door-read_line.md),
[`Door::menu`](Door-menu.md),
[`od_get_input`](../api/od_get_input.md),
[Rust errors](index.md#errors)
