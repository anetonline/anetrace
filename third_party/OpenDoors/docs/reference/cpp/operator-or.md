# `operator|` (C++20)

Add a disabled feature to a copy of an OpenDoors mask.

## Synopsis

```cpp
constexpr disabled_features operator|(disabled_features set, feature value);
```

## Description

Combine a `disabled_features` value with one `feature`. The left operand can also be
a single `feature`. Store the result with `set` to apply it.

## Return value

A new `disabled_features` containing all previous bits and the selected bit. Adding
the same feature twice leaves the result unchanged.

## Errors

Combining flags cannot fail.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto disabled = d.get(fields::disable);
d.set(fields::disable, disabled | feature::sysop_keys);
```

## See also

[`disabled_features::contains`](disabled_features-contains.md),
[Field catalogue](fields.md),
[`door::set`](door-set.md),
[C++ exceptions](index.md#errors)
