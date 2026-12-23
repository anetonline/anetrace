# `door::read_key` (C++20)

Read a decoded key without its source.

## Synopsis

```cpp
key read_key();
```

## Description

This consumes one key and discards the local or remote origin. Ordinary controls
remain characters. The native translator recognizes terminal sequences and remote
NUL-prefixed scan codes. Use raw input to preserve protocol bytes.

A `key` is a variant of `char32_t` and `extended_key`. Inspect the alternative before
reading it. Unknown extended values preserve the scan byte. Named special keys include
`shift_tab`, `home`, `end`, `up`, `down`, `left`, `right`, `page_up`, `page_down`,
`insert`, `del`, `f1` through `f12`.

## Return value

A blocking `key`. A character with value zero is still a character.

## Errors

Malformed remote UTF-8 reports `errc::encoding` in strict mode. Replacement mode
yields U+FFFD. Carrier loss may report `errc::disconnected` or `errc::session_ended`
if the kernel has already shut down.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto k = door.read_key();
if (auto ch = std::get_if<char32_t>(&k); ch && *ch == U'q')
    door.println("Quit");
```

## See also

[`door::read_event`](door-read_event.md),
[`door::answer`](door-answer.md),
[`door::read_raw`](door-read_raw.md),
[`od_get_input`](../api/od_get_input.md),
[C++ exceptions](index.md#errors)
