# `Door.ResetInactivity` (Go)

Start a new idle interval and rearm the warning.

## Synopsis

```go
func (d *Door) ResetInactivity() error
```

## Description

Use this after meaningful protocol progress. The current time becomes the last
activity time. The configured policy, session minutes, queued keys and current I/O
deadlines are unchanged. Resetting the timer does not enable disabled checks or
reverse a shutdown already in progress.

## Return value

Returns `nil` on success.

## Errors

An unavailable native input queue can report `ErrNative`. An operation that triggers
native shutdown reports `ErrSessionEnded`.

## Example

During a remote transfer with unsolicited output suppressed, allow one second
for the peer to acknowledge the block. Only an ACK (0x06) counts as progress.

```go
var reply [1]byte
n, err := d.ReadRaw(reply[:], time.Second)
if err != nil {
    return err
}
if n == 1 && reply[0] == 0x06 {
    return d.ResetInactivity()
}
return nil
```

## See also

[`Door.Inactivity`](Door-Inactivity.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`Door.Poll`](Door-Poll.md),
[`od_reset_inactivity`](../api/od_reset_inactivity.md),
[Go errors](index.md#errors)
