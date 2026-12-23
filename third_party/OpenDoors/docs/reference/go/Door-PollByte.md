# `Door.PollByte` (Go)

Take a queued non-LF byte without waiting for more input.

## Synopsis

```go
func (d *Door) PollByte() (byte, bool, error)
```

## Description

The local keyboard and remote caller share this queue. Operator commands
can consume local keys first. LF bytes are skipped, leaving CR for Enter.
There is no character decoding or escape-sequence translation. A DOS-style
extended key can arrive as a zero byte followed by its scan byte.

After discarding an LF, the poll checks again for a waiting byte.

## Return value

The byte, true and nil for nonzero input. Empty input and a consumed zero both give zero, false and nil. Use `ReadInput` to distinguish them.

## Errors

Check the error before the boolean. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
key, ok, err := d.PollByte()
if err != nil || !ok {
    return err
}
if key == 27 {
    return d.Println("Stopped")
}
return nil
```

## See also

[`Door.ReadKeyByte`](Door-ReadKeyByte.md),
[`Door.PollEvent`](Door-PollEvent.md),
[`Door.ReadInput`](Door-ReadInput.md),
[`od_get_key`](../api/od_get_key.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
