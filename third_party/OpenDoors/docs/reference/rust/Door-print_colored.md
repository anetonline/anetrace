# `Door::print_colored` (Rust)

Format Rust display values and interpret inline color changes.

## Synopsis

```rust
pub fn print_colored(&mut self, text: impl fmt::Display) -> Result<()>
```

## Description

By default backticks delimit a color description. Color changes persist across calls. Percent signs are literal, including in values passed through `format_args!`. Use `print` for untrusted values to avoid interpreting markers. Terminal controls can still affect both screens.

## Errors

Embedded NUL returns `Error::InvalidParameter`. Strict CP437 conversion may return `Error::Encoding`. Formatting or allocation failures can return a native error. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.print_colored(format_args!("`bright green`{}%`grey` ready", 80))?;
```

## See also

[`Door::print`](Door-print.md),
[`Door::write_colored`](Door-write_colored.md),
[`Door::set_color_markup`](Door-set_color_markup.md),
[`od_printf`](../api/od_printf.md),
[Rust errors](index.md#errors)
