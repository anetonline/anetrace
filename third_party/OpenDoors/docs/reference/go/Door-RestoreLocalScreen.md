# `Door.RestoreLocalScreen` (Go)

Redisplay a legacy snapshot captured by this session.

## Synopsis

```go
func (d *Door) RestoreLocalScreen(snapshot *LocalScreen) error
```

## Description

Pass an unchanged snapshot from [Door.SaveLocalScreen](Door-SaveLocalScreen.md).
Restoration can also change the remote presentation. A shorter destination
keeps the last rows and adjusts the cursor upward. A taller one restores
only the saved rows. Plain ASCII restoration reconstructs text up to the
cursor and cannot reproduce the color attributes.

## Return value

Nil on successful restoration. The snapshot remains reusable in this session.

## Errors

A nil or foreign snapshot or an incompatible local window gives `ErrInvalidParameter`. A snapshot cannot reopen an ended session.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
before, err := d.SaveLocalScreen()
if err != nil {
    return err
}
if err := d.Chat(); err != nil {
    return err
}
return d.RestoreLocalScreen(before)
```

## See also

[`Door.SaveLocalScreen`](Door-SaveLocalScreen.md),
[`Door.RestoreScreen`](Door-RestoreScreen.md),
[`od_restore_screen`](../api/od_restore_screen.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
