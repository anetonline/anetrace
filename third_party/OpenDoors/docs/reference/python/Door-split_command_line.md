# `Door.split_command_line` (Python)

Split native command bytes, retaining the program-name position.

## Synopsis

```python
door.split_command_line(command: bytes) -> list[bytes]
```

## Description

Tokenize native command bytes without invoking a shell. Argument zero is empty on
Unix. Only Windows treats quotes as grouping. V6 retains at most 4,095 arguments
after the program position. Before initialization use the module function
`opendoors.split_command_line(command)`. The module form rejects an already claimed
session.

## Return value

A list of byte strings, including the program-name position.

## Errors

NUL raises `ValueError`. Use bytes in the native command encoding.

## Example

Inside an active `Door` context, with the session named `door`.

```python
parts = door.split_command_line(b"-n 2")
print(parts[1:])
```

## See also

[`Door.run_program`](Door-run_program.md),
[`Door.run_command`](Door-run_command.md),
[`od_split_cmd_line`](../api/od_split_cmd_line.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
