# `UserID.Valid` (Go)

Test whether a caller supplied a usable identity.

## Synopsis

```go
func (id UserID) Valid() bool
```

## Description

The zero value denotes an absent key. Check before comparing IDs or indexing a shared
map, since absent IDs compare equal to each other. Name-based legacy keys may change
when a user changes their name.

## Return value

`true` if the stored opaque key is nonempty.

## Errors

No error or session access. Reading the original caller snapshot can still fail.

## Example

Inside the session callback, `d` is the active door.

```go
u, err := d.User()
if err != nil {
    return err
}
if !u.ID.Valid() {
    return d.Println("Scores disabled for guests")
}
return nil
```

## See also

[`Door.User`](Door-User.md),
[`UserID.Bytes`](UserID-Bytes.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Go errors](index.md#errors)
