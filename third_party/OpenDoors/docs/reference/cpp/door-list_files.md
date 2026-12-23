# `door::list_files` (C++20)

Show a FILES.BBS index with the native listing controls.

## Synopsis

```cpp
void list_files(std::string_view path = {});
```

## Description

Pass a directory containing `FILES.BBS` or the name of a compatible index. An
omitted or empty path selects `FILES.BBS` in the current directory. A caller who
stops the display early completes the operation normally.

## Return value

Returns `void` on success.

## Errors

The specification must be NUL-free and at most 99 bytes. Windows requires ASCII.
Opening or displaying the index can fail. Finish a partial decoded key or
deliberately discard it with [`clear_input`](door-clear_input.md) first. Pending
decoded input reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.list_files("uploads");
```

## See also

[`door::send_file`](door-send_file.md),
[`door::menu`](door-menu.md),
[`od_list_files`](../api/od_list_files.md),
[C++ exceptions](index.md#errors)
