# `door::cursor` (C++20)

Read the cursor position without sending a terminal query.

## Synopsis

```cpp
position cursor() const;
```

## Description

The result is relative to the active window. Both coordinates start at zero. The value
comes from OpenDoors’ virtual screen for remote callers and the local text screen for
local use. Direct writes to the transport or unrecognized terminal sequences can leave
the model out of sync. Read the position before drawing temporary text.

## Return value

A `position` with integer `row` and `column` members.

## Errors

An invalid position returned by the native model reports `errc::invalid_argument`.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto pos = door.cursor();
door.print("Working");
door.set_cursor(pos.row, pos.column);
```

## See also

[`door::set_cursor`](door-set_cursor.md),
[`door::cell`](door-cell.md),
[`od_get_cursor`](../api/od_get_cursor.md),
[C++ exceptions](index.md#errors)
