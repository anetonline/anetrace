# `Door::edit_multiline` (Rust)

Edit a byte document until Escape or Ctrl-Z.

## Synopsis

```rust
pub fn edit_multiline(&mut self, initial: &[u8], options: MultilineOptions) -> Result<EditedText>
```

Related types · [`EditedText`](types.md#editedtext) · [`MultilineOptions`](types.md#multilineoptions)

## Description

For portable high-byte input use [`Door::edit_multiline_with_input`](Door-edit_multiline_with_input.md).

`MultilineOptions::default()` uses the top-left 80 columns and 23 rows, paragraph wrapping, a fixed capacity of 3999 bytes and no growth. Set `area` to `Some(Rect)` for a zero-based inclusive rectangle. `capacity` excludes the terminator. With `grow: true`, Rust owns the buffer across native resize requests. Otherwise the editor rejects input beyond capacity. `EditedText` gives the resulting `bytes` and final usable `capacity`.

Choose `TextFormat::Paragraphs` to wrap for display, `Lines` to store wrapped breaks, `NoWordWrap` for explicit line breaks or `Ftsc` for CR paragraphs and hidden FTSC control lines. Both exit keys retain changes. Use `edit_multiline_with` to offer a menu.

## Errors

The initial document must fit the chosen capacity and contain no NUL. The total allocation including its terminator must fit `u32`. The editor needs ANSI or AVATAR and a rectangle at least two cells wide and high inside the active window. Reentry returns `Error::Unsupported`. A pending partial character or replay byte yields `Error::Unsupported`. Finish the decoded read or call [`clear_input`](Door-clear_input.md). Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let options = MultilineOptions { grow: true, ..Default::default() };
let document = door.edit_multiline(b"Draft", options)?;
```

## See also

[`Door::edit_multiline_with`](Door-edit_multiline_with.md),
[`Door::edit_field`](Door-edit_field.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[Rust errors](index.md#errors)
