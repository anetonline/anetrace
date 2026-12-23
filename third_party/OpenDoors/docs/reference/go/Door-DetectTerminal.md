# `Door.DetectTerminal` (Go)

Probe the caller for missing ANSI and RIP support.

## Synopsis

```go
func (d *Door) DetectTerminal() (Terminal, error)
```

## Description

Prefer [Door.Terminal](Door-Terminal.md) when the drop file is reliable.
Run probes before prompting. Each remote test clears queued input before
and after the query and can wait up to 660 ms for a reply. ANSI is tested
first. In native local mode ANSI is enabled without a remote query.
AVATAR support is unchanged.

## Return value

A fresh `Terminal` snapshot. A recognized reply enables the corresponding flag. No reply leaves the flag unchanged and can still be a successful probe.

## Errors

Shutdown can give `ErrSessionEnded`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
term, err := d.DetectTerminal()
if err != nil {
    return err
}
return d.Printf("ANSI %t, RIP %d", term.ANSI, term.RIP)
```

## See also

[`Door.Terminal`](Door-Terminal.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`od_autodetect`](../api/od_autodetect.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
