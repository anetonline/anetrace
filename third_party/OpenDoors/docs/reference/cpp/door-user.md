# `door::user` (C++20)

Copy the active caller’s identity and profile.

## Synopsis

```cpp
user_info user() const;
```

## Description

Use `name`, `alias` and `location` for UTF-8 text and `security` for the unsigned
access level. `name_bytes` preserves the original field for legacy record matching.
BBSDEV fields use UTF-8 independently of the wire encoding. Other legacy fields use
CP437.

Prefer the opaque ID for persistent records. BBSDEV provides the exact key. Legacy
keys can depend on a reused user number or name. Never normalize, split or display an
ID as if it were a caller name.

## Return value

An owned `user_info`. `id` is an optional byte string. The snapshot survives later
calls and shutdown.

## Errors

Malformed UTF-8 in a BBSDEV field reports `errc::encoding` under strict conversion.
Replacement mode substitutes U+FFFD.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto u = door.user();
door.println(u.id ? "Ranked play" : "Guest play");
```

## See also

[`door::system`](door-system.md),
[`door::terminal`](door-terminal.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[C++ exceptions](index.md#errors)
