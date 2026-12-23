# `door_builder::text_encoding` (C++20)

Choose the default connection encoding.

## Synopsis

```cpp
door_builder& text_encoding(encoding value);
```

## Description

Select `encoding::cp437` or `encoding::utf8`. An explicit BBSDEV terminal encoding
overrides this choice. Check the terminal snapshot after startup. Display cells remain
CP437 and local keyboard bytes are decoded as CP437. This option does not change the
encoding of caller fields or raw transfers.

For [local sessions](door_builder-local.md) on Unix, this setting overrides
the terminal encoding inferred from the character locale.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

This setter cannot fail. It makes no native call.

## Example

```cpp
auto cfg = opendoors::door::builder().text_encoding(opendoors::encoding::utf8);
```

## See also

[`door::terminal`](door-terminal.md),
[`door::write_encoded`](door-write_encoded.md),
[`door_builder::errors`](door_builder-errors.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
