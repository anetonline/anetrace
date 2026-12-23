# `Door::set_color_markup` (Rust)

Change inline color markers for formatted output.

## Synopsis

```rust
pub fn set_color_markup(&mut self, markup: ColorMarkup) -> Result<()>
```

Related type · [`ColorMarkup`](types.md#colormarkup)

## Description

A `None` marker disables that syntax. If the markers are equal, delimited descriptions take priority. Use `ColorMarkup::DISABLED` to disable both and `ColorMarkup::default()` for the startup settings. Ordinary `print` and `println` stay literal.

## Errors

Both markers must encode as single nonzero CP437 bytes. Invalid markers leave both settings unchanged. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_color_markup(ColorMarkup {
    delimiter: Some('~'),
    attribute_prefix: Some('\x01'),
})?;
door.print_colored("~bright green~Done")?;
```

## See also

[`Door::color_markup`](Door-color_markup.md),
[`Door::write_colored`](Door-write_colored.md),
[`od_printf`](../api/od_printf.md),
[Rust errors](index.md#errors)
