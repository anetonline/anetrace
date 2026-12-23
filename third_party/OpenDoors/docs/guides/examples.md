# Example doors

Run Hello first to check your build and keyboard input. The four hosted
bindings also provide Vote, Ski and Binary. Use a disposable working
directory for examples that write files.

| Language | Build and run | Example sources |
| --- | --- | --- |
| C | [Programming tutorial](programming-tutorial.md) | [Native examples](https://github.com/RealDeuce/OpenDoors/tree/master/examples) |
| C++20 | [Build Hello](cpp.md#build-hello) | [C++ examples](https://github.com/RealDeuce/OpenDoors/tree/master/cpp/examples) |
| Go | [Greet a caller](go.md#greet-a-caller) | [Go examples](https://github.com/RealDeuce/OpenDoors/tree/master/go/examples) |
| Python | [Run Hello](python.md#run-hello) | [Python scripts](https://github.com/RealDeuce/OpenDoors/tree/master/python/examples), including [Trivia](python.md#try-the-examples) |
| Rust | [Add the dependency](rust.md#add-the-dependency) | [Rust examples](https://github.com/RealDeuce/OpenDoors/tree/master/rust/opendoors/examples) |

## Vote

Vote uses the C example's file format. It stores users in 236-byte
`vote.usr` records and questions in 664-byte little-endian `vote.qst`
records. The lookup key in `vote.usr` preserves the caller's exact name
bytes. The question file carries no encoding tag. Use the same encoding
on all nodes. **Choose CP437 when sharing non-ASCII questions between the
C example and the bindings.**

The four bindings encode titles, answers and creator names in the session
encoding. The C example stores titles and answers exactly as
[`od_input_str()`](../reference/api/od_input_str.md) returns them. With
[UTF-8 input enabled](../reference/api/od_set_input_utf8.md), it converts
remote characters to CP437 and skips characters without a mapping. The C
example chooses the creator name's encoding separately, using
[`od_cp437_to_utf8_out`](../reference/control/connection.md#od_cp437_to_utf8_out).
A UTF-8 session can therefore produce a record with a UTF-8 creator name
and CP437 question text.

New creator names occupy up to 35 bytes ending on a character boundary.
Characters outside CP437 become `?` when converting the creator name to
CP437 for storage or display. If UTF-8 decoding of the creator name fails,
Vote reads the entire name as CP437. Old UTF-8 names in CP437 files can
still display incorrectly because every byte is valid CP437.

Give simultaneous callers distinct remote nodes. All local sessions
share one reservation identity. The bindings use `VOTE.SYN` for the
registry, `VoteUsers` and `VoteQuestions` for reservations, and `vote.log`
for the activity log. Keep prompts outside reservations. Flush and close
files before releasing a ticket.

V6 allows one outstanding ticket. After prompting, Vote rechecks and sets
the caller's flag under `VoteUsers`, then releases that ticket and updates
the count under `VoteQuestions`. If the question update is known to have
failed before changing the file, Vote attempts to undo just that flag.

The C example writes individual records in place. If a question write or
close fails, some or all of the count may already be on disk. The door
keeps the claim and reports an uncertain update to avoid counting a retry
twice. The bindings use separate replacement files.

A crash, uncertain write or failed rollback can leave the records
inconsistent. Stop all nodes, inspect both files and any leftover `.new`
files, then reconcile the records or restore both files from a consistent
backup before restarting. Successful writes and closes cannot guarantee
durability after a power loss.

## Ski

Ski uses timed input to keep the game moving while the caller steers.
Recalculate the time left to the same frame boundary after each key.

The bindings share `ski-rust.syn`, the `SkiScores` reservation and
`ski-rust.tsv`. The UTF-8 score file starts with `SKI2` and LF, followed by
at most 15 LF-terminated lines. Each line contains the score, player
name and play date, separated by tabs. The score and date are unsigned
32-bit decimal numbers. The date counts seconds since the Unix epoch.
Names contain no control characters. Use a fresh file for this format.
Keep the C game's ABI-dependent `skigame.dat` separate.

## Binary

Launch Binary through the BBS with a dedicated protocol client. Use a
plain socket or a Telnet connection with BINARY already negotiated in
both directions. The launcher fallback describes inherited state.
A later STATUS report cannot repair bytes already translated.

1. Wait for the door to send the six ASCII bytes `ODBIN1`.
2. Send a two-byte big-endian length followed by up to 4096 payload bytes.
3. Read back the length and payload. The door echoes one frame within
   a ten-second budget.

Keep unsolicited output suppressed across the exchange and its retries.
Check the Telnet mode after reads and before writes. For partial transfers,
see the [C++20](../reference/cpp/services.md#raw-transfers),
[Go](../reference/go/services.md#raw-transfers),
[Python](../reference/python/services.md#raw-transfers) or
[Rust](../reference/rust/services.md#raw-transfers) raw I/O reference.
