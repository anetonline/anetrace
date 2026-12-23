# `Door.EditText` (Go)

Edit a message in a rectangular region and return its final contents.

## Synopsis

```go
func (d *Door) EditText(initial string, o TextEditor) (string, error)
```

## Description

To accept all high bytes as text, use [EditTextCP437](Door-EditTextCP437.md).
The default editor follows the native compiler's plain `char` signedness.

Pass an empty string to compose a message or supply the existing text to edit.
The editor needs ANSI or AVATAR cursor addressing. Input and storage use CP437,
including in a UTF-8 session. The binding converts between CP437 and Go strings
and owns the edit buffer. It leaves `initial` untouched.

### TextEditor options

| Field | Default and effect |
| --- | --- |
| `Area *Rect` | `nil` covers columns 0–79 and rows 0–22. A custom rectangle uses inclusive zero-based edges, must fit the active window and must span at least two columns and two rows. AVATAR indices must be at most 254. |
| `Capacity int` | Maximum encoded bytes, excluding the terminator. Zero starts with the larger of 4096 and the encoded length of `initial`. An explicit capacity must fit the initial text and be below 2,147,483,647. |
| `Grow bool` | False keeps a fixed buffer. The editor rings the bell and rejects input that would overflow it. True lets the editor allocate more space. |
| `Format TextFormat` | Select how to store breaks and wrap lines using the table below. |
| `OnMenu func(*EditorMenu) (bool, error)` | Escape or Ctrl-Z invokes this callback. With no callback, either key finishes successfully and keeps the edits. |

### Line and paragraph breaks

| Format | Stored text |
| --- | --- |
| `od.ParagraphBreaks` (default) | Word wrap for display. Save a break only between paragraphs. |
| `od.LineBreaks` | Word wrap new input and store breaks at logical line ends. |
| `od.NoWordWrap` | Keep explicit line breaks and disable automatic word wrap. |
| `od.FTSCMessage` | Use CR for paragraph breaks, ignore LF and hide FTSC control lines beginning with Ctrl-A from the visible line index. |

The first three formats follow the existing line endings when possible and
use LF for new text without an established convention.

### Editing keys

| Keys | Action |
| --- | --- |
| Arrows, Home, End | Move the cursor by character or line, or to a line boundary. |
| Page Up, Page Down | Move one editor page. |
| Insert | Toggle between insert (initial mode) and overwrite. |
| Delete, Backspace, Ctrl-Y | Delete at the cursor, delete before it, or delete the current line. |
| Tab | Move to the next eight-column stop. Insert mode fills with spaces. |
| Enter | Insert a break. Overwrite mode advances to the next line when one exists. |
| Escape, Ctrl-Z | Open the application menu or finish editing. |

### Saving and discarding

`OnMenu` runs synchronously. Return `false, nil` to resume editing,
`true, nil` to finish, or an error to stop. Use [EditorMenu.Popup](EditorMenu-Popup.md)
inside it. Calling `d.Popup` would reenter the busy session.
The callback has no text parameter. Decide what to do with the result
after `EditText` returns. Keep the original if the caller chooses to discard.

## Return value

The final text and a nil error on normal exit. Both exit keys preserve edits.
There is no separate cancel result. Save the returned string explicitly if it
should persist. Check the error before using the text.

## Errors

An invalid area, format, capacity or embedded NUL gives `ErrInvalidParameter`.
Initial text must be representable in CP437 even in replacement mode (`ErrEncoding`).
Missing screen support gives `ErrNoANSI`. Allocation can fail with `ErrNative`.
A menu error is returned when native editing otherwise succeeds. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` inside the session callback. Escape in the popup resumes editing. This example keeps the selected version in memory.

```go
original := "First draft"
save := false
text, err := d.EditText(original, od.TextEditor{
    Area: &od.Rect{Left: 0, Top: 2, Right: 79, Bottom: 21},
    Capacity: 8192,
    Format: od.ParagraphBreaks,
    OnMenu: func(m *od.EditorMenu) (bool, error) {
        choice, err := m.Popup(od.PopupMenu{
            Title: "Message", Left: 28, Top: 8, AllowCancel: true,
            Items: []string{"^Save", "^Continue", "^Discard"},
        })
        if err != nil {
            return false, err
        }
        save = choice == 0
        return save || choice == 2, nil
    },
})
if err != nil {
    return err
}
if save {
    original = text
}
return d.Printf("Message length in UTF-8 bytes %d", len(original))
```

## See also

[`EditorMenu.Popup`](EditorMenu-Popup.md),
[`Door.EditField`](Door-EditField.md),
[`Door.ReadLine`](Door-ReadLine.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
