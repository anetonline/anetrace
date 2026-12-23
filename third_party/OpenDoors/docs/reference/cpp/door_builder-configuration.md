# `door_builder::configuration` (C++20)

Enable the V6 configuration reader for startup.

## Synopsis

```cpp
door_builder& configuration(std::string_view path = "door.cfg");
```

## Description

The builder copies the file name and installs the configuration component. Omit the
path for `door.cfg`. Use `hooks::config` for application keywords. See the
[configuration guide](../../guides/configuration.md) for the file syntax.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

An empty path or embedded NUL reports `errc::invalid_argument`. Windows requires an
ASCII path. File processing occurs during startup.

## Example

Use `opendoors` names.

```cpp
auto builder = door::builder().configuration("scores.cfg");
```

## See also

[`door_builder::callbacks`](door_builder-callbacks.md),
[`door_builder::enable_logging`](door_builder-enable_logging.md),
[Field catalogue](fields.md),
[C++ exceptions](index.md#errors)
