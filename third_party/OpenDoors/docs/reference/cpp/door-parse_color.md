# `door::parse_color` (C++20)

Convert a configuration color description into an attribute byte.

## Synopsis

```cpp
unsigned char parse_color(std::string_view description) const;
```

## Description

Supply UTF-8 text with space- or tab-separated words. V6 looks up the configured
color names without regard to case. The first color selects the foreground and the
last subsequent color selects the background. `bright` and `flashing` set separate
bits. Parsing leaves the current screen attribute unchanged.

## Return value

An IBM PC attribute suitable for `set_attribute`. Unrecognized words are ignored.
Empty or wholly unknown input returns `0x07`.

## Errors

Embedded NUL reports `errc::invalid_argument`. In strict mode invalid UTF-8 or a
character outside CP437 reports `errc::encoding`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.set_attribute(d.parse_color("bright white on blue"));
```

## See also

[`door::set_attribute`](door-set_attribute.md),
[`door::set_color`](door-set_color.md),
[`door::print_markup`](door-print_markup.md),
[`od_color_config`](../api/od_color_config.md),
[C++ exceptions](index.md#errors)
