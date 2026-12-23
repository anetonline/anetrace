# `User.NameBytes` (Go)

Read the exact caller-name bytes used by legacy records.

## Synopsis

```go
func (u User) NameBytes() []byte
```

## Description

The binding captures the name before converting it to application text. This matters
for files such as [Vote records](../../guides/examples.md#vote) that compare an
original byte field. Do not re-encode a replacement character or use a terminal
charset to guess the original name.

## Return value

A new byte slice. Mutating it cannot change the caller.

## Errors

This is an infallible snapshot accessor. It does not refresh the caller.

## Example

Read a snapshot using `d`.

```go
u, err := d.User()
if err != nil {
    return err
}
name := u.NameBytes()
return d.Printf("Record key length: %d\n", len(name))
```

## See also

[`Door.User`](Door-User.md),
[`UserID.Bytes`](UserID-Bytes.md),
[Go errors](index.md#errors)
