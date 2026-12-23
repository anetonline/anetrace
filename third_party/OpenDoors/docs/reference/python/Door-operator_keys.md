# `Door.operator_keys` (Python)

Built-in local command mappings.

## Synopsis

```python
door.operator_keys: OperatorKeys
door.operator_keys = value
```

Related types · [`OperatorKey`](types.md#operatorkey) · [`OperatorKeys`](types.md#operatorkeys)

## Description

Assign a modified `OperatorKeys` snapshot to replace built-in commands. Each key
holds scan and ASCII bytes. `OperatorKey()` leaves a command unassigned. Nine status
entries cover normal, seven alternates and hidden. Personalities can change these
bindings.

## Return value

The current `OperatorKeys` value.

## Errors

Supply exactly nine status keys and byte values from 0 to 255. Built-in commands take
priority over additional bindings.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace
from opendoors import OperatorKey

door.operator_keys = replace(door.operator_keys, shell=OperatorKey())
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
