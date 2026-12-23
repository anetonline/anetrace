# `Door::edit_field` (Rust)

Edit one formatted byte field with literal positions, validation and optional navigation.

## Synopsis

```rust
pub fn edit_field(&mut self, format: &str, initial: Option<&[u8]>, options: FieldOptions) -> Result<EditedField>
```

Related types · [`EditedField`](types.md#editedfield) · [`FieldOptions`](types.md#fieldoptions)

## Description

For explicit character rules, use [`Door::edit_field_with_input`](Door-edit_field_with_input.md).

Use `None` for a new field or `Some(bytes)` to edit an existing value. The [native format grammar](../api/od_edit_str.md#format-string) describes up to 80 positions. Quoted literals count toward the width. Initial contents are truncated to that width. `EditedField` contains `bytes: Vec<u8>` and an `action` of `EditAction::Accepted`, `Cancelled`, `Previous` or `Next`. Cancellation restores the starting value.

`FieldOptions::default()` starts at zero-based `row` and `column` zero, with `normal` attribute 7, `highlight` 14 and `_` as `blank`. All switches default to false.

| Switch | Effect |
| --- | --- |
| `no_redraw` | Skip ordinary initial and final redraws. |
| `field_mode` | Permit previous and next field actions. |
| `strict` | Keep classes aligned by restricting insertion and deletion. |
| `password` | Display the blank character as a mask. The returned bytes remain readable. |
| `allow_cancel` | Allow Escape to restore the initial value. |
| `require_full`, `auto_enter` | Require all positions or try acceptance when full. |
| `auto_delete` | Replace the initial value on the first ordinary key. |
| `keep_blank` | Keep unused fill cells visible. |
| `fixed_literals`, `leave_blank` | Fix literals in place or return empty for leading literals alone. |
| `show_size` | Omit the additional displayed cell. |

## Errors

The field and trailing working cell must fit before the final window column. Invalid positions, empty or oversized formats and embedded NUL in format or initial value return errors. Format and mask use CP437. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let options = FieldOptions { row: 2, column: 4, allow_cancel: true, ..Default::default() };
let field = door.edit_field("###'-'####", None, options)?;
if field.action == EditAction::Accepted { door.println("Saved")?; }
```

## See also

[`Door::read_line_bytes`](Door-read_line_bytes.md),
[`Door::edit_multiline`](Door-edit_multiline.md),
[`od_edit_str`](../api/od_edit_str.md),
[Rust errors](index.md#errors)
