# `TextWriter.Write` (Go)

Feed UTF-8 bytes to a display stream.

## Synopsis

```go
func (w *TextWriter) Write(p []byte) (int, error)
```

## Description

The slice may end partway through a character. A subsequent write completes the
sequence. A leading LF after a previous trailing CR completes one CR LF. Writes apply
the configured CP437 policy to complete characters. The writer retains a copy of
pending bytes.

## Return value

`len(p), nil` on acceptance, including any incomplete suffix. The count describes
input bytes before conversion or newline expansion.

## Errors

A strict encoding failure returns `0, ErrEncoding` and accepts none of this call. A
prefix accepted by an earlier call remains pending. The writer shares the door’s
lifetime.

## Example

Write the two UTF-8 bytes for é separately inside the callback.

```go
w := d.TextWriter()
if _, err := w.Write([]byte{0xc3}); err != nil {
    return err
}
if _, err := w.Write([]byte{0xa9, '\n'}); err != nil {
    return err
}
return w.Flush()
```

## See also

[`Door.TextWriter`](Door-TextWriter.md),
[`TextWriter.Flush`](TextWriter-Flush.md),
[`Door.WriteEncoded`](Door-WriteEncoded.md),
[Go errors](index.md#errors)
