# `EditorMenu.Popup` (Go)

Ask a question while the multiline editor is suspended.

## Synopsis

```go
func (m *EditorMenu) Popup(menu PopupMenu) (int, error)
```

## Description

Use the `*EditorMenu` passed to `TextEditor.OnMenu`. Its lifetime is one
invocation, including any copies. Use the [ordinary popup options](Door-Popup.md)
with fresh items on an unused level. The popup closes before control returns
to the editor. `Keep` and resuming a retained menu are unavailable here.

## Return value

The zero-based index or a negative navigation result such as `od.PopupCancel`. The callback decides whether editing resumes.

## Errors

Expired handles give `ErrSessionEnded`. Empty items, `Keep` or an invalid menu give `ErrInvalidParameter`. Popup encoding and screen errors propagate.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` inside the session callback. Choose Finish to return the text.

```go
text, err := d.EditText("", od.TextEditor{
    Grow: true,
    OnMenu: func(m *od.EditorMenu) (bool, error) {
        i, err := m.Popup(od.PopupMenu{
            Items: []string{"^Finish", "^Resume"}, AllowCancel: true,
        })
        return i == 0, err
    },
})
if err != nil {
    return err
}
return d.Println(text)
```

## See also

[`Door.EditText`](Door-EditText.md),
[`Door.Popup`](Door-Popup.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[Go errors](index.md#errors)
