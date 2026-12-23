# `Door::with_popup` (Rust)

Keep a menu visible between selections in a closure.

## Synopsis

```rust
pub fn with_popup<T>(&mut self, menu: PopupMenu<'_>, work: impl FnOnce(&mut Popup<'_>) -> Result<T>) -> Result<T>
```

Related types · [`Popup`](types.md#popup) · [`PopupMenu`](types.md#popupmenu)

## Description

The first [choice](Popup-choose.md) opens the menu. Later calls resume the highlight. Use [the borrowed door](Popup-door.md) for submenus. Eleven simultaneous levels are supported. Returning from the closure removes the retained level even after errors or panic. A native shutdown inside a nested menu can prevent restoration of the outer display.

## Errors

Opening and selection errors come from `choose()`. Application errors are preserved. A simultaneous cleanup failure is reported by `Error::Cleanup`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mut menu = opendoors::PopupMenu::new(1, 2, &["^Open", "E^xit"]);
menu.allow_cancel = true;
door.with_popup(menu, |popup| {
    if let opendoors::PopupResult::Selected(index) = popup.choose()? {
        popup.door().poll()?;
        let _ = index;
    }
    Ok(())
})?;
```

## See also

[`Door::popup_menu`](Door-popup_menu.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[Rust errors](index.md#errors)
