# `Door.system` (Python)

Read the BBS identity and current node.

## Synopsis

```python
door.system: SystemInfo
door.system = value
```

## Description

The snapshot contains the BBS name, operator name and actual node selected at startup.
The launcher can override the configured default. Use the live node for per-node
paths. Keep the reservation registry path common to cooperating nodes. BBSDEV names
use UTF-8 even when the terminal uses CP437.

Assign a modified [SystemInfo](types.md#systeminfo) to change the active
record. Use a fresh snapshot and preserve the live node. Changing the node
or supplying invalid text raises `ValueError`. Hourly counters start at
midnight and daily counters start on Sunday. Event bits zero through six
represent Sunday through Saturday. Bit seven means every day. Shutdown
persists only the fields supported by the active format.

## Return value

A frozen `SystemInfo` including identity, counters and event settings.

## Errors

Malformed UTF-8 in a BBSDEV field reports `UnicodeError` under strict conversion.
Replacement mode substitutes U+FFFD. Use the thread and process that entered the
context. Reentry, a closed owner or a different thread raises `OwnershipError`.

## Example

`door` is inside its `with` block.

```python
from dataclasses import replace

bbs = door.system
door.println(f"{bbs.name} - node {bbs.node}")
door.system = replace(bbs, last_caller=door.user.name)
```

## See also

[`Door.user`](Door-user.md),
[`Door`](Door.md),
[Python exceptions](index.md#ownership-and-errors)
