# `Door::with_window` (Rust)

Draw a temporary bordered window and restore the cells underneath it.

## Synopsis

```rust
pub fn with_window<T>(
    &mut self,
    rect: Rect,
    title: &str,
    style: WindowStyle,
    work: impl FnOnce(&mut Door) -> Result<T>,
) -> Result<T>
```

Related types · [`Rect`](types.md#rect) · [`WindowStyle`](types.md#windowstyle)

## Description

Choose a rectangle at least three cells wide and three high within the
first 80 columns and 25 rows of the active window. The edges are inclusive
and zero-based. Use an empty string to omit the title. V6 centers the title,
shortens it to fit and omits it for widths below seven.

`WindowStyle` has three public attribute bytes. The default uses a white
border (`border: 0x1f`), yellow title (`title: 0x1e`) and light grey text
on blue (`interior: 0x17`). Drawing still uses the original screen coordinates.
Position the cursor inside the border before writing. The window does not
clip output or save the current cursor and attribute.

The closure can open nested windows. They close in reverse order. Each
restores only the cells inside its rectangle, including the border.

## Return value and errors

Success returns the closure's value. An invalid rectangle or embedded NUL
reports `Error::InvalidParameter`. The configured encoding policy applies to
the title. Plain text mode reports `Error::NoAnsi`.

If the closure returns an error the window still closes. A separate failure
during restoration is available in `Error::Cleanup`. Panic unwinding attempts
restoration. Automatic native shutdown ends drawing and prevents further
window operations, including native removal.

## Example

```rust
use opendoors::{Door, Rect, Result, WindowStyle};

fn confirm(door: &mut Door) -> Result<bool> {
    let style = WindowStyle { title: 0x1f, ..WindowStyle::default() };
    door.with_window(Rect::new(1, 1, 25, 5), "Confirm", style, |door| {
        door.set_cursor(3, 3)?;
        door.set_attribute(style.interior)?;
        door.print("Continue? [Y/N]")?;
        Ok(door.answer("YN")? == 'Y')
    })
}
```

## See also

[`Door::draw_box`](Door-draw_box.md),
[`Door::read_cells`](Door-read_cells.md),
[`od_window_create`](../api/od_window_create.md),
[`od_window_remove`](../api/od_window_remove.md)
