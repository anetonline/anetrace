# `Popup::door` (Rust)

Borrow the door between choices.

## Synopsis

```rust
pub fn door(&mut self) -> &mut Door
```

Related type · [`Popup`](types.md#popup)

## Description

Display a child menu with the next level or run other session operations while the parent remains visible. The parent keeps its highlight until dismissed.

## Errors

Borrowing cannot fail. Operations on the borrowed door can report errors.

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

[`Door::with_popup`](Door-with_popup.md),
[`Popup::choose`](Popup-choose.md)
