# `door::clear_line` (C++20)

Erase from the cursor to the end of the current line.

## Synopsis

```cpp
void clear_line();
```

## Description

The cursor returns to its starting position. Text to the left stays intact. Use this
before overwriting a long value with a shorter value. In plain ASCII mode the library
sends spaces and backspaces and deliberately skips the last column to avoid wrapping
or scrolling. A clear at the final column may erase nothing.

## Return value

Returns `void` on success.

## Errors

Success does not guarantee erasure of the final column in plain mode. An operation
that triggers native shutdown reports `errc::session_ended`.

## Example

On an ANSI screen with room for a status field, preserve the first eight columns.

```cpp
door.set_cursor(1, 8);
door.clear_line();
door.print("Ready");
```

## See also

[`door::cursor`](door-cursor.md),
[`door::set_cursor`](door-set_cursor.md),
[`door::clear_screen`](door-clear_screen.md),
[`od_clr_line`](../api/od_clr_line.md),
[C++ exceptions](index.md#errors)
