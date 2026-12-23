# `PopupMenu::new` (Rust)

Describe an untitled popup menu.

## Synopsis

```rust
pub const fn new(row: u16, column: u16, items: &'a [&'a str]) -> Self
```

Related type · [`PopupMenu`](types.md#popupmenu)

## Description

Coordinates are zero-based. Supply 1 through 21 labels. The first character is the shortcut unless a caret precedes another character. Omit the caret for the default. Each label fits 76 displayed CP437 bytes. A title can use up to 74 bytes. The border and padding require four more columns and two additional rows on the 80 by 25 display. Set `title`, `allow_cancel` or `pulldown` as needed.

## Errors

Construction is infallible. Display checks bounds and rejects embedded NUL, label separators (`|`), repeated or dangling carets and encoding failures.

## Example

```rust
let mut menu = opendoors::PopupMenu::new(1, 2, &["^Open", "E^xit"]);
menu.allow_cancel = true;
menu.title = Some("File");
```

## See also

[`Door::popup_menu`](Door-popup_menu.md),
[`Door::with_popup`](Door-with_popup.md)
