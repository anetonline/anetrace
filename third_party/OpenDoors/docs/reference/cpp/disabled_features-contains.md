# `disabled_features::contains` (C++20)

Test whether one OpenDoors feature is disabled.

## Synopsis

```cpp
constexpr bool contains(feature f) const;
```

## Description

Read the `disable` mask and pass a `feature` enumerator. This only inspects the
copied mask. A later call to `door::set` leaves the copy unchanged.

## Return value

`true` if the corresponding bit is set. For example, `true` for `feature::timeout`
means the native timeout is disabled.

## Errors

The bit test cannot fail.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto disabled = d.get(fields::disable);
if (disabled.contains(feature::timeout))
    d.println("Native timeout disabled.");
```

## See also

[`operator|`](operator-or.md),
[Field catalogue](fields.md),
[`door::get`](door-get.md),
[C++ exceptions](index.md#errors)
