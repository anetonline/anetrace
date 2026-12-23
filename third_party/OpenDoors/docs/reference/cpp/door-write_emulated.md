# `door::write_emulated` (C++20)

Interpret a trusted terminal display stream.

## Synopsis

```cpp
void write_emulated(std::string_view bytes, destination to = destination::both);
```

## Description

Pass a NUL-free stream containing plain bytes, ANSI, AVATAR or supported BBS codes.
`destination::both` sends output to the caller and updates the virtual screen.
`destination::local` affects only the local display and leaves a remote session’s
virtual screen unchanged. Control codes can substitute caller information or pause for
input. Keep untrusted text out of the stream.

## Return value

Returns `void` on success.

## Errors

Embedded NUL or an oversized stream reports `errc::invalid_argument`.
`destination::remote` reports `errc::unsupported`. An operation that triggers native
shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.write_emulated("\x1b[1;36mReady\x1b[0m");
```

## See also

[`door::write_encoded`](door-write_encoded.md),
[`door::send_file`](door-send_file.md),
[`door::set_color`](door-set_color.md),
[`od_disp_emu`](../api/od_disp_emu.md),
[C++ exceptions](index.md#errors)
