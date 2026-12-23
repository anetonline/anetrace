# `Door.answer_byte` (Python)

Match single-byte choices without echo, retaining their supplied case.

## Synopsis

```python
door.answer_byte(choices: bytes) -> int
```

## Description

Match the first case-insensitive single-byte choice, preserving the spelling in the
supplied bytes. Include CR for Enter. The queue skips LF. Use `answer()` for
printable ASCII text choices.

## Return value

The matching integer byte from `choices`.

## Errors

Empty, LF-only or NUL-containing choices raise `ValueError`. A partial decoded
character raises `Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.print("Continue? [Y/n] ")
answer = door.answer_byte(b"YN\r")
```

## See also

[`Door.answer`](Door-answer.md),
[`Door.read_key_byte`](Door-read_key_byte.md),
[`od_get_answer`](../api/od_get_answer.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
