# `Door.EditTextCP437` (Go)

Edit a multiline message allowing all CP437 high bytes.

## Synopsis

```go
func (d *Door) EditTextCP437(initial string, o TextEditor) (string, error)
```

## Description

This method accepts the same [options and menu callback as EditText](Door-EditText.md).
It enables [EFLAG_CP437](../constants/input.md#eflag_cp437), so accented
letters, Greek letters and box-drawing characters can all be entered.
In a UTF-8 session the native editor maps remote input to CP437.
Editing commands still apply.

## Return value

The edited message as a Go string and an error, as for [EditText](Door-EditText.md).

## Example

```go
message, err := d.EditTextCP437("", od.TextEditor{Capacity: 2048})
```
