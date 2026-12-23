# `Door.Finish` (Go)

End the session immediately with a native error level and a disconnect choice.

## Synopsis

```go
func (d *Door) Finish(level int32, hangup bool) error
```

## Description

Returning from the session callback normally performs `Finish(0, false)`
for you. Use this method for early shutdown. Pass `hangup` true to request
a remote disconnect after draining pending output. False leaves the
connection for the launching BBS. `level` goes to native shutdown. The Go
binding returns control to the application, which chooses the process exit
status separately.

Cleanup removes retained popups, runs the exit hook, updates supported
drop files and closes the log. All door copies expire. With notifications
enabled you may still drain pending observations before the callback returns.

## Return value

Nil on successful cleanup. Return this result from the callback to propagate it.

## Errors

This waits for the active operation. Repeated shutdown gives `ErrSessionEnded`. Failures writing a log or drop file can give `ErrNative`. A cleanup error does not reopen the session.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.Finish(7, false)
```

## See also

[`Config.Run`](Config-Run.md),
[`Door.Hangup`](Door-Hangup.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[`od_exit`](../api/od_exit.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
