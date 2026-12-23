# Custom door-information file formats

The configuration component can describe line-oriented drop-file formats which are not built into OpenDoors.

## Reading a custom file

Enable the [configuration component](configuration.md) and set `BBSDir`
before `CustomFileName`. Supply the filename alone. OpenDoors searches for it
as it reads that setting. The first file it opens supplies the custom data.
If none opens, normal drop-file selection can still run.

A custom file takes precedence over the usual filename search. Forced local
mode skips the custom search. During initialization [`DIS_INFOFILE`](../reference/constants/session.md#dis_infofile) disables
normal drop-file handling and an explicit `BBSDEV_DRP` takes priority over
local mode and custom data. OpenDoors does not write custom files back on exit.

Each `CustomFileLine` after a successful open consumes one physical line,
including an empty one. OpenDoors removes LF or CRLF and discards the
remainder of a line that exceeds the input buffer. Use `Ignore` to skip a
line. An unrecognized field name also consumes the line.

## Field names

The default names are case-insensitive. For Boolean fields OpenDoors skips
leading spaces and tabs and tests the first character. `1`, `T`, `Y` and `G`
mean true, including lowercase letters. Other values mean false.

| Field | Interpretation |
| --- | --- |
| `ComPort` | One-based COM number. OpenDoors subtracts one, so 0 selects the local port sentinel. |
| `FossilPort` | Zero-based port number. |
| `ModemBPS` | Decimal rate. No digits gives zero. |
| `LocalMode` | A true value sets the rate to 1 on Unix and 0 elsewhere. A later `ModemBPS` can replace it. |
| `UserName`, `UserFirstName` | Set the caller name. |
| `UserLastName` | Append a space and surname to the caller name. |
| `Alias` | Caller handle. |
| `HoursLeft` | Whole hours. |
| `MinutesLeft` | Minutes or `hh:mm`. |
| `SecondsLeft` | Seconds, `mm:ss` or `hh:mm:ss`. Each line contributes only whole minutes. |
| `ANSI`, `AVATAR`, `RIP` | Boolean terminal capabilities, set independently. |
| `PagePausing` | Boolean end-of-page pause setting. |
| `ScreenLength` | Number of lines on the caller's screen. |
| `ScreenClearing` | Boolean value controlling bit `0x02` of [`user_attribute`](../reference/control/caller.md#user_attribute). |
| `Security` | Caller access level. |
| `City` | Caller location. |
| `Node` | Node number, subject to the [startup precedence](configuration.md#files-and-startup). |
| `SysopName`, `SysopFirstName` | Set the sysop name. |
| `SysopLastName` | Append a space and surname to the sysop name. |
| `SystemName` | BBS name. |
| `Ignore` | Discard this line. |

Time fields add together. If the total is zero, initialization supplies
60 minutes. The usual door time cap still applies.

## Example

Suppose `DROPINFO.TXT` contains these eight lines.

```text
Brian Pirie
0
COM1:
9600
22:30:15 05-08-95
35
1
Ottawa, Canada
```

The corresponding configuration skips the creation timestamp on line five
and reads the remaining time as 35 minutes.

```text
CustomFileName DROPINFO.TXT
CustomFileLine UserName
CustomFileLine LocalMode
CustomFileLine ComPort
CustomFileLine ModemBPS
CustomFileLine Ignore
CustomFileLine MinutesLeft
CustomFileLine ANSI
CustomFileLine City
```
