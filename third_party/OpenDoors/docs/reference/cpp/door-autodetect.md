# `door::autodetect` (C++20)

Probe for ANSI and RIP support and return updated terminal information.

## Synopsis

```cpp
terminal_info autodetect();
```

## Description

Use this before prompting. Each remote test can discard queued input and wait up to
660 ms for a reply. Already enabled capabilities are skipped. An unanswered query
leaves the corresponding flag unchanged. Local mode enables ANSI without a probe.

## Return value

A `terminal_info` snapshot with the current `ansi`, `rip`, `columns`, `rows` and
`charset` values.

## Errors

Finish a partial decoded key or deliberately discard it with
[`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto terminal = d.autodetect();
if (terminal.ansi) d.clear_screen();
```

## See also

[`door::terminal`](door-terminal.md),
[`door::clear_input`](door-clear_input.md),
[`od_autodetect`](../api/od_autodetect.md),
[C++ exceptions](index.md#errors)
