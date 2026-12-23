# `door::save_local_screen` (C++20)

Capture the legacy 80-column local text window.

## Synopsis

```cpp
local_screen save_local_screen() const;
```

## Description

The active local window must span all 80 columns and have at most 25 rows. The
snapshot includes its cursor, attribute and cell data. Plain ASCII mode is
supported. For a screen of another size use `save_screen`.

## Return value

An owned `local_screen` with 4,004 bytes of native storage. Pass it to
`restore_local_screen`.

## Errors

An incompatible window or a native capture failure throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto saved = d.save_local_screen();
d.println("Press a key to continue.");
d.read_key();
d.restore_local_screen(saved);
```

## See also

[`door::restore_local_screen`](door-restore_local_screen.md),
[`door::save_screen`](door-save_screen.md),
[`od_save_screen`](../api/od_save_screen.md),
[C++ exceptions](index.md#errors)
