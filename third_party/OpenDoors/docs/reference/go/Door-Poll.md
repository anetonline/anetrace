# `Door.Poll` (Go)

Service the cooperative kernel during application work.

## Synopsis

```go
func (d *Door) Poll() error
```

## Description

Call periodically when calculations or other work keep the door away from normal input
and output for about a second. The kernel processes carrier checks, elapsed time, idle
warnings and pending operator commands. It may collect input without returning a key.
For keyboard polling use the event reader.

## Return value

Returns `nil` on success.

## Errors

Carrier loss, a time limit or an operator action can end the session during the call.
Stop normal work on `ErrSessionEnded`. A generic shutdown does not identify the cause.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
for batch := 0; batch < 10; batch++ {
    if err := d.Poll(); err != nil {
        return err
    }
    // Process one bounded batch of records.
}
return nil
```

## See also

[`Door.Sleep`](Door-Sleep.md),
[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[`od_kernel`](../api/od_kernel.md),
[Go errors](index.md#errors)
