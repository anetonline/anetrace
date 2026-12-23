# `door::page_sysop` (C++20)

Prompt for a reason and request an operator page.

## Synopsis

```cpp
void page_sysop();
```

## Description

The native dialog clears the screen and asks why the caller wants to chat. An empty
response cancels before the availability check. Otherwise the paging policy and hours
determine whether a page is permitted. An allowed request signals the operator, who
may enter chat later. Redraw the application menu when the dialog returns. Leave any
file reservation before prompting.

## Return value

Returns `void` on success.

## Errors

Complete any partial character and consume any replayed key first. Otherwise the call
reports `errc::unsupported`. Clearing input explicitly discards both and all queued
type-ahead. Cancellation and a refused page are normal dialog outcomes. Successful
completion cannot confirm that an operator answered. An operation that triggers native
shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.print("Page operator? [YN] ");
if (door.answer("YN") == 'Y') door.page_sysop();
```

## See also

[`door::answer`](door-answer.md),
[`door::drain_notifications`](door-drain_notifications.md),
[`door::clear_input`](door-clear_input.md),
[`od_page`](../api/od_page.md),
[C++ exceptions](index.md#errors)
