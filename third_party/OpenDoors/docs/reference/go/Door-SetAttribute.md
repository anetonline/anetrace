# `Door.SetAttribute` (Go)

Set the complete IBM-PC display attribute byte.

## Synopsis

```go
func (d *Door) SetAttribute(attr byte) error
```

## Description

Bits 0–2 select the foreground, bit 3 adds intensity, bits 4–6 select the background
and bit 7 requests blink or bright background. For example, `0x1e` selects yellow on
blue. The setting affects subsequent output. Existing cells retain their attributes.
Use a saved cell’s attribute to match text already on screen.

## Return value

Returns `nil` on success.

## Errors

A terminal without suitable support reports `ErrNoANSI`. Supply a byte. The native
leave-unchanged sentinel is outside that range.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.SetAttribute(0x1e)
```

## See also

[`Door.SetColor`](Door-SetColor.md),
[`Door.Cell`](Door-Cell.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[Go errors](index.md#errors)
