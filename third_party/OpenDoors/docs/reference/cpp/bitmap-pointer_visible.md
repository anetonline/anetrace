# `bitmap::pointer_visible` (C++20)

Show or hide the pointer over the local bitmap.

## Synopsis

```cpp
void pointer_visible(bool visible);
```

## Description

Pass `false` to hide the system pointer when drawing a cursor into your own frame.
Pass `true` to show it again. Read motion and button events through `wait`.

## Return value

Returns `void` on success.

## Errors

Using a closed bitmap reports `errc::invalid_argument`. An unavailable backend
reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2});
image.pointer_visible(false);
image.present(std::vector<unsigned char>(320 * 200), std::array<rgb, 2>{});
image.pointer_visible(true);
```

## See also

[`bitmap::wait`](bitmap-wait.md),
[`bitmap::close`](bitmap-close.md),
[`od_local_bitmap_set_pointer_visible`](../api/od_local_bitmap_set_pointer_visible.md),
[C++ exceptions](index.md#errors)
