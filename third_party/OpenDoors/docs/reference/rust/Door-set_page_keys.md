# `Door::set_page_keys` (Rust)

Change all three listing responses.

## Synopsis

```rust
pub fn set_page_keys(&mut self, keys: PageKeys) -> Result<()>
```

Related type · [`PageKeys`](types.md#pagekeys)

## Description

The native loop compares both cases. It also recognizes its standard stop controls. Update the displayed prompt separately.

## Errors

An inactive session returns `Error::SessionEnded`. Each response must have an exact CP437 representation.

## Example

```rust
door.set_page_keys(opendoors::PageKeys { yes: 'j', no: 'n', nonstop: '*' })?;
door.set_prompt(opendoors::Prompt::Continue, "Weiter? [J/n/*]")?;
```

## See also

[`Door::page_keys`](Door-page_keys.md),
[`Door::set_prompt`](Door-set_prompt.md)
