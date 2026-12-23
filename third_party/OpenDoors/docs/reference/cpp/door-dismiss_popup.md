# `door::dismiss_popup` (C++20)

Remove a menu retained at a particular level.

## Synopsis

```cpp
void dismiss_popup(int level = 0);
```

## Description

Use the same level (0 through 10) passed in `popup_options` with `keep = true`. Only
a selection leaves a menu to dismiss. Escape and pulldown navigation already remove
it. For nested menus dismiss the inner level first.

## Return value

Returns `void` on success.

## Errors

A rejected level or a failure to remove the menu throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto choice = d.popup_menu({2, 4}, "File", "^Save|^Quit", {.keep = true, .level = 1});
if (std::holds_alternative<std::size_t>(choice))
    d.dismiss_popup(1);
```

## See also

[`door::popup_menu`](door-popup_menu.md),
[`window::close`](window-close.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[C++ exceptions](index.md#errors)
