# `Door.System` (Go)

Read the BBS identity and current node.

## Synopsis

```go
func (d *Door) System() (System, error)
```

## Description

The snapshot contains the BBS name, operator name and actual node selected at startup.
The launcher can override the configured default. Use the live node for per-node
paths. Keep the reservation registry path common to cooperating nodes. BBSDEV names
use UTF-8 even when the terminal uses CP437.

## Return value

A `System` with `Name`, `Sysop` and `Node` plus a nil error.

## Errors

Malformed UTF-8 in a BBSDEV field reports `ErrEncoding` under strict conversion.
Replacement mode substitutes U+FFFD.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
bbs, err := d.System()
if err != nil {
    return err
}
return d.Printf("%s - node %d\n", bbs.Name, bbs.Node)
```

## See also

[`Door.User`](Door-User.md),
[`Config.RegisterFlags`](Config-RegisterFlags.md),
[Go errors](index.md#errors)
