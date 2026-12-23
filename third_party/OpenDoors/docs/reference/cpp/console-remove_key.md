# `console::remove_key` (C++20)

Release a personality’s custom operator key.

## Synopsis

```cpp
void remove_key(std::uint16_t code);
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

Pass the same 16-bit value used with `add_key`. Remove each registration during
`personality_action::deinitialize` so it does not remain active for the next
personality.

## Return value

Returns `void` on success.

## Errors

The native procedure supplies no error result.

## Example

Use `opendoors` names.

```cpp
console::remove_key(0x3b00);
```

## See also

[`console::add_key`](console-add_key.md),
[`door_builder::add_personality`](door_builder-add_personality.md),
[`ODStatRemoveKey`](../personality/ODStatRemoveKey.md),
[C++ exceptions](index.md#errors)
