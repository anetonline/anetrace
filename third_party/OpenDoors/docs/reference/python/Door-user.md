# `Door.user` (Python)

Copy the active caller’s identity and profile.

## Synopsis

```python
door.user: User
door.user = value
```

## Description

Use `name`, `alias` and `location` for strings and `security` for the integer access
level. `name_bytes` preserves the original field for legacy record matching. BBSDEV
fields use UTF-8 independently of the wire encoding. Other legacy fields use CP437.

Prefer the opaque ID for persistent records. BBSDEV provides the exact key. Legacy
keys can depend on a reused user number or name. Never normalize, split or display an
ID as if it were a caller name.

Read the [full caller field list](types.md#user), including download counts,
menu stack and profile. Modify a fresh copy with `dataclasses.replace` and
assign it back. Validation precedes the update. Leave the derived `id` and
`name_bytes` alone. A changed name or number may produce a different ID on
the next read. Keep [password values](resources.md#secret) private.

Field limits count encoded bytes. Passwords allow 15 bytes. Menu depth
is at most 20 for QuickBBS and 50 otherwise. Invalid lengths, changes to
derived fields, embedded NULs or line breaks can raise `ValueError`.
Shutdown writes only fields supported by the [active format](Door-drop_file_info.md).
Some old formats narrow counters to 16 bits. BBSDEV has no rewrite.

## Return value

A frozen `User`. `id` is `bytes` or `None`. The snapshot survives later calls and
shutdown.

## Errors

Malformed UTF-8 in a BBSDEV field reports `UnicodeError` under strict conversion.
Replacement mode substitutes U+FFFD. Use the thread and process that entered the
context. Reentry, a closed owner or a different thread raises `OwnershipError`.

## Example

`door` is inside its `with` block.

```python
from dataclasses import replace

caller = door.user
door.println("Guest play" if caller.id is None else "Ranked play")
door.user = replace(caller, screen_length=24)
```

## See also

[`Door.system`](Door-system.md),
[`Door.terminal`](Door-terminal.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Python exceptions](index.md#ownership-and-errors)
