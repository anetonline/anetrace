# `Door::display_style` (Rust)

Read current display attributes and frame glyphs.

## Synopsis

```rust
pub fn display_style(&mut self) -> Result<DisplayStyle>
```

Related type · [`DisplayStyle`](types.md#displaystyle)

## Description

`DisplayStyle` groups `chat_operator`, `chat_caller`, `local_window` and `page_prompt` with six menu attributes for title, border, ordinary text, hotkey, selected text and selected hotkey. `border` holds the eight CP437 bytes in a `Border` with named edges and corners. Until the first frame is drawn, bottom and right may be zero.

## Errors

Returns `Error::SessionEnded` after shutdown.

## Example

```rust
let style = door.display_style()?;
```

## See also

[`Door::set_display_style`](Door-set_display_style.md),
[`Door::popup_menu`](Door-popup_menu.md)
