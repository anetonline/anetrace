# `Door.KeyPending` (Go)

Check for input without consuming the next key.

## Synopsis

```go
func (d *Door) KeyPending() (bool, error)
```

## Description

Use this as a hint to interrupt a long calculation. A queued byte can be the start of
a multibyte character, and a replayed sample can be waiting in the decoder. A true
result does not guarantee that a blocking read can finish immediately. Use the event
poll when the next step requires a complete key.

## Return value

A boolean and nil error. Ignore the boolean if the error is non-nil.

## Errors

An operation that triggers native shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
pending, err := d.KeyPending()
if err != nil {
    return err
}
if pending {
    return d.Println("Input waiting")
}
return nil
```

## See also

[`Door.ReadEventTimeout`](Door-ReadEventTimeout.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`od_key_pending`](../api/od_key_pending.md),
[Go errors](index.md#errors)
