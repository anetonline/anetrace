# `door::popup_menu` (C++20)

Display a menu and return a selection or navigation action.

## Synopsis

```cpp
popup_result popup_menu(position at, std::string_view title, std::string_view items,
                        popup_options options = {});
```

## Description

Pass a zero-based `position{row, column}`. Separate items with a pipe and prefix a
shortcut letter with a caret. The menu can contain up to 21 items of up to 76
characters each. The entire border must fit within 80 columns by 25 rows. The title
and items use UTF-8 converted to CP437.

| `popup_options` member | Effect |
| --- | --- |
| `cancel` | Allow Escape to cancel. |
| `pulldown` | Return left and right arrow actions. |
| `keep` | Leave the menu on screen after a selection. Cancellation and navigation still remove it. |
| `level` | Select one of 11 slots, numbered 0 through 10. |

Flags default to false and the level defaults to zero. Reuse a retained menu at its
original level or call `dismiss_popup`. Use another level for a submenu.

## Return value

A `popup_result` variant containing a zero-based `std::size_t` index or
`popup_navigation::cancel`, `left` or `right`.

## Errors

Invalid geometry, item limits, unsupported displays and invalid levels can fail.
Embedded NUL reports `errc::invalid_argument`. In strict mode invalid UTF-8 or a
character outside CP437 reports `errc::encoding`. Finish a partial decoded key or
deliberately discard it with [`clear_input`](door-clear_input.md) first. Pending
decoded input reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto result = d.popup_menu({3, 6}, "File", "^Open|^Quit", {.cancel = true});
if (auto choice = std::get_if<std::size_t>(&result); choice && *choice == 0)
    d.println("Open");
```

## See also

[`door::dismiss_popup`](door-dismiss_popup.md),
[`door::menu_bytes`](door-menu_bytes.md),
[`door::open_window`](door-open_window.md),
[`od_popup_menu`](../api/od_popup_menu.md),
[C++ exceptions](index.md#errors)
