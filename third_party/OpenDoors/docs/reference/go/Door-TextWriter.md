# `Door.TextWriter` (Go)

Adapt display output to a streaming UTF-8 writer.

## Synopsis

```go
func (d *Door) TextWriter() *TextWriter
```

## Description

Create one writer per logical stream. Use it with `fmt.Fprint` or a template. The
writer remembers a trailing CR and an incomplete UTF-8 suffix across writes. Flush
before using another writer or a direct display method. Keep the adapter inside the
session callback. Individual writes serialize. Keep each logical stream together.

## Return value

A new `*TextWriter` implementing `io.Writer` with no pending bytes.

## Errors

Creating the adapter performs no I/O. Calls to `Write` and `Flush` report encoding,
ownership and session errors.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
w := d.TextWriter()
if _, err := fmt.Fprint(w, "Score: ", 42, "\n"); err != nil {
    return err
}
return w.Flush()
```

## See also

[`TextWriter.Write`](TextWriter-Write.md),
[`TextWriter.Flush`](TextWriter-Flush.md),
[`Door.Printf`](Door-Printf.md),
[Go errors](index.md#errors)
