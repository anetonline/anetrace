# `RawStream.SetWriteDeadline` (Go)

Set the absolute write deadline for a raw stream.

## Synopsis

```go
func (r *RawStream) SetWriteDeadline(t time.Time) error
```

## Description

Supply a `time.Time` for subsequent calls. A zero time removes the limit.
The adapter checks the deadline when it obtains the session lock. If it
has expired, the operation returns `ErrTimeout` before starting I/O.
Changes do not interrupt an active call or wake a queued goroutine. A deadline applies across multiple calls, so partial progress cannot
extend it. The other direction keeps its previous deadline.

## Return value

Returns `nil` on success.

## Errors

A deadline farther than 4,294,967,294 milliseconds in the future returns
`ErrInvalidParameter` and leaves previous settings unchanged.

## Example

Use the callback’s `*opendoors.Door` to create the adapter.

```go
s := d.RawStream()
if err := s.SetWriteDeadline(time.Now().Add(2 * time.Second)); err != nil {
    return err
}
// Transfer a frame within this budget.
return s.SetWriteDeadline(time.Time{})
```

## See also

[`Door.RawStream`](Door-RawStream.md),
[`RawStream.Read`](RawStream-Read.md),
[`RawStream.Write`](RawStream-Write.md),
[Go errors](index.md#errors)
