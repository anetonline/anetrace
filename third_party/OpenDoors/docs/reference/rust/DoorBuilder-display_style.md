# `DoorBuilder::display_style` (Rust)

Select chat, prompt, local message and popup colors for startup.

## Synopsis

```rust
pub fn display_style(self, style: DisplayStyle) -> Self
```

Related type · [`DisplayStyle`](types.md#displaystyle)

## Description

The color fields are IBM attribute bytes. A zero at startup requests the V6 default for that color. A configuration file may replace these settings. The eight CP437 frame glyphs are applied after initialization because V6 sets the first six unconditionally.

## Errors

Builder assignment is infallible.

## Example

```rust
let style = opendoors::DisplayStyle { menu_border: 0x1f, ..Default::default() };
let builder = opendoors::Door::builder().display_style(style);
```

## See also

[`Door::display_style`](Door-display_style.md),
[`Door::set_display_style`](Door-set_display_style.md)
