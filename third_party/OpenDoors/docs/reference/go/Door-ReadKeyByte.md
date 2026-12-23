# `Door.ReadKeyByte` (Go)

Wait for a single byte from the filtered keyboard queue.

## Synopsis

```go
func (d *Door) ReadKeyByte() (byte, error)
```

## Description

The local keyboard and remote caller share this queue. Operator commands
can consume local keys first. LF bytes are skipped, leaving CR for Enter.
There is no character decoding or escape-sequence translation. A DOS-style
extended key can arrive as a zero byte followed by its scan byte.

OpenDoors services the kernel while waiting. Use [Door.ReadInput](Door-ReadInput.md) for a source and an extended-key flag.

## Return value

The next non-LF byte. Zero can be actual input.

## Errors

Shutdown can end the wait with `ErrSessionEnded`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
for {
    ch, err := d.ReadKeyByte()
    if err != nil || ch == '\r' {
        return err
    }
}
```

## See also

[`Door.PollByte`](Door-PollByte.md),
[`Door.ReadKey`](Door-ReadKey.md),
[`Door.ReadInput`](Door-ReadInput.md),
[`od_get_key`](../api/od_get_key.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
