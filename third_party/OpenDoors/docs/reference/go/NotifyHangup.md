# `NotifyHangup` (Go)

Report a Unix standard I/O disconnect from any goroutine.

## Synopsis

```go
func NotifyHangup()
```

## Description

On Unix, `Run` and `RunWith` normally register for `SIGHUP` using
`os/signal.Notify` before native initialization. A listener forwards
hangups without acquiring the session lock. Cleanup stops the listener.
The binding sets [`DisableSIGHUP`](settings.md#disableflags) so native
startup and shutdown leave each OS thread's hangup mask alone.

If you set `DisableSIGHUP` yourself in `Setup.BeforeInit`, the binding
skips its listener. Arrange signal delivery before starting the session
and call `NotifyHangup` directly from your own goroutine. This also lets
the host decide which signals should count as disconnects.

The next standard I/O carrier check observes the disconnect. Repeated reports
are harmless. The report cannot be cleared and does not wake a blocked system
call. This also applies to forced-local sessions using standard I/O with a
nonzero baud rate. Socket carrier checks are unaffected.

## Return value

None.

## Errors

This function does not return an error.

## Example

This Unix example uses `os`, `os/signal` and `syscall`. Supply `cfg` and
the session callback `run`. Stopping delivery before closing the channel
lets the listener finish even when the door returns normally.

```go
hup := make(chan os.Signal, 1)
signal.Notify(hup, syscall.SIGHUP)
defer close(hup)
defer signal.Stop(hup)
go func() {
    if _, ok := <-hup; ok {
        od.NotifyHangup()
    }
}()
setup := od.Setup{BeforeInit: func(s *od.Settings) error {
    s.Options.Disabled |= od.DisableSIGHUP
    return nil
}}
return cfg.RunWith(setup, run)
```

## See also

[`Door.Connection`](Door-Connection.md),
[`od_notify_hangup()`](../api/od_notify_hangup.md)
