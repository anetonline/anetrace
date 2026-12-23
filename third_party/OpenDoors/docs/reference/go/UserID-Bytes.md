# `UserID.Bytes` (Go)

Obtain the caller’s opaque storage key.

## Synopsis

```go
func (id UserID) Bytes() []byte
```

## Description

Preserve the complete byte sequence. Avoid character conversion, trimming and case
folding. The native identifier can be transient, so the binding has already copied it
into the snapshot.

## Return value

A copy of the key. Mutating the slice leaves the ID unchanged. An absent ID has length
zero.

## Errors

This accessor cannot fail. Check `Valid()` for absence.

## Example

Start with the active door `d`.

```go
u, err := d.User()
if err != nil {
    return err
}
if u.ID.Valid() {
    key := u.ID.Bytes()
    return d.Printf("Identity length: %d bytes\n", len(key))
}
return nil
```

## See also

[`Door.User`](Door-User.md),
[`User.NameBytes`](User-NameBytes.md),
[`UserID.Valid`](UserID-Valid.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Go errors](index.md#errors)
