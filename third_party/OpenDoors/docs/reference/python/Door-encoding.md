# `Door.encoding` (Python)

Read or change the live encoding setting.

## Synopsis

```python
door.encoding: Encoding
door.encoding = value
```

Related types · [`Encoding`](types.md#encoding)

## Description

Assign `Encoding.CP437` or `Encoding.UTF8` only at a boundary agreed with the peer.
This changes subsequent display output and remote text input. Raw transfers bypass
conversion. Screen cells retain CP437 values.

## Return value

The current `Encoding` value.

## Errors

An unfinished character or replay byte raises `Unsupported`. Complete the text read
or explicitly discard pending input with `clear_input()`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Encoding

door.encoding = Encoding.UTF8
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.clear_input`](Door-clear_input.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
