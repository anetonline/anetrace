# `Door::set_display_style` (Rust)

Replace the current colors and border glyphs.

## Synopsis

```rust
pub fn set_display_style(&mut self, style: DisplayStyle) -> Result<()>
```

Related type · [`DisplayStyle`](types.md#displaystyle)

## Description

A zero attribute is used literally during a session. A zero bottom or right glyph inherits the top or left when drawing. Other control characters retain their terminal effects. The setting applies to subsequent drawing operations.

## Errors

Returns `Error::SessionEnded` after shutdown.

## Example

```rust
let mut style = door.display_style()?;
style.menu_selected = 0x1e;
style.border.upper_left = b'+';
door.set_display_style(style)?;
```

## See also

[`DoorBuilder::display_style`](DoorBuilder-display_style.md),
[`Door::display_style`](Door-display_style.md)
