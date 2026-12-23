# `Door.SetUnsolicitedOutput` (Go)

Change automatic kernel output and retrieve its prior state.

## Synopsis

```go
func (d *Door) SetUnsolicitedOutput(enabled bool) (bool, error)
```

## Description

Output starts enabled. Disable it before the first byte of a protocol
exchange and keep it disabled through retries and cleanup. The door can still
send explicit output and read input. Re-enabling runs pending kernel work.
This may display warnings, invoke callbacks, start chat or end the session.

Restore the returned state even on failure. For a whole operation prefer
[Door.WithUnsolicitedOutputDisabled](Door-WithUnsolicitedOutputDisabled.md),
which handles nesting, cleanup and shutdown.

## Return value

The previous enabled flag and an error. False can indicate an already suppressed outer operation.

## Errors

Restoration itself can give `ErrSessionEnded`. Avoid further sends after shutdown.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
previous, err := d.SetUnsolicitedOutput(false)
if err != nil {
    return err
}
_, sendErr := d.WriteRaw([]byte{0x06}, time.Second)
_, restoreErr := d.SetUnsolicitedOutput(previous)
return errors.Join(sendErr, restoreErr)
```

## See also

[`Door.WithUnsolicitedOutputDisabled`](Door-WithUnsolicitedOutputDisabled.md),
[`Door.WriteRaw`](Door-WriteRaw.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
