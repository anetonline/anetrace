# `Door.set_feature_enabled` (Python)

Change an adjustable native feature switch.

## Synopsis

```python
door.set_feature_enabled(feature: Feature, enabled: bool) -> None
```

Related types · [`Feature`](types.md#feature)

## Description

Change one live switch without replacing the rest. The adjustable features are
carrier detection, the time limit, ordinary local input, operator keys and the
Windows DTR script.

## Return value

Returns `None` on success.

## Errors

Drop-file processing, local override, driver-rate setup and name prompting are
startup-only. Changing those switches here raises `ValueError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Feature

door.set_feature_enabled(Feature.OPERATOR_KEYS, True)
```

## See also

[`Door.feature_enabled`](Door-feature_enabled.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
