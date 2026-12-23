# `HookContext.Settings` (Go)

Inspect the current records during a synchronous hook.

## Synopsis

```go
func (c *HookContext) Settings() (Settings, error)
```

## Description

Use the context supplied by OpenDoors on the callback goroutine. This
reads the suspended operation’s records without another Door call. Startup
hooks may see incomplete records. The exit hook runs before supported drop
files are rewritten.

The [field reference](settings.md) lists the ten groups, units, limits and
native counterparts. Text uses CP437 except for native paths and UTF-8
BBSDEV identity fields. Treat the result as private because it includes
passwords and caller contact details. Prefer copying only what you need.

## Return value

A detached snapshot. The snapshot survives the callback but the context and its copies expire on return.

## Errors

An absent or expired context gives `ErrSessionEnded`. Strict decoding can give `ErrEncoding`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `ctx` inside a hook. This fragment belongs in a helper returning `error`.

```go
s, err := ctx.Settings()
if err != nil {
    return err
}
if s.Caller.WantsChat != 0 {
    return ctx.UpdateSettings(func(next *od.Settings) error {
        next.Options.UpdateStatusNow = true
        return nil
    })
}
return nil
```

## See also

[`HookContext.UpdateSettings`](HookContext-UpdateSettings.md),
[`Door.Settings`](Door-Settings.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
