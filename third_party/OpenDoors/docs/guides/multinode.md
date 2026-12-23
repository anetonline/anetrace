# Multi-node operation

Several copies of a door may run at the same time. OpenDoors reports the
current node through
[`od_control.od_node`](../reference/control/connection.md#od_node), but the
application remains responsible for choosing node-specific temporary files and
protecting shared application data.

## Named reservations

OpenDoors provides portable, cooperative filesystem-backed reservations for
resources shared by DOS, Windows, and Unix nodes. Configure one registry before
initialization:

```c
if(!od_reserve_configure("MYDOOR.SYN"))
    return 1;
od_init();
```

Every cooperating process must use the same registry path. At initialization,
OpenDoors selects the `Local` identity when
[`od_force_local`](../reference/control/customization.md#od_force_local)
is set. DOS and Windows also select `Local` when the baud rate is zero.
Other sessions use `NodeX`, where X is the node number.

OpenDoors finds or appends a fixed-size record for that identity and holds
its lifetime lock. A later session with the same identity reuses the
committed record. Failure to acquire its lifetime lock is a fatal
initialization error. OpenDoors never appends a duplicate to avoid the lock.

Use 1–31 printable ASCII characters for each reservation name. This example
skips the update if the wait for `Users` expires after 20 seconds.

```c
{
    tODReserveResult result;

    if(!od_reserve_request("Users"))
        return 1;
    result = od_reserve_wait(20000);
    if(result == OD_RESERVE_ERROR)
        return 1;

    if(result == OD_RESERVE_ACQUIRED)
    {
        FILE *users = fopen("USERS.DAT", "r+b");
        if(users != NULL)
        {
            /* Read the current record, update it, flush it, then close it. */
            fclose(users);
        }
    }
    /* Release the acquired ticket or cancel the pending request. */
    if(!od_reserve_end())
        return 1;
}
```

A session can have only one outstanding request. If the wait returns
`OD_RESERVE_PENDING`, wait again to keep your place or call
[`od_reserve_end()`](../reference/api/od_reserve_end.md) to cancel. Once
cancellation succeeds, the same session can request another resource, such
as `Scores`, even while another node still holds `Users`.

A registry I/O or locking failure during the wait returns `OD_RESERVE_ERROR`
and detaches the session from the registry. A failure to write the registry
during release or cancellation also detaches the session. After detachment,
skip protected updates for the rest of the session.

Requests with the same case-sensitive name are ordered using a bakery ticket.
Different names have independent ticket order. Brief contention on the
registry or a peer record can still make a scan return `OD_RESERVE_PENDING`
before it can compare names. Equal ticket values are expected and
are ordered by the participants' stable record indices. A participant does not
rewrite its ticket while that request remains queued.

The registry has a 128-byte header and 128-byte records with little-endian
integers. Its header is immutable after creation. Each participant writes
only its own record payload and locks peer payloads while reading them.
Unix uses shared locks for reads. Windows and DOS use exclusive locks.
The registry lock serializes appends and record-count snapshots. OpenDoors
appends a new identity at the physical end of the file. An abandoned or
partially written append slot becomes a permanent tombstone that no other
identity can use.

These guarantees are cooperative. All programs which access the protected
application resource must request the same reservation name. The shared
filesystem must propagate byte-range locks and file writes between hosts. On
DOS, multi-node operation also requires a redirector or `SHARE.EXE`
implementation which supports byte-range locking. If DOS reports that the
record-locking function does not exist, OpenDoors treats reservations as
uncontended so the same program still works on a non-shared, single-node DOS
system. That fallback does not provide coordination with another process.

See [`od_reserve_configure()`](../reference/api/od_reserve_configure.md),
[`od_reserve_request()`](../reference/api/od_reserve_request.md), and
[`od_reserve_wait()`](../reference/api/od_reserve_wait.md) for the complete
contracts.

## Protect the complete update

Acquire the reservation before reading the data that will be modified. Keep it
through the write, flush, and close. Reading first and reserving only for the
write still permits two nodes to calculate updates from the same stale value.

Keep reserved intervals short. Do not wait for user input while holding one,
and avoid unrelated display or file work. The `ex_vote.c` example uses the
`VoteUsers` and `VoteQuestions` names so updates to the two files remain
independent.

## Node-specific configuration

Node numbers remain useful for log names, work directories, temporary protocol
files, and locating per-node door-information files. They are not a substitute
for reserving shared state.

If each node has a separate door-information directory, pass the appropriate
path through the BBS command line or a per-node configuration. If all nodes
share one OpenDoors configuration file, avoid putting node-specific connection
settings in that shared file. The BBS, `TASK` environment variable, or
[`od_parse_cmd_line()`](../reference/api/od_parse_cmd_line.md) should supply the
node identity instead.
