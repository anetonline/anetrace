# `Door.prompt` (Python)

Read a message template, or None for a suppressed message.

## Synopsis

```python
door.prompt(prompt: Prompt | LogMessage | tuple[str, int]) -> str | None
```

Related types · [`LogMessage`](types.md#logmessage) · [`Prompt`](types.md#prompt)

## Description

Read the current text with substitution fields intact. Select calendar spellings with
`Prompt.day(0)` for Sunday or `Prompt.month(1)` for January. Use
`Prompt.log(LogMessage.ENTRY)` for a log template.

## Return value

A string, or `None` when an optional message has been suppressed.

## Errors

Weekdays run from 0 to 6 and months from 1 to 12. Invalid indices raise `ValueError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Prompt

text = door.prompt(Prompt.TIME_WARNING)
if text is not None:
    print(text)
```

## See also

[`Door.suppress_prompt`](Door-suppress_prompt.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
