# `Door.User` (Go)

Copy the active caller’s identity and profile.

## Synopsis

```go
func (d *Door) User() (User, error)
```

## Description

Use `Name`, `Alias` and `Location` for Go strings and `Security` for the numeric
access level. `NameBytes()` preserves the original field for legacy record matching.
BBSDEV fields use UTF-8 independently of the wire encoding. Other legacy fields use
CP437.

Prefer the opaque ID for persistent records. BBSDEV provides the exact key. Legacy
keys can depend on a reused user number or name. Never normalize, split or display an
ID as if it were a caller name.

## Return value

A `User` snapshot and nil error. Check `ID.Valid()` before using the comparable
`UserID` as a map key. The snapshot survives later calls and shutdown.

## Errors

Malformed UTF-8 in a BBSDEV field reports `ErrEncoding` under strict conversion.
Replacement mode substitutes U+FFFD.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
u, err := d.User()
if err != nil {
    return err
}
if !u.ID.Valid() {
    return d.Println("Guest play")
}
return d.Println("Ranked play")
```

## See also

[`Door.Settings`](Door-Settings.md),
[`Door.System`](Door-System.md),
[`Door.Terminal`](Door-Terminal.md),
[`UserID.Valid`](UserID-Valid.md),
[`User.NameBytes`](User-NameBytes.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Go errors](index.md#errors)
