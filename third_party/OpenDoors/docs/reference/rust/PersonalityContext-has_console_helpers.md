# `PersonalityContext::has_console_helpers` (Rust)

Check the linked console SDK.

## Synopsis

```rust
pub fn has_console_helpers() -> bool
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

This reflects the link mode. Actual status drawing requires a classic Windows console. The Windows DLL exports the personality operations without the additional local helpers.

## Errors

Infallible.

## Example

```rust
let available = opendoors::PersonalityContext::has_console_helpers();
```

## See also

[`DoorBuilder::add_personality`](DoorBuilder-add_personality.md)
