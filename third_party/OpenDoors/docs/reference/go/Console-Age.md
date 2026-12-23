# `Console.Age` (Go)

Format the caller’s age for local display.

## Synopsis

```go
func (c *Console) Age() (string, error)
```

## Description

OpenDoors reads `Caller.Birthday` using its native date conventions. Availability depends on the drop file and date format.

## Return value

A display string containing the age or `"?"` when the date is missing or unrecognized.

## Errors

An unknown date is a successful result. The console and all copies expire when the callback returns (`ErrSessionEnded`). Local helpers require a bundled Windows console build. Other builds return `ErrUnsupported` if invoked.

## Example

Use `c` inside a `PersonalityFunc`. This fragment belongs in a helper returning `error`.

```go
age, err := c.Age()
if err != nil {
    return err
}
return c.Printf("Age %s", age)
```

## See also

[`Console.Settings`](Console-Settings.md),
[`Console.Printf`](Console-Printf.md),
[`ODStatGetUserAge`](../personality/ODStatGetUserAge.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
