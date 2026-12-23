# `Door::write_colored` (Rust)

Display encoded CP437 bytes with inline color changes.

## Synopsis

```rust
pub fn write_colored(&mut self, bytes: &[u8]) -> Result<()>
```

## Description

Use this for a binary attribute after the configured prefix. Both marker and attribute are consumed. The active connection encoding still controls outgoing translation. Use `set_attribute` directly for a zero attribute.

## Errors

NUL is invalid anywhere in the input, including after a prefix. An oversized buffer or a native formatting failure returns an error. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_color_markup(ColorMarkup {
    attribute_prefix: Some('\x01'),
    ..ColorMarkup::default()
})?;
door.write_colored(b"\x01\x1eTitle")?;
```

## See also

[`Door::print_colored`](Door-print_colored.md),
[`Door::set_attribute`](Door-set_attribute.md),
[`od_printf`](../api/od_printf.md),
[Rust errors](index.md#errors)
