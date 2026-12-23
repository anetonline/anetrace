# `Door.suppress_prompt` (Python)

Suppress an optional chat, shell or hangup message.

## Synopsis

```python
door.suppress_prompt(prompt: Prompt | LogMessage | tuple[str, int]) -> None
```

Related types · [`LogMessage`](types.md#logmessage) · [`Prompt`](types.md#prompt)

## Description

Only BEFORE_CHAT, AFTER_CHAT, BEFORE_SHELL, AFTER_SHELL and HANGING_UP are optional.
Restore a saved string with `set_prompt()`. An empty string is still a configured
message.

## Return value

Returns `None` on success.

## Errors

Attempting to suppress a required message raises `ValueError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Prompt

door.suppress_prompt(Prompt.AFTER_CHAT)
```

## See also

[`Door.prompt`](Door-prompt.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
