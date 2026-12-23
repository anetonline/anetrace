# `Door::edit_multiline_with` (Rust)

Run the multiline editor with a borrowed menu callback.

## Synopsis

```rust
pub fn edit_multiline_with(&mut self, initial: &[u8], options: MultilineOptions,
    menu: impl FnMut(&mut Door, &[u8]) -> Result<MenuAction>) -> Result<EditedText>
```

Related types · [`EditedText`](types.md#editedtext) · [`MenuAction`](types.md#menuaction) · [`MultilineOptions`](types.md#multilineoptions)

## Description

For explicit character rules, use [`Door::edit_multiline_with_input`](Door-edit_multiline_with_input.md).

Escape and Ctrl-Z invoke `menu` synchronously on the calling thread. The callback can borrow local state, inspect the current bytes and operate the door. Return `MenuAction::Resume` to restore the editor cursor and continue or `MenuAction::Exit` to finish. Restore any screen cells the menu covers, for example with [`with_window`](Door-with_window.md).

The callback and text borrow cannot escape the call. V6 keeps ownership of its editor bookkeeping and Rust retains ownership of all text storage.

## Errors

The [multiline limits](Door-edit_multiline.md#errors) apply. Nested multiline editing is rejected. A callback error stops editing and returns the error. With panic unwinding enabled, the wrapper resumes the panic after leaving native code and removing the callback.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let mut exits = 0;
let document = door.edit_multiline_with(b"", MultilineOptions::default(), |_, bytes| {
    exits += 1;
    Ok(if bytes.is_empty() && exits == 1 { MenuAction::Resume } else { MenuAction::Exit })
})?;
```

## See also

[`Door::edit_multiline`](Door-edit_multiline.md),
[`Door::with_window`](Door-with_window.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[Rust errors](index.md#errors)
