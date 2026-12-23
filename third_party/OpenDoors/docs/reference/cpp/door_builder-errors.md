# `door_builder::errors` (C++20)

Choose how to handle invalid or unrepresentable text.

## Synopsis

```cpp
door_builder& errors(encoding_errors policy);
```

## Description

`encoding_errors::strict` is the default. Use `encoding_errors::replace` to substitute
a question mark for an unavailable CP437 character and U+FFFD for malformed UTF-8
input. This includes display echo during line editing. Replacement does not relax
length limits or allow embedded NULs in C strings.

## Return value

A reference to the same builder. Later calls can replace this setting.

## Errors

The setter succeeds immediately. In strict mode a later conversion failure reports
`errc::encoding` before the affected display block is sent.

## Example

```cpp
auto cfg = opendoors::door::builder().errors(opendoors::encoding_errors::replace);
```

## See also

[`door::print`](door-print.md),
[`door::read_line`](door-read_line.md),
[`door_builder::program`](door_builder-program.md),
[`door_builder::open`](door_builder-open.md),
[C++ exceptions](index.md#errors)
