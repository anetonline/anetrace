# `Door.Settings` (Go)

Take a detached snapshot of the session records and controls.

## Synopsis

```go
func (d *Door) Settings() (Settings, error)
```

## Description

The [field reference](settings.md) lists the ten groups, units, limits and
native counterparts. Text uses CP437 except for native paths and UTF-8
BBSDEV identity fields. Treat the result as private because it includes
passwords and caller contact details. Prefer copying only what you need.

The snapshot can outlive the session. Borrowed handles do not acquire a new
lifetime. Editing this value has no effect on the door. Use `UpdateSettings`
to submit changes. For common information the narrower `User`, `System` and
`Terminal` methods avoid copying unrelated records.

## Return value

An `od.Settings` value containing the current records. Unsupplied fields can be zero. The `Windows` group is zero on other systems.

## Errors

Malformed UTF-8 may give `ErrEncoding` under the strict policy. A closed session gives `ErrSessionEnded`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
s, err := d.Settings()
if err != nil {
    return err
}
return d.Printf("Uploads %d, downloads %d", s.Caller.Uploads, s.Caller.Downloads)
```

## See also

[`Door.UpdateSettings`](Door-UpdateSettings.md),
[`Door.User`](Door-User.md),
[`HookContext.Settings`](HookContext-Settings.md),
[Settings fields](settings.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
