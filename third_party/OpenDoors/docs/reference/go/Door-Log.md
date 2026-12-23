# `Door.Log` (Go)

Append and flush one message to the configured activity log.

## Synopsis

```go
func (d *Door) Log(message string) error
```

## Description

Set `Config.LogFile` before startup or call [Door.OpenLog](Door-OpenLog.md)
during the session. Supply plain text without line endings or
controls. The binding applies the CP437 conversion policy. The library adds the local
time and a line ending. Keeping the message within 67 characters keeps the entry under
80 columns. An explicit flush completes before the call returns.

## Return value

Returns `nil` on success.

## Errors

An unconfigured log reports `ErrUnsupported`. Controls report `ErrInvalidParameter`.
Strict conversion can report `ErrEncoding`. A native write or flush failure can report
`ErrNative`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.Log("Caller opens scoreboard")
```

## See also

[`Config.Run`](Config-Run.md),
[`Door.User`](Door-User.md),
[`od_log_open`](../api/od_log_open.md),
[`od_log_write`](../api/od_log_write.md),
[Go errors](index.md#errors)
