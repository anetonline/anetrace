# `DoorBuilder::color_name` (Rust)

Customize one keyword for native color descriptions.

## Synopsis

```rust
pub fn color_name(self, word: ColorWord, name: impl Into<String>) -> Self
```

Related type · [`ColorWord`](types.md#colorword)

## Description

The builder uppercases ASCII letters before encoding. Each replacement can occupy 32 CP437 bytes. An empty string selects the original default. Use `ColorWord::Black`, `Blue`, `Green`, `Cyan`, `Red`, `Magenta`, `Yellow`, `White`, `Brown`, `Grey`, `Bright` or `Flashing`. Each slot is independent. Repeating a slot replaces its earlier setting. Initialization rejects embedded NUL or an oversized field before claiming the session.

## Return value

The updated builder. This consumes the previous value.

## Errors

The setter cannot fail. The setting takes effect during [initialization](DoorBuilder-init.md).

## Example

```rust
let config = Door::builder().color_name(ColorWord::Red, "ROUGE");
```

## See also

[`Door::color_name`](Door-color_name.md),
[`Door::parse_color`](Door-parse_color.md),
[`Door::print_colored`](Door-print_colored.md)
