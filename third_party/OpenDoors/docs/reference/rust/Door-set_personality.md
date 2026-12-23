# `Door::set_personality` (Rust)

Switch the active Windows console personality.

## Synopsis

```rust
pub fn set_personality(&mut self, personality: impl Into<Personality>) -> Result<()>
```

Related type · [`Personality`](types.md#personality)

## Description

Pass a `Personality` or a registered `&str`. Switching can change the ordinary output area, keyboard mappings and paging defaults. Selection is case insensitive.

## Errors

Windows GUI, expanded consoles and Unix return `Error::Unsupported`. An ended session returns `Error::SessionEnded`. Unknown names produce a native limit error.

## Example

```rust
door.set_personality(opendoors::Personality::RemoteAccess)?;
```

## See also

[`DoorBuilder::add_personality`](DoorBuilder-add_personality.md),
[`Door::set_status_line`](Door-set_status_line.md)
