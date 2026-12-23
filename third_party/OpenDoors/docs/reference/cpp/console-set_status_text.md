# `console::set_status_text` (C++20)

Replace the shared personality work buffer.

## Synopsis

```cpp
void set_status_text(std::string_view text);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Pass up to 79 CP437 bytes as UTF-8 text. The helper reserves a byte for the
terminator. The buffer is shared across callbacks. To display the text use
`console::print`.

## Return value

Returns `void` on success.

## Errors

An oversized value reports `errc::invalid_argument`. Strict CP437 conversion reports
`errc::encoding` for unrepresentable text.

## Example

Use `opendoors` names.

```cpp
console::set_status_text("Ready");
console::print(console::status_text());
```

## See also

[`console::status_text`](console-status_text.md),
[`console::print`](console-print.md),
[`szStatusText`](../personality/szStatusText.md),
[C++ exceptions](index.md#errors)
