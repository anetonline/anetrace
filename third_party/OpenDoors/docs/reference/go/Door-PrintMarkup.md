# `Door.PrintMarkup` (Go)

Interpret native color codes in trusted display text.

## Synopsis

```go
func (d *Door) PrintMarkup(text string) error
```

## Description

The default delimiter is a backtick. Enclose a color description between
two delimiters. The description changes the drawing attribute for following
text. An unmatched opening delimiter can consume the rest of the string.
`Settings.Options.ColorDelimiter` and `ColorChar` control the native codes.

Percent signs are literal and line endings pass through unchanged. Build
formatted strings in Go. Use [Door.Print](Door-Print.md) for caller-supplied
content so color codes stay literal.

## Return value

Nil when native formatting succeeds. Color changes can outlast this call.

## Errors

NUL gives `ErrInvalidParameter`. Strict conversion gives `ErrEncoding` for non-CP437 text. Native allocation and size failures can give `ErrNative`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.PrintMarkup("\x60bright yellow\x60Ready 100%\x60grey\x60\r\n")
```

## See also

[`Door.Print`](Door-Print.md),
[`Door.Printf`](Door-Printf.md),
[`Door.ParseAttribute`](Door-ParseAttribute.md),
[`od_printf`](../api/od_printf.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
