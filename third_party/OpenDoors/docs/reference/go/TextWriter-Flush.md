# `TextWriter.Flush` (Go)

Finish the current text stream.

## Synopsis

```go
func (w *TextWriter) Flush() error
```

## Description

Flush resolves a pending incomplete character and clears the remembered carriage
return on success. It also flushes native standard output on the Unix stdio transport.
It cannot confirm delivery. The writer remains usable.

## Return value

Returns `nil` on success.

## Errors

Strict mode returns `ErrEncoding` and leaves incomplete bytes pending. Complete the
character and flush again. Replacement mode emits one question mark for the unfinished
prefix. A native flush failure can occur after output.

## Example

Flush before switching to keyboard input in the callback.

```go
w := d.TextWriter()
if _, err := w.Write([]byte("Ready\n")); err != nil {
    return err
}
return w.Flush()
```

## See also

[`TextWriter.Write`](TextWriter-Write.md),
[`Door.TextWriter`](Door-TextWriter.md),
[Go errors](index.md#errors)
