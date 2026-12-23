# `Console.Settings` (Go)

Inspect session records inside a personality operation.

## Synopsis

```go
func (c *Console) Settings() (Settings, error)
```

## Description

Use this method inside `Draw` or `DefaultDraw` to read the caller, current
status line or last operator key. It uses the active callback context.
The [settings reference](settings.md) lists all groups. Avoid displaying
private caller fields on a public status line.

## Return value

A detached `Settings` snapshot that can outlive the callback.

## Errors

Strict decoding can give `ErrEncoding`. The console and all copies expire when the callback returns (`ErrSessionEnded`).

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
s, err := c.Settings()
if err != nil {
    return err
}
return c.Printf("Node %d", s.Connection.Node)
```

## See also

[`Console.UpdateSettings`](Console-UpdateSettings.md),
[`Door.Settings`](Door-Settings.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
