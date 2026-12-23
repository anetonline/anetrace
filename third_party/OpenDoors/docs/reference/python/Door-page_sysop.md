# `Door.page_sysop` (Python)

Prompt for a reason and request an operator page.

## Synopsis

```python
door.page_sysop() -> None
```

## Description

The native dialog clears the screen and asks why the caller wants to chat. An empty
response cancels before the availability check. Otherwise the paging policy and hours
determine whether a page is permitted. An allowed request signals the operator, who
may enter chat later. Redraw the application menu when the dialog returns. The native
prompt can delay Python signal handling.

## Return value

Returns `None` on success.

## Errors

Complete any partial character and consume any replayed key first. Otherwise the call
reports `Unsupported`. Clearing input explicitly discards both and all queued
type-ahead. Cancellation and a refused page are normal dialog outcomes. Successful
completion cannot confirm that an operator answered. An operation that triggers native
shutdown reports `SessionEnded`.

## Example

`door` is inside its `with` block.

```python
door.print("Page operator? [YN] ")
if door.answer("YN") == "Y":
    door.page_sysop()
```

## See also

[`Door.answer`](Door-answer.md),
[`Door.drain_notifications`](Door-drain_notifications.md),
[`Door.clear_input`](Door-clear_input.md),
[`od_page`](../api/od_page.md),
[Python exceptions](index.md#ownership-and-errors)
