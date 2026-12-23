# `Encoding.Encode` (Go)

Encode application text for a file or record.

## Synopsis

```go
func (e Encoding) Encode(text string) ([]byte, error)
```

## Description

Choose CP437 for legacy data or UTF-8 to retain Unicode. No terminator is appended.
Embedded NULs are retained. There is no display, newline conversion or Telnet framing.
The operation is independent of the active session and its error policy.

## Return value

A new byte slice and nil error.

## Errors

Unrepresentable CP437 output reports `ErrEncoding`. Only `CP437` and `UTF8` are
accepted. `DefaultEncoding` returns `ErrInvalidParameter`.

## Example

The CP437 byte for é is `0x82`.

```go
data, err := opendoors.CP437.Encode("Café")
if err != nil {
    return err
}
fmt.Printf("%x\n", data)
return nil
```

## See also

[`EncodeCP437`](EncodeCP437.md),
[`Encoding.Decode`](Encoding-Decode.md),
[`Door.WriteEncoded`](Door-WriteEncoded.md),
[Go errors](index.md#errors)
