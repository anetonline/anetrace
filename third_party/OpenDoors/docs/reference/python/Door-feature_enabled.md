# `Door.feature_enabled` (Python)

Check a native feature switch.

## Synopsis

```python
door.feature_enabled(feature: Feature) -> bool
```

Related types · [`Feature`](types.md#feature)

## Description

Query one switch after configuration and launcher overrides. A switch permits a
feature even if the current platform or connection cannot provide it. Use the
`features` startup mapping for features fixed at initialization.

## Return value

A Boolean sampled at the time of the call.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Feature

if door.feature_enabled(Feature.OPERATOR_KEYS):
    print("Operator commands enabled")
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
