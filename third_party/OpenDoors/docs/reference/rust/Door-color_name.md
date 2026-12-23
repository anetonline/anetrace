# `Door::color_name` (Rust)

Read a color keyword in the active session.

## Synopsis

```rust
pub fn color_name(&mut self, word: ColorWord) -> Result<String>
```

Related type · [`ColorWord`](types.md#colorword)

## Description

Returns the configured CP437 spelling decoded into an owned string. See [`DoorBuilder::color_name`](DoorBuilder-color_name.md) for the twelve keywords and how to customize them.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let blink = door.color_name(ColorWord::Flashing)?;
```

## See also

[`Door::parse_color`](Door-parse_color.md),
[`Door::print_colored`](Door-print_colored.md),
[`od_color_config`](../api/od_color_config.md),
[Rust errors](index.md#errors)
