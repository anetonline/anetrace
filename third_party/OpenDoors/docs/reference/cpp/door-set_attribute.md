# `door::set_attribute` (C++20)

Set the complete IBM-PC display attribute byte.

## Synopsis

```cpp
void set_attribute(unsigned char attribute);
```

## Description

Bits 0–2 select the foreground, bit 3 adds intensity, bits 4–6 select the background
and bit 7 requests blink or bright background. For example, `0x1e` selects yellow on
blue. The setting affects subsequent output. Existing cells retain their attributes.
Use a saved cell’s attribute to match text already on screen.

## Return value

Returns `void` on success.

## Errors

A terminal without suitable support reports `errc::unsupported`. Supply a byte. The
native leave-unchanged sentinel is outside that range.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.set_attribute(0x1e);
door.println("Notice");
```

## See also

[`door::set_color`](door-set_color.md),
[`door::cell`](door-cell.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[C++ exceptions](index.md#errors)
