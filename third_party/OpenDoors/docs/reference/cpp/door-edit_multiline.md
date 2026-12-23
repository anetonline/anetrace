# `door::edit_multiline` (C++20)

Edit a UTF-8 message in the native multiline editor.

## Synopsis

```cpp
std::string edit_multiline(std::string_view initial = {}, multiline_options options = {});
```

## Description

The editor works on a CP437 copy of the initial text. Set the following members of
`multiline_options` as needed.

| Member | Meaning |
| --- | --- |
| `area` | Optional zero-based inclusive `rect{left, top, right, bottom}`. Omit it for the native default. |
| `format` | `text_format::paragraphs` (default), `lines`, `ftsc` for FTSC messages or `no_wrap`. |
| `capacity` | Initial buffer size in encoded bytes including the terminator. Defaults to 4096. |
| `grow` | Allow the editor to request a larger buffer. Defaults to false. |
| `on_menu` | Optional `std::function<bool()>`. Return true to finish or false to resume editing. |
| `cp437` | Allow all high bytes as text, including Greek letters and drawing characters. In a UTF-8 session remote characters are mapped to CP437. Defaults to false. |

Even with growth enabled the initial message and its terminator must fit. The
binding owns the buffer throughout editing.

## Return value

An owned UTF-8 `std::string` containing the edited message.

## Errors

Insufficient initial capacity or a capacity larger than `UINT_MAX` reports
`errc::invalid_argument`. The binding rethrows exceptions from the menu or
allocation callback. Embedded NUL reports `errc::invalid_argument`. In strict mode
invalid UTF-8 or a character outside CP437 reports `errc::encoding`. Finish a
partial decoded key or deliberately discard it with
[`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
multiline_options options;
options.area = rect{0, 3, 69, 19};
options.grow = true;
options.on_menu = [&] {
    d.print("Finish editing? (Y/N) ");
    return d.answer("YN") == 'Y';
};
auto message = d.edit_multiline("Draft", options);
```

## See also

[`door::edit_field`](door-edit_field.md),
[`door::answer`](door-answer.md),
[`od_multiline_edit`](../api/od_multiline_edit.md),
[C++ exceptions](index.md#errors)
