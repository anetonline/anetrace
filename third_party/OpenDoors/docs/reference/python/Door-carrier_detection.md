# `Door.carrier_detection` (Python)

Read or change the live carrier detection setting.

## Synopsis

```python
door.carrier_detection: bool
door.carrier_detection = value
```

## Description

Assign a Boolean to change automatic carrier loss handling. Disabling it leaves the
transport itself unchanged. Subsequent input and output can still report a lost
caller.

## Return value

A Boolean reflecting the current setting.

## Errors

A carrier check can end the session and raise `SessionEnded`. Pass an actual Boolean.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.carrier_detection = True
```

## See also

[`Door.connection`](Door-connection.md),
[`Door.set_dtr`](Door-set_dtr.md),
[`Door.line_settings`](Door-line_settings.md),
[`od_carrier`](../api/od_carrier.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
