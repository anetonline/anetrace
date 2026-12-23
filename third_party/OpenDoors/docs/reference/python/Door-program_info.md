# `Door.program_info` (Python)

Program name, version and copyright.

## Synopsis

```python
door.program_info: ProgramInfo
```

Related types · [`ProgramInfo`](types.md#programinfo)

## Description

The program name, version and copyright are startup values. Read these when building
an About screen. Each field fits in 39 CP437 bytes. The BBS name is separate and
lives in `door.system`.

## Return value

The current `ProgramInfo` value.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
info = door.program_info
door.println(f"{info.name} {info.version}")
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
