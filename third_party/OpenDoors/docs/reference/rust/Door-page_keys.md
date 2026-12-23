# `Door::page_keys` (Rust)

Read the three listing response characters.

## Synopsis

```rust
pub fn page_keys(&mut self) -> Result<PageKeys>
```

Related type · [`PageKeys`](types.md#pagekeys)

## Description

The default affirmative, negative and nonstop responses are `y`, `n` and `=`. Enter and Space still accept the prompt.

## Errors

An inactive session returns `Error::SessionEnded`.

## Example

```rust
let responses = door.page_keys()?;
```

## See also

[`Door::set_page_keys`](Door-set_page_keys.md)
