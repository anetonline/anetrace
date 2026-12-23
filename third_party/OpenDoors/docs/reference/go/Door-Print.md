# `Door.Print` (Go)

Display literal text on both screens without appending a newline.

## Synopsis

```go
func (d *Door) Print(a ...any) error
```

## Description

The arguments are combined using `fmt.Sprint`, including its spacing rules for
adjacent non-string values. Bare LF becomes CR LF. An existing CR LF or a standalone
CR is preserved within this call. For split streams use `TextWriter`. The next write
continues at the resulting cursor position.

Percent signs and backticks in the result are literal. Control characters retain their
terminal effects. Text becomes CP437 screen cells. The native library performs any
UTF-8 wire conversion. Success cannot confirm delivery to the peer.

## Return value

Returns `nil` on success.

## Errors

In strict mode, text outside CP437 reports `ErrEncoding` before any part of this
display block is sent. Replacement mode writes `?` for each unavailable glyph. An
operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.Print("Continue? [YN] ")
```

## See also

[`Door.PrintMarkup`](Door-PrintMarkup.md),
[`Door.Repeat`](Door-Repeat.md),
[`Door.Println`](Door-Println.md),
[`Door.WriteEncoded`](Door-WriteEncoded.md),
[`Door.SetColor`](Door-SetColor.md),
[`Door.Printf`](Door-Printf.md),
[`Door.TextWriter`](Door-TextWriter.md),
[`od_disp`](../api/od_disp.md),
[Go errors](index.md#errors)
