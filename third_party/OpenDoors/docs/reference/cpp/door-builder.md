# `door::builder` (C++20)

Create a configuration for the next caller.

## Synopsis

```cpp
static door_builder builder();
```

## Description

Creating a builder leaves the native library untouched. The default configuration uses
launcher discovery, strict text conversion, no door-specific time cap and no
notification queue. Set defaults before parsing launcher arguments. Builder settings
copy strings and return a reference to the builder. Store the builder by value when
chaining from a temporary.

## Return value

A new `opendoors::door_builder` with no live session.

## Errors

No native error is possible at this step. Validation and the one-session check happen
when opening the door.

## Example

```cpp
auto cfg = opendoors::door::builder();
cfg.program("Quiz", "1.0").local().silent();
cfg.run([](opendoors::door& d) { d.println("Ready"); });
```

## See also

[`door_builder::parse_args`](door_builder-parse_args.md),
[`door_builder::open`](door_builder-open.md),
[`door_builder::run`](door_builder-run.md),
[C++ exceptions](index.md#errors)
