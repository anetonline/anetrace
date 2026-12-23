# `Door::edit_multiline_with_input` (Rust)

## Synopsis

```rust
pub fn edit_multiline_with_input(&mut self, initial: &[u8], options: MultilineOptions, input: EditorInput, menu: impl FnMut(&mut Door, &[u8]) -> Result<MenuAction>) -> Result<EditedText>
```

Related types · [`EditedText`](types.md#editedtext) · [`EditorInput`](types.md#editorinput) · [`MenuAction`](types.md#menuaction) · [`MultilineOptions`](types.md#multilineoptions)

## Description

Both `EditorInput::Cp437` and `EditorInput::Unrestricted` allow every high
byte as ordinary text, including Greek letters and box-drawing characters.
The editor has no position classes. Editing commands still apply. The menu
receives the current document and can resume or finish editing.

In a UTF-8 session these modes map remote input to CP437 while editing.
`EditorInput::Normal` retains the behavior of [`Door::edit_multiline_with`](Door-edit_multiline_with.md).
The options, returned bytes and errors follow that method.

## Example

```rust
let text = door.edit_multiline_with_input(
    b"", MultilineOptions::default(), EditorInput::Cp437,
    |_, _| Ok(MenuAction::Exit),
)?;
```
