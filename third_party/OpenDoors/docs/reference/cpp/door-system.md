# `door::system` (C++20)

Read the BBS identity and current node.

## Synopsis

```cpp
system_info system() const;
```

## Description

The snapshot contains the BBS name, operator name and actual node selected at startup.
The launcher can override the configured default. Use the live node for per-node
paths. Keep the reservation registry path common to cooperating nodes. BBSDEV names
use UTF-8 even when the terminal uses CP437.

## Return value

An owned `system_info` with `name`, `sysop` and `node`.

## Errors

Malformed UTF-8 in a BBSDEV field reports `errc::encoding` under strict conversion.
Replacement mode substitutes U+FFFD.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto bbs = door.system();
door.println(bbs.name + " - node " + std::to_string(bbs.node));
```

## See also

[`door::user`](door-user.md),
[`door_builder::node`](door_builder-node.md),
[C++ exceptions](index.md#errors)
