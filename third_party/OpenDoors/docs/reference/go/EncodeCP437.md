# `EncodeCP437` (Go)

Encode text with a custom replacement byte or omit unmappable characters.

## Synopsis

```go
func EncodeCP437(text string, replacement byte) []byte
```

## Description

Choose a nonzero byte to replace each unmappable character or malformed UTF-8
subpart. Zero skips those characters. Use [`CP437.Encode`](Encoding-Encode.md)
for strict conversion.

## Return value

An owned sequence of bytes. Embedded NULs are preserved. No terminator is added.

## Example

```go
withMarker := opendoors.EncodeCP437("é🔑", '*') // 82 2a
without := opendoors.EncodeCP437("é🔑", 0)      // 82
fmt.Printf("%x %x\n", withMarker, without)
```

## See also

[`Encoding.Decode`](Encoding-Decode.md)
