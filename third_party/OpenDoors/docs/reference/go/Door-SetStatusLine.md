# `Door.SetStatusLine` (Go)

Select a local status display or release its rows for output.

## Synopsis

```go
func (d *Door) SetStatusLine(index int) error
```

## Description

In a standard Windows console, index 0 selects normal status, 1–7 select
personality-specific alternatives and 8 hides the display. The operator
can subsequently change it. With `Options.StatusOn` false the call has
no visible effect. Re-selecting the same index normally skips redrawing.
Use `Options.UpdateStatusNow` to force a refresh.

## Return value

Nil when the selection was processed. Read `Settings.State.StatusLine` to inspect the current index.

## Errors

Go rejects indices outside 0–8 with `ErrInvalidParameter`. Unix, Windows GUI and expanded Windows consoles give `ErrUnsupported`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.SetStatusLine(0)
```

## See also

[`Door.SetPersonality`](Door-SetPersonality.md),
[`Console.RequestUpdate`](Console-RequestUpdate.md),
[Operator callbacks](callbacks.md),
[`od_set_statusline`](../api/od_set_statusline.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
