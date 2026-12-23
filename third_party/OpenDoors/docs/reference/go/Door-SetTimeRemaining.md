# `Door.SetTimeRemaining` (Go)

Replace the live minute counter.

## Synopsis

```go
func (d *Door) SetTimeRemaining(t time.Duration) error
```

## Description

Use whole minutes from zero through 32766, leaving room for any startup deduction. If
the launcher granted 90 minutes and the door withheld 30, a balance of 5 can be
written back as 35 to an eligible legacy record. DOOR32.SYS and BBSDEV.DRP stay
unchanged. A live zero balance means no time left. A zero startup cap removes the cap.
This replaces the current balance rather than adding a duration. Check the current
value first if enforcing a smaller limit.

## Return value

Returns `nil` on success.

## Errors

An invalid balance reports `ErrInvalidParameter`. An operation that triggers native
shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.SetTimeRemaining(5 * time.Minute)
```

## See also

[`Door.TimeRemaining`](Door-TimeRemaining.md),
[`Door.ResetInactivity`](Door-ResetInactivity.md),
[`od_exit`](../api/od_exit.md),
[Go errors](index.md#errors)
