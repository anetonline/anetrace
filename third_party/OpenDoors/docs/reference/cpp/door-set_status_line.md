# `door::set_status_line` (C++20)

Select a status display in the active console personality.

## Synopsis

```cpp
void set_status_line(status_line line);
```

## Description

Use `status_line::normal`, `alternate1` through `alternate7` or `hidden`. The
personality controls the alternate displays. Hiding the status area makes its rows
available to ordinary output. If status processing is disabled the call has no
effect. The operator can change the selection again.

## Return value

Returns `void` on success.

## Errors

On Windows use the standard console. GUI, expanded console and Unix builds report
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.set_status_line(status_line::normal);
```

## See also

[`door::set_personality`](door-set_personality.md),
[`console::refresh`](console-refresh.md),
[`od_set_statusline`](../api/od_set_statusline.md),
[C++ exceptions](index.md#errors)
