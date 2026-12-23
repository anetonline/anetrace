# `HookContext.UpdateSettings` (Go)

Edit records while a synchronous hook has control.

## Synopsis

```go
func (c *HookContext) UpdateSettings(edit func(*Settings) error) error
```

## Description

Use only in the current hook. `Flag`, `Argument`, `ConfigLine` and
`MissingFile` allow startup edits. Other hooks apply live-session rules.
The native operation resumes when the hook returns and may itself update
the record. Capture errors in the enclosing application when the hook has
no error result.

The callback receives a fresh copy. Return an error to discard the edit.
The binding compares fields, validates all changes and then writes only
changed values. Do not retain the pointer for later edits. A change to the
live record persists to a drop file only when that format writes the field.

`State` is read-only. After startup, `Connection`, `Windows` and
`Options.ForceLocal` cannot change. See the [field rules](settings.md)
for encoded lengths, time ranges and format strings.

## Return value

Nil on commit or the error returned by the edit callback.

## Errors

A nil callback, prohibited change, out-of-range value or invalid template gives `ErrInvalidParameter`. Unsupported Windows changes give `ErrUnsupported`. Strict text conversion can give `ErrEncoding`. The context expires on return (`ErrSessionEnded`).

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `ctx` inside a hook. This fragment belongs in a helper returning `error`.

```go
return ctx.UpdateSettings(func(s *od.Settings) error {
    s.Colors.MenuTitle = 0x1e
    return nil
})
```

## See also

[`HookContext.Settings`](HookContext-Settings.md),
[`Door.UpdateSettings`](Door-UpdateSettings.md),
[Operator callbacks](callbacks.md),
[Settings fields](settings.md),
[Go errors](index.md#errors)
