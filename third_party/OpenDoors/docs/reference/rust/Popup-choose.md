# `Popup::choose` (Rust)

Wait for a choice from a retained menu.

## Synopsis

```rust
pub fn choose(&mut self) -> Result<PopupResult>
```

Related types · [`Popup`](types.md#popup) · [`PopupResult`](types.md#popupresult)

## Description

A selection leaves the menu visible. Calling again continues from that selection. Cancelling or moving horizontally dismisses the current menu. A subsequent call opens it afresh.

## Errors

The same errors apply as for a single popup.

## Example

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
[`Door::with_popup`](Door-with_popup.md),
[`Popup::door`](Popup-door.md)
