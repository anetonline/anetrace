# `door_builder::hotkey` (C++20)

Bind an extra operator key to a callable.

## Synopsis

```cpp
door_builder& hotkey(std::int16_t key, std::function<void()> callback);
```

## Description

Pass the native signed key code, including any extended-key bits. Calls accumulate
up to 16 registrations. The session keeps the functions and assigns available native
hotkey slots during startup. Keep captures valid until shutdown.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

An empty callable or a seventeenth registration reports `errc::invalid_argument`.
Startup can fail if too few slots remain. Exceptions from the handler are deferred
to the C++ owner.

## Example

Use `opendoors` names.

```cpp
bool refresh = false;
auto builder = door::builder().hotkey(0x3b00, [&] { refresh = true; });
```

## See also

[`door_builder::callbacks`](door_builder-callbacks.md),
[`door_builder::notifications`](door_builder-notifications.md),
[Field catalogue](fields.md),
[C++ exceptions](index.md#errors)
