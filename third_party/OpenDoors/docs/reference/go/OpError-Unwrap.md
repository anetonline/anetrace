# `OpError.Unwrap` (Go)

Expose the portable cause of a native operation failure.

## Synopsis

```go
func (e *OpError) Unwrap() error
```

## Description

Use `errors.As` to find `*opendoors.OpError` even inside joined results. Its `Op`
names the operation and `NativeCode` records the toolkit diagnostic. Use `errors.Is`
to match `Err` through `Unwrap`. Validation errors can be returned without an
`OpError`.

## Return value

The underlying `Err` field. Use `errors.Is` on the original error to include other
joined failures.

## Errors

This accessor does not contact the session. Call it on a non-nil error pointer.

## Example

Inside the session callback, inspect errors from the active door `d`.

```go
err := d.SetCursor(0, 0)
var op *opendoors.OpError
if errors.As(err, &op) {
    if errors.Is(op.Unwrap(), opendoors.ErrNoANSI) {
        return d.Println("Plain mode")
    }
}
return err
```

## See also

[`OpError.Error`](OpError-Error.md),
[`Config.Run`](Config-Run.md),
[Go errors](index.md#errors)
