# `Door.Printf` (Go)

Format a Go value and display the result.

## Synopsis

```go
func (d *Door) Printf(format string, a ...any) error
```

## Description

The format string and arguments go to `fmt.Sprintf`. Pass user text as a value for
`%s`. A literal percent in the format string is written as `%%`. The result goes
through the same CP437 conversion and bare-LF expansion as `Print`. No newline is
added automatically.

## Return value

Returns `nil` on success.

## Errors

Formatting mismatches use Go formatting diagnostics in the output. In strict mode,
text outside CP437 reports `ErrEncoding` before any part of this display block is
sent. Replacement mode writes `?` for each unavailable glyph. An operation that
triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
score := 42
return d.Printf("Score: %d (75%% complete)\n", score)
```

## See also

[`Door.Print`](Door-Print.md),
[`Door.Println`](Door-Println.md),
[`Door.TextWriter`](Door-TextWriter.md),
[`od_disp`](../api/od_disp.md),
[Go errors](index.md#errors)
