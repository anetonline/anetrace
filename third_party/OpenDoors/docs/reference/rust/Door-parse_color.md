# `Door::parse_color` (Rust)

Parse a native color description into an IBM-PC attribute byte.

## Synopsis

```rust
pub fn parse_color(&mut self, description: &str) -> Result<u8>
```

## Description

The first recognized color sets the foreground. Each additional color replaces the background. Bright and flashing set intensity and blink. Unrecognized words are ignored. A description without recognized words yields grey on black (`0x07`). This call leaves the current attribute alone.

## Errors

NUL returns `Error::InvalidParameter`. Strict CP437 conversion can return `Error::Encoding`. Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let heading = door.parse_color("Bright Yellow on Blue")?;
door.set_attribute(heading)?;
```

## See also

[`Door::color_name`](Door-color_name.md),
[`Door::set_attribute`](Door-set_attribute.md),
[`Door::print_colored`](Door-print_colored.md),
[`od_color_config`](../api/od_color_config.md),
[Rust errors](index.md#errors)
