# `Door.EditField` (Go)

Edit a single formatted field and handle form navigation.

## Synopsis

```go
func (d *Door) EditField(f Field) (string, EditAction, error)
```

## Description

Supply an `od.Field`. `Row` and `Column` are zero-based. Set `Normal` and
`Highlight` to complete IBM attributes for the final and active displays.
`Blank` defaults to a space and supplies the fill or password mask.
A nonempty `Value` enables `od.EditExisting` automatically. An overlong
starting value is truncated to the represented length before cancellation
can restore it.

### Format

`Format` represents up to 80 stored positions. Leave room for a trailing
working cell **before** the last column, even with `ShowSize`. Unquoted
spaces are ignored. Quote literals with matching single or double quotes.
For example, `"###'-'####"` stores seven digits and the inserted hyphen.
Format letters are case-insensitive.

| Mask | Input |
| --- | --- |
| `#`, `%`, `9` | Digit only, digit or space, or a digit, decimal point or sign, respectively. |
| `?`, `*` | Any non-command input, or printable input. |
| `A`, `X` | ASCII letters and spaces, with digits also permitted by `X`. |
| `U`, `L`, `M` | Letters and spaces converted to upper, lower or name case. |
| `C` | City name with title casing and selected punctuation. |
| `D`, `T`, `H` | Date characters, telephone characters or one hexadecimal digit. |
| `F`, `W` | Filename or path characters. `F` uppercases letters and `W` preserves case. |
| `Y` | Yes or no, stored as `Y` or `N`. |

Validate complete values such as dates in the application.
See the [full character sets](../api/od_edit_str.md#format-string).

### FieldOptions

Combine flags with the Go bitwise OR operator. Zero enables ordinary editing.

| Flag | Effect |
| --- | --- |
| `NoRedraw` | Skip routine initial and final redraws. |
| `FieldMode` | Allow Tab or Down for next, Shift-Tab or Up for previous. |
| `EditExisting` | Start with `Value`. |
| `StrictInput` | Keep positions aligned by disabling insertion, Delete and mid-field Backspace. |
| `Password` | Echo `Blank` for stored characters. The returned value is unmasked. |
| `AllowCancel` | Escape restores the starting value. |
| `FillString` | Require all positions, including literals, before acceptance. |
| `AutoEnter` | Try to accept when full. |
| `AutoDelete` | The first ordinary character replaces the old value. Navigation preserves it. |
| `KeepBlank` | Leave unused fill characters on screen. |
| `PermanentLiterals` | Display fixed literals throughout editing and disable insertion. |
| `LeaveBlank` | Return empty text when only leading literals remain. |
| `ShowSize` | Omit the extra displayed cursor cell. |
| `CP437Field` | Accept Latin CP437 letters in text classes and high bytes in `*` positions. |
| `Unrestricted` | Accept non-C0 bytes unchanged in editable positions. Overrides `CP437Field`. |

With either flag, the editor maps remote UTF-8 input to CP437 in a UTF-8
session. See the [byte classes and case pairs](../api/od_edit_str.md#eight-bit-input).
Greek letters are allowed in printable positions and excluded from letter classes.

Use Left, Right, Home and End to move. Insert toggles overwrite when allowed.
Ctrl-Y clears the field. Enter or Ctrl-Z attempts to accept the value.

## Return value

The edited string, an `EditAction` and an error. On success, handle
`od.EditAccept`, `od.EditCancel`, `od.EditPrevious` or `od.EditNext`.
The navigation results include the value of the field being left.

## Errors

Invalid placement, unknown flags, an empty or invalid mask and embedded
NULs give `ErrInvalidParameter`. The format, value and mask character always
require CP437 (`ErrEncoding`). Use an ANSI or AVATAR terminal. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
value, action, err := d.EditField(od.Field{
    Row: 3, Column: 12, Format: "###'-'####",
    Normal: 0x07, Highlight: 0x1f, Blank: '_',
    Options: od.FillString | od.AllowCancel | od.PermanentLiterals,
})
if err != nil || action == od.EditCancel {
    return err
}
return d.Println(value)
```

## See also

[`Door.ReadLineRange`](Door-ReadLineRange.md),
[`Door.EditText`](Door-EditText.md),
[`od_edit_str`](../api/od_edit_str.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
