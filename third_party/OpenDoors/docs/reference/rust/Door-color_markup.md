# `Door::color_markup` (Rust)

Read the markers used by formatted color output.

## Synopsis

```rust
pub fn color_markup(&mut self) -> Result<ColorMarkup>
```

Related type · [`ColorMarkup`](types.md#colormarkup)

## Description

`delimiter: Option<char>` encloses a named color description. `attribute_prefix: Option<char>` introduces one attribute byte. The initial delimiter is a backtick. The binary prefix starts disabled.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let original = door.color_markup()?;
```

## See also

[`Door::set_color_markup`](Door-set_color_markup.md),
[`Door::print_colored`](Door-print_colored.md),
[`od_printf`](../api/od_printf.md),
[Rust errors](index.md#errors)
