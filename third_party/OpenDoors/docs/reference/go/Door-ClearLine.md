# `Door.ClearLine` (Go)

Erase from the cursor to the end of the current line.

## Synopsis

```go
func (d *Door) ClearLine() error
```

## Description

The cursor returns to its starting position. Text to the left stays intact. Use this
before overwriting a long value with a shorter value. In plain ASCII mode the library
sends spaces and backspaces and deliberately skips the last column to avoid wrapping
or scrolling. A clear at the final column may erase nothing.

## Return value

Returns `nil` on success.

## Errors

Success does not guarantee erasure of the final column in plain mode. An operation
that triggers native shutdown reports `ErrSessionEnded`.

## Example

On an ANSI screen with room for a status field, preserve the first eight columns.

```go
if err := d.SetCursor(1, 8); err != nil {
    return err
}
if err := d.ClearLine(); err != nil {
    return err
}
return d.Print("Ready")
```

## See also

[`Door.Cursor`](Door-Cursor.md),
[`Door.SetCursor`](Door-SetCursor.md),
[`Door.ClearScreen`](Door-ClearScreen.md),
[`od_clr_line`](../api/od_clr_line.md),
[Go errors](index.md#errors)
