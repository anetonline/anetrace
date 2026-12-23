# `bitmap::close` (C++20)

Leave bitmap mode and restore the local text display.

## Synopsis

```cpp
void close();
```

## Description

The window returns to the saved text surface, including its cells, cursor and status
line. Close in response to `close_request`. A second close is harmless. Destruction
also attempts to close the bitmap.

## Return value

Returns `void` on success.

## Errors

Destruction suppresses exceptions.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2});
image.close();
d.println("Back in text mode.");
```

## See also

[`door::open_bitmap`](door-open_bitmap.md),
[`bitmap::wait`](bitmap-wait.md),
[`od_local_bitmap_close`](../api/od_local_bitmap_close.md),
[C++ exceptions](index.md#errors)
