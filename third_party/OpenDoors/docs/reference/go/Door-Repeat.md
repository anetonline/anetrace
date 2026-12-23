# `Door.Repeat` (Go)

Repeat one character with normal cursor movement and wrapping.

## Synopsis

```go
func (d *Door) Repeat(ch rune, count int) error
```

## Description

Supply a Unicode rune and a count from 0 through 2,147,483,647.
The binding converts the rune to CP437 and splits long runs into groups
of at most 255. AVATAR compresses runs on the wire. Prefer printable
characters because remote handling of repeated controls varies.

## Return value

Nil after dispatch. A count of zero produces no output. There is no remote delivery confirmation.

## Errors

An invalid rune or count gives `ErrInvalidParameter`. An unrepresentable character gives `ErrEncoding` in strict mode and becomes `?` in replacement mode.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.Repeat('─', 40)
```

## See also

[`Door.Print`](Door-Print.md),
[`Door.WriteCells`](Door-WriteCells.md),
[`od_repeat`](../api/od_repeat.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
