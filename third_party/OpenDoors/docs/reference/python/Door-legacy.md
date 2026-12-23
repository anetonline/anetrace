# `Door.legacy` (Python)

Read or replace registration and swapping settings.

## Synopsis

```python
door.legacy: LegacySettings
door.legacy = value
```

Related types · [`LegacySettings`](types.md#legacysettings)

## Description

Assign a complete `LegacySettings` value to replace registration, key latency,
copyright suppression and swapping preferences. Current Unix and Windows drivers
retain these fields for compatibility. They do not change licensing or input
timeouts. An empty swap path reads back as `None`.

## Return value

The current `LegacySettings` value.

## Errors

Allow 35 CP437 bytes for the registration name, 79 native bytes for the optional path
and whole milliseconds up to 4,294,967,295 for latency. Invalid values leave the old
record intact.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace

door.legacy = replace(door.legacy, swap_path=None)
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
