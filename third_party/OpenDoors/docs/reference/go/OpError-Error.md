# `OpError.Error` (Go)

Format the operation and native code.

## Synopsis

```go
func (e *OpError) Error() string
```

## Description

Use `errors.As` to find `*opendoors.OpError` even inside joined results. Its `Op`
names the operation and `NativeCode` records the toolkit diagnostic. Use `errors.Is`
to match `Err` through `Unwrap`. Validation errors can be returned without an
`OpError`.

## Return value

A diagnostic string containing the operation, cause and native code.

## Errors

This accessor does not contact the session. Call it on a non-nil error pointer.

## Example

Inside the session callback, inspect errors from the active door `d`.

```go
err := d.SetCursor(0, 0)
var op *opendoors.OpError
if errors.As(err, &op) {
    return fmt.Errorf("screen: %s", op.Error())
}
return err
```

## See also

[`OpError.Unwrap`](OpError-Unwrap.md),
[`Config.Run`](Config-Run.md),
[Go errors](index.md#errors)
