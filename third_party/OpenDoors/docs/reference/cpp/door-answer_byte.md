# `door::answer_byte` (C++20)

Wait without echo for a matching byte from a choice list.

## Synopsis

```cpp
char answer_byte(std::string_view choices);
```

## Description

Pass a nonempty, NUL-free sequence of encoded choices. Matching ignores letter case.
Include carriage return to accept Enter. Multibyte characters are tested one byte at
a time.

## Return value

The matched `char` as spelled in the supplied list. For example, typing a lowercase
y when `choices` is `"YN"` returns uppercase Y.

## Errors

The key reader discards LF. Empty choices, LF-only choices or embedded NUL
report `errc::invalid_argument`. Finish a partial
decoded key or deliberately discard it with [`clear_input`](door-clear_input.md)
first. Pending decoded input reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (d.answer_byte("YN\r") == 'Y')
    d.println("Confirmed");
```

## See also

[`door::answer`](door-answer.md),
[`door::input_bytes`](door-input_bytes.md),
[`od_get_answer`](../api/od_get_answer.md),
[C++ exceptions](index.md#errors)
