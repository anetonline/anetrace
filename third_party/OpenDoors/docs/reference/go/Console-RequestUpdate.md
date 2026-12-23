# `Console.RequestUpdate` (Go)

Schedule an incremental status display update.

## Synopsis

```go
func (c *Console) RequestUpdate() error
```

## Description

The kernel dispatches the `od.UpdateStatus` operation for the selected line after control returns to it. Use this when a custom key changes displayed state. Avoid requesting another update unconditionally from an update handler. For a complete redraw set `Options.UpdateStatusNow`.

## Return value

Nil after requesting the update. Rendering can occur later.

## Errors

The request carries no completion or drawing error. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
return c.RequestUpdate()
```

## See also

[`Console.UpdateSettings`](Console-UpdateSettings.md),
[`Door.SetStatusLine`](Door-SetStatusLine.md),
[`ODStatForceStatusUpdate`](../personality/ODStatForceStatusUpdate.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
