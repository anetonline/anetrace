# `Door.OpenLog` (Go)

Begin activity logging during a session.

## Synopsis

```go
func (d *Door) OpenLog(path string) error
```

## Description

Use `Config.LogFile` for startup logging. To start later, pass a path
of up to 79 bytes or an empty string for the configured name. The native
logger appends a dated separator and caller entry, then records events
and [Door.Log](Door-Log.md) messages. `Options.LogDisabled` suppresses file
operations. An open stream keeps the original filename until shutdown.

## Return value

Nil when opened, already open with an empty path argument, or disabled by native policy.

## Errors

Supplying a nonempty path once logging is configured gives `ErrBusy`. An overlong path gives `ErrInvalidParameter`. File, time and startup record failures can give `ErrNative`. Use native path bytes on Unix and ASCII paths on Windows. Embedded NULs give `ErrInvalidParameter` and non-ASCII Windows paths give `ErrEncoding`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
if err := d.OpenLog("activity.log"); err != nil {
    return err
}
return d.Log("Entered message editor")
```

## See also

[`Door.Log`](Door-Log.md),
[`Config.RunWith`](Config-RunWith.md),
[`od_log_open`](../api/od_log_open.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
