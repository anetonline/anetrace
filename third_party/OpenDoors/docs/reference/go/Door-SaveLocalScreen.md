# `Door.SaveLocalScreen` (Go)

Capture the legacy 80-column operator presentation.

## Synopsis

```go
func (d *Door) SaveLocalScreen() (*LocalScreen, error)
```

## Description

The active local output window must cover columns 0–79 and have at most
25 rows. The snapshot records cells, cursor and attribute, even in plain
text mode. In a remote session it may cover only part of the virtual screen.
Use [Door.SaveScreen](Door-SaveScreen.md) to capture the whole session.

## Return value

An opaque `*LocalScreen` for use with the same live door. Go owns its storage.

## Errors

Incompatible local window dimensions give `ErrInvalidParameter`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
saved, err := d.SaveLocalScreen()
if err != nil {
    return err
}
if err := d.Println("Press a key to return"); err != nil {
    return err
}
if _, err := d.ReadKey(); err != nil {
    return err
}
return d.RestoreLocalScreen(saved)
```

## See also

[`Door.RestoreLocalScreen`](Door-RestoreLocalScreen.md),
[`Door.SaveScreen`](Door-SaveScreen.md),
[`od_save_screen`](../api/od_save_screen.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
