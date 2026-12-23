# `console::refresh` (C++20)

Request an incremental update of the current status display.

## Synopsis

```cpp
void refresh();
```

## Description

Available in static Windows console builds only ([`ODPLAT_WIN32`](../constants/general.md#odplat_win32),
`OD_WINDOWS_CONSOLE` and [`OD_WIN32_STATIC`](../../guides/building.md)).
Serialize calls with other session operations. You can also call this from
a personality handler.

The kernel invokes the active personality’s update action when it can process the
request. A call from inside a personality callback schedules the update for later in
the kernel pass.

## Return value

Returns `void` on success.

## Errors

The native procedure supplies no error result.

## Example

Use `opendoors` names.

```cpp
console::refresh();
```

## See also

[`door::set_status_line`](door-set_status_line.md),
[`door_builder::add_personality`](door_builder-add_personality.md),
[`ODStatForceStatusUpdate`](../personality/ODStatForceStatusUpdate.md),
[C++ exceptions](index.md#errors)
