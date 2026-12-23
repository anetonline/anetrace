# `Encoding.Decode` (Go)

Decode a complete record into application text.

## Synopsis

```go
func (e Encoding) Decode(data []byte) (string, error)
```

## Description

Select the charset of the original record. CP437 maps one byte at a time, preserving
control bytes below 32. UTF-8 requires complete character sequences. Embedded NULs are
retained. There is no display, newline conversion or Telnet framing. The operation is
independent of the active session and its error policy.

## Return value

A decoded UTF-8 string and nil error.

## Errors

Malformed UTF-8 input reports `ErrEncoding`. Only `CP437` and `UTF8` are accepted.
`DefaultEncoding` returns `ErrInvalidParameter`.

## Example

The CP437 byte for é is `0x82`.

```go
text, err := opendoors.CP437.Decode([]byte("Caf\x82"))
if err != nil {
    return err
}
fmt.Println(text)
return nil
```

## See also

[`Encoding.Encode`](Encoding-Encode.md),
[`Door.WriteEncoded`](Door-WriteEncoded.md),
[Go errors](index.md#errors)
