# `Door::popup_menu` (Rust)

Show a menu and restore the covered area when the user chooses.

## Synopsis

```rust
pub fn popup_menu(&mut self, menu: PopupMenu<'_>) -> Result<PopupResult>
```

Related types · [`PopupMenu`](types.md#popupmenu) · [`PopupResult`](types.md#popupresult)

## Description

`PopupResult::Selected(index)` uses the zero-based label index. Escape returns `Cancelled` when `allow_cancel` is set. With `pulldown`, left and right arrows or the 4 and 6 keys return `Left` and `Right`. Enter chooses the highlighted label. Vertical arrows or 8 and 2 move the highlight. Labels can define hotkeys with a caret. Use [a retained popup](Door-with_popup.md) to keep the menu visible across selections.

## Errors

A text-only session returns `Error::NoAnsi`. Invalid geometry, menu content or excessive nesting returns `Error::InvalidParameter`. Strict CP437 conversion can return `Error::Encoding`. Native failures include screen and allocation errors.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mut menu = opendoors::PopupMenu::new(1, 2, &["^Open", "E^xit"]);
menu.allow_cancel = true;
let choice = door.popup_menu(menu)?;
```

## See also

[`Door::with_popup`](Door-with_popup.md),
[`Door::display_style`](Door-display_style.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Rust errors](index.md#errors)
