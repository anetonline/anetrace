# `Door.RawStream` (Go)

Adapt the remote connection to Go byte streams.

## Synopsis

```go
func (d *Door) RawStream() *RawStream
```

## Description

The returned adapter shares the session and transport. Each new adapter has
independent read and write deadlines, initially unset. Share the pointer between
goroutines. Reads and writes take turns with every other session operation. Use one adapter with `io.ReadFull` when a protocol requires an
exact record. Suppress unsolicited output around the entire exchange.

## Return value

A new `*RawStream` implementing `io.Reader` and `io.Writer`. Closing the session
expires the adapter.

## Errors

Construction cannot fail. The first I/O operation checks transport availability and
session state.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
stream := d.RawStream()
if err := stream.SetReadDeadline(time.Now().Add(time.Second)); err != nil {
    return err
}
var header [2]byte
_, err := io.ReadFull(stream, header[:])
return err
```

## See also

[`RawStream.SetDeadline`](RawStream-SetDeadline.md),
[`RawStream.Read`](RawStream-Read.md),
[`RawStream.Write`](RawStream-Write.md),
[`Door.WithUnsolicitedOutputDisabled`](Door-WithUnsolicitedOutputDisabled.md),
[Go errors](index.md#errors)
