# `console::add_key` (C++20)

Register a local operator key for the active personality.

## Synopsis

```cpp
void add_key(std::uint16_t code);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Use an IBM scan-code and ASCII key value. Add keys during
`personality_action::initialize`, handle `custom_key` and remove the same codes
during `deinitialize`. The native table holds 16 entries.

## Return value

Returns `void` on success.

## Errors

The native procedure does not report table overflow.

## Example

Use `opendoors` names.

```cpp
console::add_key(0x3b00);
```

## See also

[`console::remove_key`](console-remove_key.md),
[`door_builder::add_personality`](door_builder-add_personality.md),
[`ODStatAddKey`](../personality/ODStatAddKey.md),
[C++ exceptions](index.md#errors)
