# `door::edit_field` (C++20)

Edit one masked text field at a specified position.

## Synopsis

```cpp
edit_result edit_field(position at, std::string_view format, std::string_view initial = {},
                       field_options options = {});
```

## Description

Supply zero-based `position{row, column}`, a [V6
mask](../api/od_edit_str.md#format-string) of at most 80 represented positions and
optional initial text. For example, `##` permits two digits and `Y` accepts yes or
no. Mask and text are converted from UTF-8 to CP437. A nonempty initial value
enables editing of existing text. If it exceeds the mask, V6 truncates it
before saving the value that Escape can restore.

| `field_options` member | Effect |
| --- | --- |
| `normal`, `highlight` | Attribute bytes for inactive and active text. Defaults are 7 and 0x70. |
| `blank` | Encoded fill or password character. Defaults to space. |
| `no_redraw` | Suppress ordinary full redraws at entry and exit. |
| `field_mode` | Enable Tab and arrow navigation between fields. |
| `strict` | Restrict insertion and deletion to keep mask positions aligned. |
| `password` | Display the blank character in place of entered characters. |
| `cancel` | Escape restores the initial value and cancels. |
| `fill` | Require every position before acceptance. |
| `auto_enter` | Attempt acceptance as soon as the field fills. |
| `auto_delete` | Let the first ordinary character replace the initial contents. |
| `keep_blank` | Leave unused cells filled on the display. |
| `permanent_literals` | Keep literals fixed and visible. |
| `leave_blank` | Return empty text when only leading literals remain. |
| `show_size` | Omit the extra cursor cell after the field. |
| `cp437` | Allow CP437 Latin letters in text classes and high bytes in `*` positions. |
| `unrestricted` | Accept non-C0 bytes unchanged in editable positions. Overrides `cp437`. |

With either flag, the editor maps remote UTF-8 input to CP437 in a UTF-8
session. See the [byte classes and case pairs](../api/od_edit_str.md#eight-bit-input).

All flags default to false. Leave space for the extra cursor cell unless `show_size`
is set.

## Return value

An `edit_result` with UTF-8 `text` and an `edit_action` of `accepted`, `cancelled`,
`previous` or `next`. Check the action before committing changes.

## Errors

Invalid coordinates and masks or a field that cannot fit may fail. Embedded NUL
reports `errc::invalid_argument`. In strict mode invalid UTF-8 or a character
outside CP437 reports `errc::encoding`. Finish a partial decoded key or deliberately
discard it with [`clear_input`](door-clear_input.md) first. Pending decoded input
reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto quantity = d.edit_field({5, 10}, "##", "01", {.cancel = true, .fill = true});
if (quantity.action == edit_action::accepted)
    d.println(quantity.text);
```

## See also

[`door::edit_multiline`](door-edit_multiline.md),
[`door::input_bytes`](door-input_bytes.md),
[`od_edit_str`](../api/od_edit_str.md),
[C++ exceptions](index.md#errors)
