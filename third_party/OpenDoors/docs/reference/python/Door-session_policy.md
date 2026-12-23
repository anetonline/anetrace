# `Door.session_policy` (Python)

Read or replace the session and paging policies.

## Synopsis

```python
door.session_policy: SessionPolicy
door.session_policy = value
```

Related types · [`Paging`](types.md#paging) · [`SessionPolicy`](types.md#sessionpolicy)

## Description

Assign a replacement to change live settings together. Disabling `caller_keyboard`
discards new remote keys. Suspending inactivity leaves session expiry active. Paging
uses local minutes 0–1439 with an exclusive end. Earlier end times cross midnight and
equal endpoints allow the whole day. `page.status=None` leaves the current display
alone.

## Return value

The current `SessionPolicy` value.

## Errors

Invalid hours or a beep outside 0–255 whole seconds raise `ValueError` before any
change. Status and diagnostic settings depend on the build.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from dataclasses import replace
from opendoors import PagePolicy

policy = door.session_policy
page = replace(policy.page, policy=PagePolicy.NEVER)
door.session_policy = replace(policy, page=page)
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
