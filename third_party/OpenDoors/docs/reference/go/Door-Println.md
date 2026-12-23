# `Door.Println` (Go)

Display literal text on both screens and end the line.

## Synopsis

```go
func (d *Door) Println(a ...any) error
```

## Description

The arguments are combined using `fmt.Sprintln`, including spaces between values and a
final newline. Bare LF becomes CR LF. An existing CR LF or a standalone CR is
preserved within this call. For split streams use `TextWriter`. Calling without
arguments writes a blank line.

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
return d.Println("Score:", 42)
```

## See also

[`Door.Print`](Door-Print.md),
[`Door.WriteEncoded`](Door-WriteEncoded.md),
[`Door.SetColor`](Door-SetColor.md),
[`Door.Printf`](Door-Printf.md),
[`Door.TextWriter`](Door-TextWriter.md),
[`od_disp`](../api/od_disp.md),
[Go errors](index.md#errors)
