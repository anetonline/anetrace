# `Door.Sleep` (Go)

Pause while continuing to service the session.

## Synopsis

```go
func (d *Door) Sleep(duration time.Duration) error
```

## Description

Pass a nonnegative `time.Duration`. Finite waits round up to whole milliseconds. The
maximum is 4,294,967,294 ms. A zero delay still services the kernel. Longer sleeps are
broken into short waits with periodic polling. Pending operator activity and
scheduling can extend elapsed wall time. This operation does not consume a key or
reset the caller’s idle timer.

## Return value

Returns `nil` on success.

## Errors

Invalid or excessive delays report `ErrInvalidParameter`. `WaitForever` is invalid
here. An operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.Println("Get ready"); err != nil {
    return err
}
if err := d.Sleep(500 * time.Millisecond); err != nil {
    return err
}
return d.Println("Go!")
```

## See also

[`Door.Poll`](Door-Poll.md),
[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`od_sleep`](../api/od_sleep.md),
[`od_kernel`](../api/od_kernel.md),
[Go errors](index.md#errors)
