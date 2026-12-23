# `Door.log` (Python)

Append and flush one message to the configured activity log.

## Synopsis

```python
door.log(message: str) -> None
```

## Description

Supply `log_file` or `deferred_log_file` before startup, or call
[open_log](Door-open_log.md). A disabled [logging policy](Door-logging_enabled.md)
skips writes. Supply plain text without line endings or controls. The
binding applies the CP437 conversion policy. The library adds the local time and a
line ending. Keeping the message within 67 characters keeps the entry under 80
columns. An explicit flush completes before the call returns.

## Return value

Returns `None` on success.

## Errors

An unconfigured log reports `Unsupported`. Controls report `ValueError`. Strict
conversion can report `UnicodeError`. A native write or flush failure can report
`NativeError`.

## Example

`door` is inside its `with` block.

```python
door.log("Caller opens scoreboard")
```

## See also

[`Door`](Door.md),
[`Door.user`](Door-user.md),
[`od_log_open`](../api/od_log_open.md),
[`od_log_write`](../api/od_log_write.md),
[Python exceptions](index.md#ownership-and-errors)
