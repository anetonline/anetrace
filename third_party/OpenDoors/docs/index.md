# OpenDoors Reference

OpenDoors handles caller connections, terminal output, keyboard input and
session limits for bulletin-board system (BBS) doors. The [introduction](introduction.md)
explains how a door interacts with the BBS, the remote caller and the local
operator.

## Choose a language

Start with the guide to run a greeting locally. Use the API reference to
look up a call, its arguments, return value and errors.

| Language | Guide | API reference | What you build with |
| --- | --- | --- | --- |
| C | [Getting started](getting-started.md) | [C functions](reference/api/index.md) | [`OpenDoor.h`](reference/api/index.md) and the native library, including DOS and legacy C++ |
| C++20 | [Writing a C++ door](guides/cpp.md) | [C++20 API](reference/cpp/index.md) | Header-only `<opendoors.hpp>` and the hosted SDK |
| Go | [Writing a Go door](guides/go.md) | [Go API](reference/go/index.md) | The `opendoors` package with cgo and bundled C sources or a shared SDK |
| Python | [Writing a Python door](guides/python.md) | [Python API](reference/python/index.md) | A matching `opendoors` wheel for GIL-enabled CPython |
| Rust | [Writing a Rust door](guides/rust.md) | [Rust API](reference/rust/index.md) | The safe `opendoors` crate or [raw bindings](reference/rust/sys.md), bundled or linked to an SDK |

Use one binding to own the session in each door process. The bindings manage
native startup, callbacks and shutdown. Their screen coordinates start at
zero. The C screen API uses one-based coordinates.

## What is covered

- Try the [example doors](guides/examples.md) for voting, keyboard-driven play
  or a binary exchange.
- Look up native [types and callbacks](reference/types.md), [constants](reference/constants.md),
  [`od_control` fields](reference/control/index.md) and [compatibility interfaces](reference/compatibility.md).
- [Build the SDK](guides/building.md) or write a [DOS personality](reference/personality/index.md)
  with [`ODStat.h`](reference/personality/index.md).
- Check [versioning and compatibility](guides/versioning.md) for the relationship
  between OpenDoors 6.40 and package version 6.4.0.

The reference covers this source tree. Low-level screen, communications
and kernel modules are internal implementation interfaces. The [V7 design](development/v7-api-design.md)
describes proposed changes.
