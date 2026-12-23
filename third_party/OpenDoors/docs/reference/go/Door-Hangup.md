# `Door.Hangup` (Go)

End the session and request disconnection.

## Synopsis

```go
func (d *Door) Hangup() error
```

## Description

Choose this only when the launcher should disconnect the caller. For a normal menu
exit, return from the callback. The request is passed to the native shutdown path.
Actual disconnection depends on the transport. All copies and adapters expire
together. Return immediately to `Run`.

## Return value

Returns `nil` on success.

## Errors

A native shutdown error reports `ErrNative`. A second call returns `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.Print("Disconnect? [YN] "); err != nil {
    return err
}
choice, err := d.Answer("YN")
if err != nil {
    return err
}
if choice == 'Y' {
    return d.Hangup()
}
return nil
```

## See also

[`Door.Finish`](Door-Finish.md),
[`Config.Run`](Config-Run.md),
[`Door.Connection`](Door-Connection.md),
[`od_exit`](../api/od_exit.md),
[Go errors](index.md#errors)
