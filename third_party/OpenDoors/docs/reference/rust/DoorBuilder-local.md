# `DoorBuilder::local` (Rust)

Force a local session and ignore launcher records.

## Synopsis

```rust
pub fn local(mut self) -> Self
```

## Description

This clears a previously selected drop path. Native startup skips drop-file discovery,
including `BBSDEV_DRP`. A subsequent drop-file option selects launcher mode again.
Local callers share the same reservation identity even if given different node
numbers. Use silent mode separately to suppress the name prompt.

On Unix, local startup checks the first nonempty value among `LC_ALL`,
`LC_CTYPE` and `LANG`. A character set of `UTF-8` or `UTF8` (case insensitive)
enables CP437-to-UTF-8 conversion for display output over standard I/O.
Other locales and an unset locale keep CP437. This lookup leaves the
process locale unchanged. An explicit [encoding](DoorBuilder-encoding.md)
takes precedence, regardless of builder call order.

## Return value

The updated `DoorBuilder`. This consumes the previous value.

## Errors

The setting itself succeeds. Remote-only transfers in a local session report
`Error::Unsupported`.

## Example

```rust
let cfg = Door::builder().local().silent();
```

## See also

[`DoorBuilder::drop_file`](DoorBuilder-drop_file.md),
[`DoorBuilder::silent`](DoorBuilder-silent.md),
[`Door::connection`](Door-connection.md),
[`DoorBuilder::init`](DoorBuilder-init.md),
[Rust errors](index.md#errors)
