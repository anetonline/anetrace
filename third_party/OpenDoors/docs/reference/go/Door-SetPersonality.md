# `Door.SetPersonality` (Go)

Switch the Windows console’s status display and operator key bindings.

## Synopsis

```go
func (d *Door) SetPersonality(name string) error
```

## Description

Use a registered name of 1–32 printable ASCII bytes. Matching ignores
case. Built-ins are `STANDARD`, `OD_ONEROW`, `REMOTEACCESS`, `WILDCAT` and
`PCBOARD`. Register custom entries through `Setup.Personalities` before
initialization. A change finalizes the old personality, initializes the new
one and applies its output boundaries. Remote terminal capabilities stay
unchanged.

## Return value

Nil on success, including when the requested personality is already selected.

## Errors

Bad names give `ErrInvalidParameter`. Unsupported displays give `ErrUnsupported`. An unregistered name on a supported display gives `ErrNative`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
err := d.SetPersonality("OD_ONEROW")
if errors.Is(err, od.ErrUnsupported) {
    return nil
}
return err
```

## See also

[`Door.SetStatusLine`](Door-SetStatusLine.md),
[Operator callbacks](callbacks.md),
[`od_add_personality`](../api/od_add_personality.md),
[`od_set_personality`](../api/od_set_personality.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
