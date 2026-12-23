# `Door.Elapsed` (Go)

Read the session clock for input and reservation deadlines.

## Synopsis

```go
func (d *Door) Elapsed() (time.Duration, error)
```

## Description

Time starts at native initialization. The clock measures elapsed wall
time in milliseconds. It can jump forward with a host clock adjustment.
OpenDoors prevents a backward adjustment from reducing an observed value.
Compute a deadline once and reuse it across calls. Use `TimeRemaining` to
read the caller’s BBS balance.

## Return value

A `time.Duration` since initialization, valid only for this session.

## Errors

An expired door gives `ErrSessionEnded`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
now, err := d.Elapsed()
if err != nil {
    return err
}
_, ok, err := d.ReadEventUntil(now + 2*time.Second)
if err != nil {
    return err
}
return d.Printf("Received input %t", ok)
```

## See also

[`Door.ReadEventUntil`](Door-ReadEventUntil.md),
[`Door.ReadInputUntil`](Door-ReadInputUntil.md),
[`Reservation.WaitUntil`](Reservation-WaitUntil.md),
[`Door.TimeRemaining`](Door-TimeRemaining.md),
[`od_get_time`](../api/od_get_time.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
