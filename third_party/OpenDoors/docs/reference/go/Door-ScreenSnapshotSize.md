# `Door.ScreenSnapshotSize` (Go)

Estimate the native storage for one full session snapshot.

## Synopsis

```go
func (d *Door) ScreenSnapshotSize() (int, error)
```

## Description

The size includes the cells and restoration state for the current screen.
Remote calls use the virtual screen dimensions. Local calls use the local
screen. Query again after a size change. `SaveScreen` handles allocation.

## Return value

The required byte count for the current native snapshot, excluding Go object overhead. The fixed local snapshot uses a separate format.

## Errors

A native size calculation failure gives an error, typically `ErrNative`. Check it before using the size.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
n, err := d.ScreenSnapshotSize()
if err != nil {
    return err
}
return d.Printf("Snapshot size %d bytes", n)
```

## See also

[`Door.SaveScreen`](Door-SaveScreen.md),
[`Door.SaveLocalScreen`](Door-SaveLocalScreen.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
