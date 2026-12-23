# `Door.UpdateSettings` (Go)

Validate and apply a group of changes to live session records.

## Synopsis

```go
func (d *Door) UpdateSettings(edit func(*Settings) error) error
```

## Description

The callback receives a fresh copy. Return an error to discard the edit.
The binding compares fields, validates all changes and then writes only
changed values. Do not retain the pointer for later edits. A change to the
live record persists to a drop file only when that format writes the field.

`State` is read-only. After startup, `Connection`, `Windows` and
`Options.ForceLocal` cannot change. See the [field rules](settings.md)
for encoded lengths, time ranges and format strings.

Keep edits short. The session lock is held throughout. A door call made
during the edit, including from another goroutine, gives `ErrBusy`. Configure startup-only fields through
`Setup.BeforeInit`.

## Return value

Nil when the changes were applied or the copy was unchanged. An error from `edit` is returned directly.

## Errors

A nil callback, prohibited change, out-of-range value or invalid template gives `ErrInvalidParameter`. Unsupported Windows changes give `ErrUnsupported`. Strict text conversion can give `ErrEncoding`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.UpdateSettings(func(s *od.Settings) error {
    s.Options.Paging = od.PageDuringHours
    s.Options.PageStartMinute = 8 * 60
    s.Options.PageEndMinute = 21 * 60
    s.Prompts.PressKey = "Press Enter to continue"
    return nil
})
```

## See also

[`Door.Settings`](Door-Settings.md),
[`Config.RunWith`](Config-RunWith.md),
[`HookContext.UpdateSettings`](HookContext-UpdateSettings.md),
[Settings fields](settings.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
