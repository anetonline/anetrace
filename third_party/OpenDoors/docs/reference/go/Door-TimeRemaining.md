# `Door.TimeRemaining` (Go)

Read the live session balance in whole minutes.

## Synopsis

```go
func (d *Door) TimeRemaining() (TimeRemaining, error)
```

## Description

The cooperative kernel updates the native counter. Poll first after lengthy
computation. A counter saturated at 32767 cannot distinguish unlimited time from a
distant deadline. A smaller balance is finite. Negative native values read as zero.

## Return value

A `TimeRemaining` and nil error. Test `AtMaximum` before using `Duration`, which is
zero for a saturated counter.

## Errors

An operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
left, err := d.TimeRemaining()
if err != nil {
    return err
}
if !left.AtMaximum && left.Duration < 2*time.Minute {
    return d.Println("Finish this round")
}
return nil
```

## See also

[`Door.Poll`](Door-Poll.md),
[`Door.Inactivity`](Door-Inactivity.md),
[`Door.SetTimeRemaining`](Door-SetTimeRemaining.md),
[`od_kernel`](../api/od_kernel.md),
[Go errors](index.md#errors)
