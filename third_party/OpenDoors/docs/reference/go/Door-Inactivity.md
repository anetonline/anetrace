# `Door.Inactivity` (Go)

Inspect the active idle policy.

## Synopsis

```go
func (d *Door) Inactivity() (Inactivity, error)
```

## Description

Timeout is the full idle interval. Warning is the lead time before expiry. Both are
whole seconds from 0 through 32767. Warning cannot exceed timeout. Zero warning
disables the advance message. Two zeros disable idle checking. Changing these values
does not grant session minutes. Read again after making changes. Modifying the
returned copy leaves the session unchanged.

## Return value

An `Inactivity` with `Timeout` and `Warning` as durations and a nil error.

## Errors

An operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
policy, err := d.Inactivity()
if err != nil {
    return err
}
return d.Printf("Idle limit: %v\n", policy.Timeout)
```

## See also

[`Door.ResetInactivity`](Door-ResetInactivity.md),
[`Door.TimeRemaining`](Door-TimeRemaining.md),
[`Door.SetInactivity`](Door-SetInactivity.md),
[Go errors](index.md#errors)
