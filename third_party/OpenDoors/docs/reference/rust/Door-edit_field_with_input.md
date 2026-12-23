# `Door::edit_field_with_input` (Rust)

## Synopsis

```rust
pub fn edit_field_with_input(&mut self, format: &str, initial: Option<&[u8]>, options: FieldOptions, input: EditorInput) -> Result<EditedField>
```

Related types · [`EditedField`](types.md#editedfield) · [`EditorInput`](types.md#editorinput) · [`FieldOptions`](types.md#fieldoptions)

## Description

Use `EditorInput::Cp437` to allow Latin CP437 letters in text classes and all
high bytes in printable positions. Greek letters are excluded from letter
classes. `EditorInput::Unrestricted` accepts non-C0 bytes unchanged in any
editable position. Both modes keep editing commands and quoted literals.
See the [byte classes and case pairs](../api/od_edit_str.md#eight-bit-input).

In a UTF-8 session these modes map remote input to CP437 while editing.
`EditorInput::Normal` retains the behavior of [`Door::edit_field`](Door-edit_field.md).
The options, returned bytes and errors follow that method.

## Example

```rust
let name = door.edit_field_with_input(
    "MMMMMMMMMMMM", None, FieldOptions::default(), EditorInput::Cp437,
)?;
```
