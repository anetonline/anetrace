# `Door.set_prompt` (Python)

Replace a literal or formatted native message.

## Synopsis

```python
door.set_prompt(prompt: Prompt | LogMessage | tuple[str, int], text: str) -> None
```

Related types · [`LogMessage`](types.md#logmessage) · [`Prompt`](types.md#prompt)

## Description

The replacement lasts until changed again or shutdown. Follow the
[message template rules](services.md#messages-and-templates). Other prompts are
literal. Changing inactivity intervals preserves a custom warning.

## Return value

Returns `None` on success.

## Errors

Invalid fields, indices, sizes, NUL or encoding failures leave the previous message
unchanged.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Prompt

door.set_prompt(Prompt.TIME_WARNING, "{minutes} minutes remain")
door.set_prompt(Prompt.CONTINUE, "More? [Y/N/C]")
```

## See also

[`Door.suppress_prompt`](Door-suppress_prompt.md),
[`Door.page_keys`](Door-page_keys.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
