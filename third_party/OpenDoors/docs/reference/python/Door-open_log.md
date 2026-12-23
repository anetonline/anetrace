# `Door.open_log` (Python)

Open the configured log or DOOR.LOG.

## Synopsis

```python
door.open_log() -> None
```

## Description

Use a startup log path or `deferred_log_file`. With neither, V6 defaults to DOOR.LOG.
Opening appends a header and caller record. Repeated calls preserve the stream. A
disabled policy suppresses opening.

## Return value

Returns `None` on success.

## Errors

A failed open can raise `OSError` with the configured path or `NativeError` with a
diagnostic.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.logging_enabled = True
door.open_log()
door.log("Round started")
```

## See also

[`Door.log`](Door-log.md),
[`Door.logging_enabled`](Door-logging_enabled.md),
[`od_log_open`](../api/od_log_open.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
