# `Door.ClearInput` (Go)

Discard queued input and reset the decoder.

## Synopsis

```go
func (d *Door) ClearInput() error
```

## Description

Clears native type-ahead, any partial UTF-8 character, replayed input and the pending
CR LF pairing state. This affects both local and remote keys. Use it only when losing
already received data is acceptable. Raw reads can recover a saved UTF-8
prefix without clearing the queue.

## Return value

Returns `nil` on success.

## Errors

A native queue failure can report `ErrNative`. An operation that triggers native
shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.ClearInput(); err != nil {
    return err
}
if err := d.Print("Press a new key"); err != nil {
    return err
}
_, err := d.ReadKey()
return err
```

## See also

[`Door.KeyPending`](Door-KeyPending.md),
[`Door.ReadEvent`](Door-ReadEvent.md),
[`Door.ReadRaw`](Door-ReadRaw.md),
[`od_clear_keybuffer`](../api/od_clear_keybuffer.md),
[Go errors](index.md#errors)
