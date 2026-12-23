# `Console.UpdateSettings` (Go)

Apply live setting changes inside a personality callback.

## Synopsis

```go
func (c *Console) UpdateSettings(edit func(*Settings) error) error
```

## Description

Use this during initialization to assign personality-specific keys or paging preferences.

The callback receives a fresh copy. Return an error to discard the edit.
The binding compares fields, validates all changes and then writes only
changed values. Do not retain the pointer for later edits. A change to the
live record persists to a drop file only when that format writes the field.

`State` is read-only. After startup, `Connection`, `Windows` and
`Options.ForceLocal` cannot change. See the [field rules](settings.md)
for encoded lengths, time ranges and format strings.

## Return value

Nil on success or the edit callback’s error.

## Errors

A nil callback, prohibited change, out-of-range value or invalid template gives `ErrInvalidParameter`. Unsupported Windows changes give `ErrUnsupported`. Strict text conversion can give `ErrEncoding`. The console and all copies expire when the callback returns (`ErrSessionEnded`).

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
return c.UpdateSettings(func(s *od.Settings) error {
    s.Options.PageStatusline = 1
    return nil
})
```

## See also

[`Console.Settings`](Console-Settings.md),
[`Console.RequestUpdate`](Console-RequestUpdate.md),
[`Door.UpdateSettings`](Door-UpdateSettings.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
