# `Door.set_unsolicited_output` (Python)

Set kernel output policy and return the previous value.

## Synopsis

```python
door.set_unsolicited_output(enabled: bool) -> bool
```

## Description

Disabling defers kernel warnings and chat requests. Explicit output and callbacks
continue. Enabling may immediately run deferred work. Prefer
`suppress_unsolicited_output()` for a temporary change.

## Return value

The previous Boolean setting.

## Errors

Restoring output can raise `SessionEnded` or a native error.

## Example

Inside an active `Door` context, with the session named `door`.

```python
previous = door.set_unsolicited_output(False)
try:
    door.write_raw(b"OK")
finally:
    door.set_unsolicited_output(previous)
```

## See also

[`Door.suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
