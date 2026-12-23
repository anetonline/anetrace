# `door::set_unsolicited_output` (C++20)

Change delivery of warnings and operator interruptions.

## Synopsis

```cpp
bool set_unsolicited_output(bool enabled);
```

## Description

Pass `false` to defer interruptions or `true` to resume delivery and allow kernel
processing. The new state persists until changed. For scoped transfers use
`suppress_unsolicited_output` so exceptions also restore the previous state.

## Return value

The previous enabled state. Save it if the change is temporary.

## Errors

Changing the setting while a suppression guard is active reports
`errc::unsupported`. Resuming output can end the session.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
bool previous = d.set_unsolicited_output(false);
d.set_unsolicited_output(previous);
```

## See also

[`door::suppress_unsolicited_output`](door-suppress_unsolicited_output.md),
[`output_guard::restore`](output_guard-restore.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[C++ exceptions](index.md#errors)
