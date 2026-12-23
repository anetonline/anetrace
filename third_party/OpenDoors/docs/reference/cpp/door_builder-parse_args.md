# `door_builder::parse_args` (C++20)

Apply portable launcher options to a builder.

## Synopsis

```cpp
door_builder& parse_args(int argc, const char* const* argv);
```

## Description

Pass `argc` and `argv` as received by `main`. Parsing skips the executable name at
index zero. Successful options mutate the builder as they are processed, even if a
later one fails. The last local or drop option wins. Supply each value as a separate
argument. Accepted options and ranges appear in the [launcher
table](../../guides/cpp.md#launch-and-lifetime). Unknown options, missing values and
out-of-range numbers are rejected. The parser does not call native initialization.

## Return value

The same builder by reference.

## Errors

Help throws `errc::help_requested`. Other invalid arguments report
`errc::invalid_argument`.

## Example

```cpp
const char* argv[] = {"quiz", "--local", "--time", "15"};
auto cfg = opendoors::door::builder();
cfg.parse_args(4, argv);
```

## See also

[`door_builder::local`](door_builder-local.md),
[`door_builder::run`](door_builder-run.md),
[C++ exceptions](index.md#errors)
