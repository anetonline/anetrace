# `Door.TelnetBinary` (Go)

Sample the effective Telnet BINARY directions.

## Synopsis

```go
func (d *Door) TelnetBinary() (TelnetStatus, bool, error)
```

## Description

This query reads current transport state without sending a negotiation or waiting for
the peer. Receive and transmit are relative to the door. `TelnetStatus.Mode` is
`BinaryNone`, `BinaryReceive`, `BinaryTransmit` or `BinaryBoth`. The reported flag
records whether a valid peer STATUS reply has arrived. Before then, the inherited
fallback applies.

Input can process a report that changes either direction. Check again after reads. A
later report cannot repair previously translated NVT bytes. IAC escaping stays active
in BINARY mode.

## Return value

A `TelnetStatus` with `Mode` and `Reported`, a presence flag and an error. False with
a nil error means a non-Telnet transport.

## Errors

An absent status is expected on a plain socket or a local session. A failed query can
report `ErrNative`. An operation that triggers native shutdown reports
`ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
status, ok, err := d.TelnetBinary()
if err != nil {
    return err
}
if ok && status.Mode != opendoors.BinaryBoth {
    return errors.New("bidirectional BINARY required")
}
return nil
```

## See also

[`Door.ReadRaw`](Door-ReadRaw.md),
[`Door.WriteRaw`](Door-WriteRaw.md),
[`Config.RegisterFlags`](Config-RegisterFlags.md),
[`od_get_telnet_binary`](../api/od_get_telnet_binary.md),
[Go errors](index.md#errors)
