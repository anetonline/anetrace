# `Door.SetInactivity` (Go)

Replace both idle timers for the active caller.

## Synopsis

```go
func (d *Door) SetInactivity(i Inactivity) error
```

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Use the separate reset operation to record current
activity. Use named fields. The Go structure declares `Warning` before `Timeout`.

## Return value

Returns `nil` on success.

## Errors

An invalid policy reports `ErrInvalidParameter`. An operation that triggers native
shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.SetInactivity(opendoors.Inactivity{
    Timeout: 5 * time.Minute, Warning: 30 * time.Second,
})
```

## See also

[`Door.Inactivity`](Door-Inactivity.md),
[`Door.ResetInactivity`](Door-ResetInactivity.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[Go errors](index.md#errors)
