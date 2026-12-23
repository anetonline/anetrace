# `Door.launch_program` (Python)

Launch without waiting. The child may outlive this session.

## Synopsis

```python
door.launch_program(
    path: Path, args: Sequence[str] = (), *, env: Mapping[str, str] | None = None,
    arg0: str | None = None
) -> None
```

## Description

Supply individual literal arguments and optional argument zero as for `run_program`.
An explicit `env` mapping replaces the child environment. The child can outlive the
session. Unix reaps an intermediate process and Windows closes the process handle. No
process identifier or later exit status is available.

## Return value

Returns `None` on success.

## Errors

Invalid arguments and immediate launch failures raise exceptions. Successful launch
gives no guarantee that the child finished successfully.

## Example

Inside an active `Door` context, with the session named `door`.

```python
import sys

door.launch_program(sys.executable, ["make_report.py", "scores.dat"])
```

## See also

[`Door.run_program`](Door-run_program.md),
[`Door.run_command`](Door-run_command.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
