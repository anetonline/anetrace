# `Door.ParseAttribute` (Go)

Convert configured color names into an IBM attribute byte.

## Synopsis

```go
func (d *Door) ParseAttribute(description string) (byte, error)
```

## Description

Separate words with spaces or tabs. With the default names, `bright`
adds intensity and `flashing` adds blink. The first recognized color selects
the foreground and the last subsequent color sets the background. Unknown
words are ignored. Set custom `Options.ColorNames` in uppercase. Parsing
does not change the current drawing attribute.

## Return value

The attribute byte. Empty or entirely unknown text yields grey on black (`0x07`) without an error.

## Errors

NUL gives `ErrInvalidParameter` and a strict CP437 conversion failure gives `ErrEncoding`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
attr, err := d.ParseAttribute("bright yellow on blue")
if err != nil {
    return err
}
return d.SetAttribute(attr)
```

## See also

[`Door.SetAttribute`](Door-SetAttribute.md),
[`Door.PrintMarkup`](Door-PrintMarkup.md),
[`od_color_config`](../api/od_color_config.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
