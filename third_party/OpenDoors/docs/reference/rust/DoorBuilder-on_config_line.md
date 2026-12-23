# `DoorBuilder::on_config_line` (Rust)

Observe configuration lines on the startup thread.

## Synopsis

```rust
pub fn on_config_line(mut self, handler: impl Fn(&str, &str) + 'static) -> Self
```

## Description

Use with [`config_file`](DoorBuilder-config_file.md). The handler receives every nonblank line after built-in processing. V6 removes comments and surrounding whitespace, truncates the keyword at 32 bytes and uppercases it. The binding decodes both arguments as CP437. Copy any text you need later. The callback can capture `Rc` state.

## Errors

A panic is contained and reported as `Error::CallbackPanicked` when initialization returns.

## Example

```rust
let builder = Door::builder().config_file(ConfigFile::Default)
    .on_config_line(|key, value| {
        if key == "THEME" { println!("Theme {value}"); }
    });
```

## See also

[`DoorBuilder::config_file`](DoorBuilder-config_file.md),
[`DoorBuilder::config_keyword`](DoorBuilder-config_keyword.md)
