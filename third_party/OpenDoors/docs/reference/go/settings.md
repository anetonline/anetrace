# Go settings field reference

Use [Door.Settings](Door-Settings.md) to read a copy. For example,
`s.Caller.Alias` is the handle in the `Caller` group. Submit changes with
[Door.UpdateSettings](Door-UpdateSettings.md). For startup settings use
[Setup.BeforeInit](Config-RunWith.md#startup-order). For hooks see
[callback access](callbacks.md). Each native field link below gives the
underlying defaults, platform support and drop-file write-back rules.

## Reading and editing

A zero Go value describes an empty record. It does not reproduce an initialized
session. Edit the supplied copy, preserving unrelated fields. Native launch
options, configuration files and drop files can replace initial values. In
particular `Config.Inactivity` is applied after native initialization. Most
records depend on the BBS. A missing field may simply be zero. Keep snapshots
private and avoid logging entire records.

* `State` is always read-only. `Connection`, `Windows` and `Options.ForceLocal` are startup-only. Some other settings, such as the input queue size, only take effect during initialization.
* Changed `Caller.Minutes` must be nonnegative after startup and its sum with `State.DeductedMinutes` must stay below 32767. A changed `Caller.MenuDepth` cannot exceed 50. `Keys.HotKeyCount` cannot exceed 16.
* `Options.InactiveWarning` and `Inactivity` must be nonnegative when edited. The warning must not exceed the timeout. Use zero for both to disable idle checks.
* Fixed strings reserve one byte for termination. **Max bytes** is the encoded limit per string, including for each member of a string array. “Variable” denotes pointer-backed text. Individual template and native display limits still apply. No string accepts a NUL.
* Legacy text uses CP437. For BBSDEV, `Caller.Name`, `Alias`, `Location`, `System.Name` and `SysopName` use UTF-8. File paths use native bytes on Unix and ASCII on Windows. A borrowed handle in a snapshot does not extend its lifetime.
* `Caller.AccountCredit` holds the separate 32-bit session credit from pre-RA2 `EXITINFO.BBS`.
* `Caller.NetCredit` holds the NetMail credit. C also calls this field [`user_credit`](../control/caller.md#user_credit).
* With `EXITINFO.BBS`, compare `Caller.LoginSecurity` with `int32(Caller.Security)` to detect changes during the call. Other formats do not supply the login level.

## Groups

[Connection](#connection) · [System](#system) · [Caller](#caller) · [Event](#event) · [Options](#options) · [State](#state) · [Keys](#keys) · [Prompts](#prompts) · [Colors](#colors) · [Windows](#windows)

## Connection

`Settings.Connection` has type `ConnectionSettings`. Connection and launcher fields are fixed once startup completes. Some report what the library selected. Changing a report in `BeforeInit` does not request a new backend.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `DropFile` | `string` | 59 | Launcher file or directory search path. Configure before discovery. | [`info_path`](../control/connection.md#info_path) |
| `Baud` | `uint32` | — | Communications line rate in bits per second. Zero normally selects local operation. | [`baud`](../control/connection.md#baud) |
| `ConnectSpeed` | `uint32` | — | Reported peer connection speed in bits per second, which can differ from a locked port rate. | [`od_connect_speed`](../control/connection.md#od_connect_speed) |
| `Address` | `int16` | — | Direct DOS UART base I/O address. Legacy field on Go hosts. | [`od_com_address`](../control/connection.md#od_com_address) |
| `IRQ` | `byte` | — | Direct DOS UART interrupt line. Zero requests a default. | [`od_com_irq`](../control/connection.md#od_com_irq) |
| `Method` | `CommunicationMethod` | — | Transport selected during startup. Zero is possible without a remote connection. | [`od_com_method`](../control/connection.md#od_com_method) |
| `FlowControl` | `byte` | — | Port handshake preference. Use DefaultFlow, RTSCTSFlow or NoFlow. | [`od_com_flow_control`](../control/connection.md#od_com_flow_control) |
| `ReceiveBuffer` | `uint16` | — | Requested receive buffer size in bytes for a numbered port. | [`od_com_rx_buf`](../control/connection.md#od_com_rx_buf) |
| `TransmitBuffer` | `uint16` | — | Requested transmit buffer size in bytes for a numbered port. | [`od_com_tx_buf`](../control/connection.md#od_com_tx_buf) |
| `FIFOTrigger` | `byte` | — | Receive threshold for a legacy 16550 UART. | [`od_com_fifo_trigger`](../control/connection.md#od_com_fifo_trigger) |
| `NoFIFO` | `bool` | — | Disable the legacy direct UART FIFO. | [`od_com_no_fifo`](../control/connection.md#od_com_no_fifo) |
| `NoFossil` | `bool` | — | Bypass automatic DOS FOSSIL driver selection. | [`od_no_fossil`](../control/connection.md#od_no_fossil) |
| `UseSocket` | `bool` | — | Interpret the supplied open handle as a connected socket. | [`od_use_socket`](../control/connection.md#od_use_socket) |
| `Port` | `int16` | — | Zero-based serial port. Use Setup.Port for an explicit COM1 override. | [`port`](../control/connection.md#port) |
| `OpenHandle` | `uintptr` | — | Inherited communications handle. Its ownership and lifetime follow the launcher. | [`od_open_handle`](../control/connection.md#od_open_handle) |
| `UTF8` | `bool` | — | Convert outgoing CP437 display text to UTF-8 on supported transports. | [`od_cp437_to_utf8_out`](../control/connection.md#od_cp437_to_utf8_out) |
| `InfoType` | `DropFormat` | — | Format selected by the launcher reader. Determines record interpretation and write-back. | [`od_info_type`](../control/connection.md#od_info_type) |
| `ExtendedInfo` | `byte` | — | Nonzero when extended binary EXITINFO information was read. | [`od_extended_info`](../control/connection.md#od_extended_info) |
| `Node` | `uint16` | — | One-based node number. Zero leaves selection to the launcher at startup. | [`od_node`](../control/connection.md#od_node) |
| `RAInfo` | `byte` | — | Nonzero for RemoteAccess 1.x or 2.x extended EXITINFO layouts. | [`od_ra_info`](../control/connection.md#od_ra_info) |

`Method` uses `Fossil`, `InternalSerial`, `WindowsSerial`, `Door32`, `Socket`
or `Stdio`. Some legacy methods have no implementation on Go hosts.
`InfoType` identifies the launcher record. Values include `DropDORINFO`,
`DropEXITINFO`, `DropRA1`, `DropChain`, `DropSFDoors`, `DropCallInfo`,
`DropGAP`, `DropDoorway`, `DropQBBS275`, `DropCustom`, `DropWildcat`, `DropRA2`,
`DropTriBBS`, `DropDoor32`, `DropBBSDev`, `DropDoorDrop` and `DropNone`.
See [door information formats](../../guides/door-information-formats.md).

## System

`Settings.System` has type `SystemSettings`. BBS identity, host traffic and operator state. The wider runtime counters depend on the drop-file family.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `Name` | `string` | 39 | BBS name supplied by the host. | [`system_name`](../control/caller.md#system_name) |
| `SysopName` | `string` | 39 | Name of the system operator. | [`sysop_name`](../control/caller.md#sysop_name) |
| `Calls` | `int32` | — | System-wide call count from EXITINFO. | [`system_calls`](../control/caller.md#system_calls) |
| `LastCaller` | `string` | 35 | Previous caller’s name. | [`system_last_caller`](../control/caller.md#system_last_caller) |
| `StartDate` | `string` | 8 | Starting date of the BBS traffic log. | [`timelog_start_date`](../control/caller.md#timelog_start_date) |
| `BusyPerHour` | `[24]int16` | — | Hourly traffic counters indexed by hour 0 through 23. | [`timelog_busyperhour`](../control/caller.md#timelog_busyperhour) |
| `BusyPerDay` | `[7]int16` | — | Daily traffic counters indexed from Sunday through Saturday. | [`timelog_busyperday`](../control/caller.md#timelog_busyperday) |
| `SysopNext` | `byte` | — | Nonzero requests that the BBS reserve the next session for the sysop. | [`sysop_next`](../control/runtime.md#sysop_next) |
| `LastHandle` | `string` | 35 | Previous caller’s alias in RemoteAccess 2.x. | [`system_last_handle`](../control/caller.md#system_last_handle) |

## Caller

`Settings.Caller` has type `CallerSettings`. Caller information, terminal flags, traffic and host-specific extensions. Contact details, password fields and checksums are sensitive.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `Name` | `string` | 35 | Current caller’s name. Use Door.User for an identity snapshot. | [`user_name`](../control/caller.md#user_name) |
| `Location` | `string` | 25 | Caller’s city or other location text. | [`user_location`](../control/caller.md#user_location) |
| `Password` | `string` | 15 | BBS password field when supplied. Keep private. | [`user_password`](../control/caller.md#user_password) |
| `DataPhone` | `string` | 15 | Data or business telephone number. | [`user_dataphone`](../control/caller.md#user_dataphone) |
| `HomePhone` | `string` | 15 | Home telephone number from the caller record. | [`user_homephone`](../control/caller.md#user_homephone) |
| `LastTime` | `string` | 5 | Time of the previous call, normally HH:MM. | [`user_lasttime`](../control/caller.md#user_lasttime) |
| `LastDate` | `string` | 8 | Date of the previous call in the host’s format. | [`user_lastdate`](../control/caller.md#user_lastdate) |
| `Attribute` | `byte` | — | First EXITINFO attribute mask, including the screen-clearing preference. | [`user_attribute`](../control/caller.md#user_attribute) |
| `Flags` | `[4]byte` | — | Four bytes of BBS-defined access flags. | [`user_flags`](../control/caller.md#user_flags) |
| `AccountCredit` | `uint32` | — | Separate session credit in pre-RA2 EXITINFO records. | [`user_account_credit`](../control/caller.md#user_account_credit) |
| `NetCredit` | `uint32` | — | Remaining NetMail credit. | [`user_net_credit`](../control/caller.md#user_net_credit) |
| `Pending` | `uint32` | — | Value of NetMail written by this caller and pending processing. | [`user_pending`](../control/caller.md#user_pending) |
| `Messages` | `uint16` | — | Total messages written by the caller. | [`user_messages`](../control/caller.md#user_messages) |
| `LastRead` | `uint32` | — | Highest message number read. | [`user_lastread`](../control/caller.md#user_lastread) |
| `Security` | `uint16` | — | Current numeric BBS access level. | [`user_security`](../control/caller.md#user_security) |
| `Calls` | `uint32` | — | Number of calls made by this user. | [`user_numcalls`](../control/caller.md#user_numcalls) |
| `Uploads` | `uint32` | — | Files uploaded by the caller. | [`user_uploads`](../control/caller.md#user_uploads) |
| `Downloads` | `uint32` | — | Files downloaded by the caller. | [`user_downloads`](../control/caller.md#user_downloads) |
| `UploadKB` | `uint32` | — | Total uploaded kilobytes. | [`user_upk`](../control/caller.md#user_upk) |
| `DownloadKB` | `uint32` | — | Total downloaded kilobytes. | [`user_downk`](../control/caller.md#user_downk) |
| `TodayKB` | `uint32` | — | Kilobytes downloaded today. | [`user_todayk`](../control/caller.md#user_todayk) |
| `TimeUsed` | `uint16` | — | Elapsed BBS session minutes reported by EXITINFO. | [`user_time_used`](../control/caller.md#user_time_used) |
| `ScreenLength` | `uint16` | — | Reported terminal rows. Use Door.Terminal for the active screen size. | [`user_screen_length`](../control/caller.md#user_screen_length) |
| `LastPasswordChange` | `byte` | — | Calls since the last password change. | [`user_last_pwdchange`](../control/caller.md#user_last_pwdchange) |
| `Attrib2` | `byte` | — | Second EXITINFO caller attribute mask. | [`user_attrib2`](../control/caller.md#user_attrib2) |
| `Group` | `uint16` | — | Caller’s RemoteAccess group number. | [`user_group`](../control/caller.md#user_group) |
| `NetmailEntered` | `byte` | — | Nonzero when new NetMail has been entered. | [`user_netmailentered`](../control/caller.md#user_netmailentered) |
| `EchomailEntered` | `byte` | — | Nonzero when new EchoMail has been entered. | [`user_echomailentered`](../control/caller.md#user_echomailentered) |
| `LoginTime` | `string` | 5 | Time of the current BBS login, normally HH:MM. | [`user_logintime`](../control/caller.md#user_logintime) |
| `LoginDate` | `string` | 8 | Date of the current BBS login. | [`user_logindate`](../control/caller.md#user_logindate) |
| `Minutes` | `int16` | — | Remaining door minutes. Prefer Door.TimeRemaining and Door.SetTimeRemaining. | [`user_timelimit`](../control/caller.md#user_timelimit) |
| `LoginSecurity` | `int32` | — | Security level at login from EXITINFO.BBS. | [`user_loginsec`](../control/caller.md#user_loginsec) |
| `Number` | `uint16` | — | BBS user database record number. Numbering depends on the host. | [`user_num`](../control/caller.md#user_num) |
| `ReadThrough` | `int16` | — | Raw signed EXITINFO read-through value. | [`user_readthru`](../control/caller.md#user_readthru) |
| `Pages` | `int16` | — | Number of requests to page the operator. | [`user_numpages`](../control/caller.md#user_numpages) |
| `DownloadLimit` | `int16` | — | Download allowance for this call in kilobytes. | [`user_downlimit`](../control/caller.md#user_downlimit) |
| `CreatedAt` | `string` | 5 | Creation time recorded by EXITINFO. | [`user_timeofcreation`](../control/caller.md#user_timeofcreation) |
| `LogonPassword` | `string` | 15 | Password captured at login. Keep private. | [`user_logonpassword`](../control/caller.md#user_logonpassword) |
| `WantsChat` | `byte` | — | Nonzero when the caller has requested chat. | [`user_wantchat`](../control/caller.md#user_wantchat) |
| `ANSI` | `byte` | — | Nonzero permits ANSI terminal commands. | [`user_ansi`](../control/caller.md#user_ansi) |
| `DeductedTime` | `int16` | — | Time deducted during this call in extended RemoteAccess records. | [`user_deducted_time`](../control/caller.md#user_deducted_time) |
| `MenuStack` | `[50]string` | 8 | BBS menu history with up to 50 menu names. | [`user_menustack`](../control/caller.md#user_menustack) |
| `MenuDepth` | `byte` | — | Top of the BBS menu stack. Changes may not exceed 50. | [`user_menustackpointer`](../control/caller.md#user_menustackpointer) |
| `Alias` | `string` | 35 | Caller’s handle when available. | [`user_handle`](../control/caller.md#user_handle) |
| `Comment` | `string` | 80 | Operator’s private note about this caller. | [`user_comment`](../control/caller.md#user_comment) |
| `FirstCall` | `string` | 8 | First call date from the host. | [`user_firstcall`](../control/caller.md#user_firstcall) |
| `CombinedRecord` | `[200]byte` | — | Bitmap of combined message areas, starting with the low bit of byte zero. | [`user_combinedrecord`](../control/caller.md#user_combinedrecord) |
| `Birthday` | `string` | 8 | Birth date used by supported status displays. | [`user_birthday`](../control/caller.md#user_birthday) |
| `SubscriptionExpiryDate` | `string` | 8 | Subscription expiration date in the host’s date format. | [`user_subdate`](../control/caller.md#user_subdate) |
| `ScreenWidth` | `uint16` | — | Reported terminal columns. Use Door.Terminal for the active width. | [`user_screenwidth`](../control/caller.md#user_screenwidth) |
| `Language` | `byte` | — | RemoteAccess language table index. | [`user_language`](../control/caller.md#user_language) |
| `DateFormat` | `byte` | — | RemoteAccess date display selector. | [`user_date_format`](../control/caller.md#user_date_format) |
| `ForwardTo` | `string` | 35 | RemoteAccess message forwarding destination. | [`user_forward_to`](../control/caller.md#user_forward_to) |
| `ErrorFree` | `byte` | — | Nonzero denotes a connection reported as error-corrected. | [`user_error_free`](../control/caller.md#user_error_free) |
| `EMSISession` | `byte` | — | IEMSI session flag from RemoteAccess. | [`user_emsi_session`](../control/caller.md#user_emsi_session) |
| `EMSICRT` | `string` | 40 | IEMSI terminal definition. | [`user_emsi_crtdef`](../control/caller.md#user_emsi_crtdef) |
| `EMSIProtocols` | `string` | 40 | Transfer protocols reported by the IEMSI client. | [`user_emsi_protocols`](../control/caller.md#user_emsi_protocols) |
| `EMSICapabilities` | `string` | 40 | Client capability list from the IEMSI handshake. | [`user_emsi_capabilities`](../control/caller.md#user_emsi_capabilities) |
| `EMSIRequests` | `string` | 40 | Client requests from the IEMSI handshake. | [`user_emsi_requests`](../control/caller.md#user_emsi_requests) |
| `EMSISoftware` | `string` | 40 | IEMSI client software identification. | [`user_emsi_software`](../control/caller.md#user_emsi_software) |
| `HoldAttr1` | `byte` | — | First held-message attribute byte. | [`user_hold_attr1`](../control/caller.md#user_hold_attr1) |
| `HoldAttr2` | `byte` | — | Second held-message attribute byte. | [`user_hold_attr2`](../control/caller.md#user_hold_attr2) |
| `HoldLen` | `byte` | — | Raw held-message length byte. | [`user_hold_len`](../control/caller.md#user_hold_len) |
| `ChatReason` | `string` | 77 | Reason given for requesting an operator chat. | [`user_reasonforchat`](../control/caller.md#user_reasonforchat) |
| `CallSign` | `string` | 11 | Caller’s amateur radio call sign. | [`user_callsign`](../control/caller.md#user_callsign) |
| `MsgArea` | `uint16` | — | Current message area number. | [`user_msg_area`](../control/caller.md#user_msg_area) |
| `FileArea` | `uint16` | — | Current file area number. | [`user_file_area`](../control/caller.md#user_file_area) |
| `Protocol` | `byte` | — | RemoteAccess default transfer protocol selector. | [`user_protocol`](../control/caller.md#user_protocol) |
| `FileGroup` | `uint16` | — | Current file group number. | [`user_file_group`](../control/caller.md#user_file_group) |
| `LastBirthdayCheck` | `byte` | — | RemoteAccess last date-of-birth check byte. | [`user_last_birthday_check`](../control/caller.md#user_last_birthday_check) |
| `Sex` | `byte` | — | Single-byte value supplied by the BBS. | [`user_sex`](../control/caller.md#user_sex) |
| `UserXIRecord` | `uint32` | — | RemoteAccess auxiliary record number in `USERSXI.BBS`, supplied through `EXITINFO.BBS`. Leave it unchanged unless you manage that file. Use `Caller.Number` for the main user record. | [`user_xi_record`](../control/caller.md#user_xi_record) |
| `MsgGroup` | `uint16` | — | Current message group number. | [`user_msg_group`](../control/caller.md#user_msg_group) |
| `Avatar` | `byte` | — | Nonzero permits AVATAR terminal commands. | [`user_avatar`](../control/caller.md#user_avatar) |
| `Organization` | `string` | 50 | Organization from the extended caller record. | [`user_org`](../control/caller.md#user_org) |
| `Address` | `[3]string` | 50 | Up to three postal address lines. | [`user_address`](../control/caller.md#user_address) |
| `PasswordCRC` | `int32` | — | Stored RemoteAccess password checksum. Keep private. | [`user_pwd_crc`](../control/caller.md#user_pwd_crc) |
| `LogonPasswordCRC` | `int32` | — | Password checksum at login. Keep private. | [`user_logon_pwd_crc`](../control/caller.md#user_logon_pwd_crc) |
| `LastCostMenu` | `string` | 8 | Base name of the last chargeable menu. | [`user_last_cost_menu`](../control/caller.md#user_last_cost_menu) |
| `MenuCost` | `uint16` | — | Cost per minute associated with LastCostMenu. | [`user_menu_cost`](../control/caller.md#user_menu_cost) |
| `RIP` | `byte` | — | Nonzero when RIP graphics are active. | [`user_rip`](../control/caller.md#user_rip) |
| `RIPVer` | `byte` | — | Raw RIP version byte supplied by RemoteAccess. | [`user_rip_ver`](../control/caller.md#user_rip_ver) |
| `Attrib3` | `byte` | — | Third RemoteAccess caller attribute mask. | [`user_attrib3`](../control/caller.md#user_attrib3) |
| `Expert` | `bool` | — | Expert mode preference from TRIBBS.SYS. | [`user_expert`](../control/caller.md#user_expert) |

## Event

`Settings.Event` has type `EventSettings`. Next scheduled BBS event from EXITINFO. Read the status before interpreting a zero time or mask.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `Status` | `byte` | — | EventDeleted, EventEnabled or EventDisabled for the next BBS event. | [`event_status`](../control/caller.md#event_status) |
| `StartTime` | `string` | 5 | Scheduled event time, normally HH:MM. | [`event_starttime`](../control/caller.md#event_starttime) |
| `ErrorLevel` | `byte` | — | BBS error level associated with this event. | [`event_errorlevel`](../control/caller.md#event_errorlevel) |
| `Days` | `byte` | — | Day mask with Sunday in bit zero and Saturday in bit six. | [`event_days`](../control/caller.md#event_days) |
| `Force` | `byte` | — | Nonzero for a forced event. | [`event_force`](../control/caller.md#event_force) |
| `LastRun` | `string` | 8 | Date when the BBS event last ran. | [`event_last_run`](../control/caller.md#event_last_run) |

## Options

`Settings.Options` has type `SessionOptions`. Startup preferences and live policy. Initialization can overwrite values and will not repeat work such as allocating queues after a live edit.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `AlwaysClear` | `bool` | — | True after initialization. Set false to honor the caller’s clearing preference. | [`od_always_clear`](../control/customization.md#od_always_clear) |
| `ForceLocal` | `bool` | — | Request local operation before startup. Prefer Config.Local. | [`od_force_local`](../control/customization.md#od_force_local) |
| `LogDisabled` | `bool` | — | Suppress native activity log operations. | [`od_logfile_disable`](../control/customization.md#od_logfile_disable) |
| `LogFile` | `string` | 79 | Activity log path. Changing it cannot redirect an open stream. | [`od_logfile_name`](../control/customization.md#od_logfile_name) |
| `MaxMinutes` | `uint16` | — | Initial per-door time cap in minutes. Zero removes the cap. | [`od_maxtime`](../control/customization.md#od_maxtime) |
| `Paging` | `PagePolicy` | — | Allow, deny or schedule operator pages using PagePolicy. | [`od_okaytopage`](../control/runtime.md#od_okaytopage) |
| `PageStartMinute` | `int16` | — | First permitted minute after midnight, inclusive. Initially 480. | [`od_pagestartmin`](../control/runtime.md#od_pagestartmin) |
| `PageEndMinute` | `int16` | — | End of the daily paging interval, exclusive. Initially 1320. | [`od_pageendmin`](../control/runtime.md#od_pageendmin) |
| `PagePausing` | `bool` | — | Pause long file displays and listings at screen boundaries. | [`od_page_pausing`](../control/runtime.md#od_page_pausing) |
| `PageStatusline` | `int16` | — | Status display to show while paging the sysop. | [`od_page_statusline`](../control/runtime.md#od_page_statusline) |
| `UserKeyboardOn` | `bool` | — | Admit remote keystrokes into the input queue. | [`od_user_keyboard_on`](../control/runtime.md#od_user_keyboard_on) |
| `UpdateStatusNow` | `bool` | — | Request a full status redraw on the next kernel pass. | [`od_update_status_now`](../control/runtime.md#od_update_status_now) |
| `BoxChars` | `[8]byte` | — | CP437 border characters indexed by the Box constants. | [`od_box_chars`](../control/customization.md#od_box_chars) |
| `Keywords` | `[49]string` | 32 | Native configuration keyword names indexed in parser order. | [`od_cfg_text`](../control/customization.md#od_cfg_text) |
| `DropLines` | `[25]string` | 32 | Keywords for a custom drop-file definition. | [`od_cfg_lines`](../control/customization.md#od_cfg_lines) |
| `ConfigFile` | `string` | Variable | Configuration filename. Use Setup to enable configuration processing. | [`od_config_filename`](../control/customization.md#od_config_filename) |
| `ColorChar` | `byte` | — | Compact attribute marker for PrintMarkup. Zero disables it. | [`od_color_char`](../control/customization.md#od_color_char) |
| `ColorDelimiter` | `byte` | — | Named color delimiter for PrintMarkup. Defaults to backtick. | [`od_color_delimiter`](../control/customization.md#od_color_delimiter) |
| `ColorNames` | `[12]string` | 32 | Uppercase names used by ParseAttribute and PrintMarkup. | [`od_color_names`](../control/customization.md#od_color_names) |
| `ClearOnExit` | `bool` | — | Clear the output screen during shutdown. Initially true. | [`od_clear_on_exit`](../control/customization.md#od_clear_on_exit) |
| `DefaultRIPWindow` | `bool` | — | Keep the default RIP text window instead of selecting 23 lines on reset. | [`od_default_rip_win`](../control/customization.md#od_default_rip_win) |
| `Disabled` | `DisableFlags` | — | Bitmask of native features to suppress. | [`od_disable`](../control/customization.md#od_disable) |
| `DisableDTR` | `string` | 39 | Modem command string for disabling the response to DTR during handoff. | [`od_disable_dtr`](../control/customization.md#od_disable_dtr) |
| `DisableInactivity` | `bool` | — | Temporarily suppress inactivity warnings and shutdown. | [`od_disable_inactivity`](../control/customization.md#od_disable_inactivity) |
| `EmuSimulateModem` | `bool` | — | Pace emulated display and file output at the connection speed. | [`od_emu_simulate_modem`](../control/customization.md#od_emu_simulate_modem) |
| `ExitLevels` | `[8]byte` | — | Native shutdown codes indexed by the Exit constants. | [`od_errorlevel`](../control/customization.md#od_errorlevel) |
| `FullColor` | `bool` | — | Send complete color settings even when an attribute was already selected. | [`od_full_color`](../control/customization.md#od_full_color) |
| `FullPut` | `bool` | — | Transmit every cell during a block update, including unchanged cells. | [`od_full_put`](../control/customization.md#od_full_put) |
| `InputBufferSize` | `uint16` | — | Input ring entries allocated at startup. Zero selects 256 with 255 usable. | [`od_in_buf_size`](../control/customization.md#od_in_buf_size) |
| `Inactivity` | `int16` | — | Idle timeout in seconds. Initially 200. Zero disables it. | [`od_inactivity`](../control/customization.md#od_inactivity) |
| `InactiveWarning` | `int16` | — | Seconds before idle expiry to warn the caller. Initially 10. | [`od_inactive_warning`](../control/runtime.md#od_inactive_warning) |
| `InternalDebug` | `bool` | — | Diagnostic instrumentation flag. Only diagnostic builds use it. | [`od_internal_debug`](../control/customization.md#od_internal_debug) |
| `MaxKeyLatency` | `uint32` | — | Legacy latency field. The current kernel ignores it. | [`od_max_key_latency`](../control/runtime.md#od_max_key_latency) |
| `ListPause` | `byte` | — | Nonzero enables the pause key during file display and listing. | [`od_list_pause`](../control/customization.md#od_list_pause) |
| `ListStop` | `byte` | — | Nonzero enables stop keys during file display and listing. | [`od_list_stop`](../control/customization.md#od_list_stop) |
| `LogMessages` | `[14]string` | Variable | Templates for the 14 native activity log events. | [`od_logfile_messages`](../control/customization.md#od_logfile_messages) |
| `NoCopyright` | `bool` | — | Unused compatibility field. | [`od_nocopyright`](../control/customization.md#od_nocopyright) |
| `NoRACodes` | `bool` | — | Suppress RemoteAccess and QuickBBS substitutions. Initially true. | [`od_no_ra_codes`](../control/customization.md#od_no_ra_codes) |
| `PageLen` | `byte` | — | Duration in seconds of the audible operator page. | [`od_page_len`](../control/customization.md#od_page_len) |
| `Copyright` | `string` | 39 | Program copyright text used during startup. | [`od_prog_copyright`](../control/customization.md#od_prog_copyright) |
| `Program` | `string` | 39 | Door name used in displays and activity logging. | [`od_prog_name`](../control/customization.md#od_prog_name) |
| `Version` | `string` | 39 | Program version displayed with the door name. | [`od_prog_version`](../control/customization.md#od_prog_version) |
| `RegKey` | `uint32` | — | Unused registration key retained for compatibility. | [`od_reg_key`](../control/customization.md#od_reg_key) |
| `RegName` | `string` | 35 | Unused registration name retained for compatibility. | [`od_reg_name`](../control/customization.md#od_reg_name) |
| `SilentMode` | `bool` | — | Suppress the operator interface at initialization. Prefer Config.Silent. | [`od_silent_mode`](../control/runtime.md#od_silent_mode) |
| `StatusOn` | `bool` | — | Enable local status processing. Set false after startup to disable it. | [`od_status_on`](../control/customization.md#od_status_on) |
| `SpawnFreezeTime` | `bool` | — | Suspend caller time charging for supported waited child launches. | [`od_spawn_freeze_time`](../control/customization.md#od_spawn_freeze_time) |
| `SwappingDisable` | `bool` | — | Legacy DOS option to prevent swapping the door out for a child. | [`od_swapping_disable`](../control/customization.md#od_swapping_disable) |
| `SwappingNoEMS` | `bool` | — | Legacy DOS option to bypass expanded memory for swapping. | [`od_swapping_noems`](../control/customization.md#od_swapping_noems) |
| `SwappingPath` | `string` | 79 | Legacy DOS swap file search path. | [`od_swapping_path`](../control/customization.md#od_swapping_path) |
| `CommandHelp` | `string` | Variable | Replacement launcher help when no Usage hook is installed. | [`od_cmd_line_help`](../control/customization.md#od_cmd_line_help) |

### Paging and display

Use `PageDisabled`, `PageEnabled` or `PageDuringHours`. Set daily start and
end to minutes after midnight (0–1439). A later start than end crosses
midnight. Equal times allow paging all day.

Index `BoxChars` with `BoxUpperLeft`, `BoxTop`, `BoxUpperRight`, `BoxLeft`,
`BoxLowerLeft`, `BoxLowerRight`, `BoxBottom` and `BoxRight` in that order.
The default `ColorNames` run from black, blue, green, cyan, red, magenta,
yellow and white to brown, grey, bright and flashing. See
[Door.ParseAttribute](Door-ParseAttribute.md).

### DisableFlags

Use `s.Options.Disabled |= od.DisableLocalInput` to set a flag.
Use `&^=` to clear one without changing other bits.

| Flag | Effect |
| --- | --- |
| `DisableDropFile` | Skip discovery, reading and rewriting launcher records. Supply the startup data yourself. |
| `DisableCarrierDetection` | Suppress automatic shutdown on carrier loss. Check the connection yourself. |
| `DisableTimeout` | Suppress shutdown at the session time limit. Idle handling remains separate. |
| `DisableLocalOverride` | Allow a locked speed to override a zero drop-file rate. |
| `DisableSpeedSetting` | Leave the legacy FOSSIL port rate alone. |
| `DisableLocalInput` | Exclude ordinary local keystrokes while retaining operator commands. |
| `DisableSysopKeys` | Suppress both operator commands and ordinary local input. |
| `DisableDTR` | Omit the configured modem command for disabling DTR response. |
| `DisableSIGHUP` | Go sets this before native startup. Set it yourself in `BeforeInit` to opt out of the Go listener and forward disconnects with [`NotifyHangup`](NotifyHangup.md). |
| `DisableNamePrompt` | Skip the local caller name prompt at startup. |

### Exit codes and log messages

Set `ExitLevels[od.ExitEnabled]` nonzero to use configured native exit
levels. Other indices are `ExitCritical`, `ExitNoCarrier`, `ExitHangup`,
`ExitTimeout`, `ExitInactivity`, `ExitDropToBBS` and `ExitNormal`.
The Go process still chooses its own exit status after returning shutdown.

The 14 `LogMessages` entries cover carrier loss (0), hangup (1), time
expiry (2), inactivity (3), return to BBS (4), exit level (5), shell
entry and return (6–7), paging (8), chat start and end (9–10), caller
entry (11), chat reason (12) and normal exit (13). See
[template limits](#templates).

## State

`Settings.State` has type `SessionState`. Read-only native observations. These values can change at the next kernel call.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `ChatActive` | `bool` | — | True during native line-oriented operator chat. | [`od_chat_active`](../control/runtime.md#od_chat_active) |
| `StatusLine` | `byte` | — | Last selected status display. Index 8 means hidden. | [`od_current_statusline`](../control/runtime.md#od_current_statusline) |
| `Error` | `int16` | — | Native diagnostic slot. Check the Go operation error for a reliable result. | [`od_error`](../control/runtime.md#od_error) |
| `LastInput` | `byte` | — | Last byte reader source. Zero denotes remote and one local. | [`od_last_input`](../control/runtime.md#od_last_input) |
| `DeductedMinutes` | `int16` | — | Minutes temporarily withheld to apply the door time cap. | [`od_maxtime_deduction`](../control/runtime.md#od_maxtime_deduction) |
| `Attribute` | `int16` | — | Current IBM attribute or -1 before one has been established. | [`od_cur_attrib`](../control/runtime.md#od_cur_attrib) |
| `ReturnOnExit` | `bool` | — | True for Go-managed returning shutdown. | [`od_noexit`](../control/customization.md#od_noexit) |

## Keys

`Settings.Keys` has type `KeyBindings`. Local operator bindings. A key combines the scan byte in the upper eight bits with ASCII in the lower eight. Personality initialization can replace bindings.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `Chat` | `uint16` | — | Enter or leave operator chat. | [`key_chat`](../control/customization.md#key_chat) |
| `Shell` | `uint16` | — | Enter the local command interpreter. | [`key_dosshell`](../control/customization.md#key_dosshell) |
| `DropToBBS` | `uint16` | — | End the door and leave the remote connection for the BBS. | [`key_drop2bbs`](../control/customization.md#key_drop2bbs) |
| `Hangup` | `uint16` | — | Disconnect and end the session. | [`key_hangup`](../control/customization.md#key_hangup) |
| `KeyboardOff` | `uint16` | — | Toggle remote keyboard input. | [`key_keyboardoff`](../control/customization.md#key_keyboardoff) |
| `LessTime` | `uint16` | — | Subtract one minute from the caller’s balance. | [`key_lesstime`](../control/customization.md#key_lesstime) |
| `Lockout` | `uint16` | — | Set security to zero and disconnect the caller. | [`key_lockout`](../control/customization.md#key_lockout) |
| `MoreTime` | `uint16` | — | Add one minute to the caller’s balance. | [`key_moretime`](../control/customization.md#key_moretime) |
| `Status` | `[9]uint16` | — | Keys indexed by status display number, including 8 to hide. | [`key_status`](../control/customization.md#key_status) |
| `SysopNext` | `uint16` | — | Toggle the next-session operator reservation. | [`key_sysopnext`](../control/customization.md#key_sysopnext) |
| `HotKeyCount` | `byte` | — | Number of occupied custom key slots, at most 16. | [`od_num_keys`](../control/customization.md#od_num_keys) |
| `HotKeys` | `[16]int16` | — | Active operator key codes. Use Setup.HotKeys to install actions. | [`od_hot_key`](../control/customization.md#od_hot_key) |
| `LastHotKey` | `int16` | — | Most recently recognized custom key. Convert to uint16 for comparisons. | [`od_last_hot`](../control/runtime.md#od_last_hot) |

## Prompts

`Settings.Prompts` has type `Prompts`. CP437 text, response bytes and templates for operator and caller messages. Set live replacements after initialization when it supplies its own defaults.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `AfterChat` | `string` | Variable | Text at chat cleanup before AfterChat runs. | [`od_after_chat`](../control/customization.md#od_after_chat) |
| `AfterShell` | `string` | Variable | Text after the local shell returns. | [`od_after_shell`](../control/customization.md#od_after_shell) |
| `BeforeChat` | `string` | Variable | Text displayed after the chat hook accepts entry. | [`od_before_chat`](../control/customization.md#od_before_chat) |
| `BeforeShell` | `string` | Variable | Text before invoking the local shell. | [`od_before_shell`](../control/customization.md#od_before_shell) |
| `ChatReason` | `string` | Variable | Question asking why the caller wants chat. | [`od_chat_reason`](../control/customization.md#od_chat_reason) |
| `Continue` | `string` | Variable | File display and listing page prompt. | [`od_continue`](../control/customization.md#od_continue) |
| `ContinueYes` | `byte` | — | Response byte requesting another page. | [`od_continue_yes`](../control/customization.md#od_continue_yes) |
| `ContinueNo` | `byte` | — | Response byte stopping the display. | [`od_continue_no`](../control/customization.md#od_continue_no) |
| `ContinueNonstop` | `byte` | — | Response byte requesting uninterrupted display. | [`od_continue_nonstop`](../control/customization.md#od_continue_nonstop) |
| `Day` | `[7]string` | Variable | Short weekday names in Sunday-first order. | [`od_day`](../control/customization.md#od_day) |
| `HangingUp` | `string` | Variable | Local notice while disconnecting. | [`od_hanging_up`](../control/customization.md#od_hanging_up) |
| `Exiting` | `string` | Variable | Local notice when returning to the BBS. | [`od_exiting`](../control/customization.md#od_exiting) |
| `HelpText` | `string` | Variable | First row of standard personality key help. | [`od_help_text`](../control/customization.md#od_help_text) |
| `HelpText2` | `string` | Variable | Second row of standard personality key help. | [`od_help_text2`](../control/customization.md#od_help_text2) |
| `InactivityTimeout` | `string` | Variable | Notice when the inactivity limit is reached. | [`od_inactivity_timeout`](../control/customization.md#od_inactivity_timeout) |
| `InactivityWarning` | `string` | Variable | Notice before the inactivity limit is reached. | [`od_inactivity_warning`](../control/customization.md#od_inactivity_warning) |
| `Month` | `[12]string` | Variable | Short month names in January-first order. | [`od_month`](../control/customization.md#od_month) |
| `NoKeyboard` | `string` | Variable | Indicator for disabled caller input. | [`od_no_keyboard`](../control/customization.md#od_no_keyboard) |
| `NoSysop` | `string` | Variable | Message when the operator cannot be paged. | [`od_no_sysop`](../control/customization.md#od_no_sysop) |
| `NoResponse` | `string` | Variable | Message when an operator page expires. | [`od_no_response`](../control/customization.md#od_no_response) |
| `NoTime` | `string` | Variable | Notice on expiration of the session time balance. | [`od_no_time`](../control/customization.md#od_no_time) |
| `Offline` | `string` | Variable | Marker for an unavailable file in a listing. | [`od_offline`](../control/customization.md#od_offline) |
| `Paging` | `string` | Variable | Message while signaling the operator. | [`od_paging`](../control/customization.md#od_paging) |
| `PressKey` | `string` | Variable | Prompt following an unavailable or unanswered page. | [`od_press_key`](../control/customization.md#od_press_key) |
| `SendingRIP` | `string` | Variable | Local prefix for a RIP file sent without local echo. | [`od_sending_rip`](../control/customization.md#od_sending_rip) |
| `StatusLine` | `[3]string` | Variable | Three strings used to construct the standard status display. | [`od_status_line`](../control/customization.md#od_status_line) |
| `SysopNext` | `string` | Variable | Indicator that the operator has the next session. | [`od_sysop_next`](../control/customization.md#od_sysop_next) |
| `TimeLeft` | `string` | Variable | Status template for remaining minutes. | [`od_time_left`](../control/customization.md#od_time_left) |
| `TimeWarning` | `string` | Variable | Template for warnings at three, two and one minute remaining. | [`od_time_warning`](../control/customization.md#od_time_warning) |
| `WantChat` | `string` | Variable | Indicator for a pending chat request. | [`od_want_chat`](../control/customization.md#od_want_chat) |

### Templates

These fields use native format strings. Use trusted templates and `%%`
for a literal percent. The binding permits a prefix of the listed
conversions in order. Keep widths small. It rejects unsupported conversions,
precision syntax and widths over 1024.

| Field | Allowed arguments |
| --- | --- |
| `TimeWarning`, `TimeLeft` | One `%d` for minutes. The warning must fit 79 bytes after allowing at least 11 bytes for the number. |
| `StatusLine[1]` | Two `%s` strings followed by `%lu`. |
| `Options.LogMessages[5]` | One `%d` for the exit level. |
| `Options.LogMessages[11]` and `[12]` | One `%s` for the caller or chat reason, respectively. |

Allow room for expanded values. Each formatted log entry must fit 1024
bytes before its terminator. See [native logging](../../guides/logging.md).

## Colors

`Settings.Colors` has type `DisplayColors`. Complete IBM text attributes for chat, file listings, local windows and menus. The low four bits select the foreground and the upper bits set the background and blink.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `ChatSysop` | `byte` | — | Operator text during chat. | [`od_chat_color1`](../control/customization.md#od_chat_color1) |
| `ChatCaller` | `byte` | — | Caller text during chat. | [`od_chat_color2`](../control/customization.md#od_chat_color2) |
| `ListComment` | `byte` | — | Description and comment text in file listings. | [`od_list_comment_col`](../control/customization.md#od_list_comment_col) |
| `ListName` | `byte` | — | Filename in file listings. | [`od_list_name_col`](../control/customization.md#od_list_name_col) |
| `ListOffline` | `byte` | — | Missing file indicator. | [`od_list_offline_col`](../control/customization.md#od_list_offline_col) |
| `ListSize` | `byte` | — | File size in listings. | [`od_list_size_col`](../control/customization.md#od_list_size_col) |
| `ListTitle` | `byte` | — | File listing heading. | [`od_list_title_col`](../control/customization.md#od_list_title_col) |
| `LocalWindow` | `byte` | — | Text and borders in local message windows. | [`od_local_win_col`](../control/customization.md#od_local_win_col) |
| `Continue` | `byte` | — | Page continuation prompt. | [`od_continue_col`](../control/customization.md#od_continue_col) |
| `MenuTitle` | `byte` | — | Popup title. | [`od_menu_title_col`](../control/customization.md#od_menu_title_col) |
| `MenuBorder` | `byte` | — | Popup frame. | [`od_menu_border_col`](../control/customization.md#od_menu_border_col) |
| `MenuText` | `byte` | — | Ordinary popup item text. | [`od_menu_text_col`](../control/customization.md#od_menu_text_col) |
| `MenuKey` | `byte` | — | Hotkey in an unselected item. | [`od_menu_key_col`](../control/customization.md#od_menu_key_col) |
| `MenuHighlight` | `byte` | — | Selected item text. | [`od_menu_highlight_col`](../control/customization.md#od_menu_highlight_col) |
| `MenuHighKey` | `byte` | — | Hotkey in the selected item. | [`od_menu_highkey_col`](../control/customization.md#od_menu_highkey_col) |

## Windows

`Settings.Windows` has type `WindowsSettings`. Windows-only startup values. Other hosts return zeros and reject changes with ErrUnsupported.

| Field | Go type | Max bytes | Meaning | Native field |
| --- | --- | --- | --- | --- |
| `AppIcon` | `uintptr` | — | Borrowed Windows application icon handle for startup. | [`od_app_icon`](../control/customization.md#od_app_icon) |
| `ShowWindow` | `int32` | — | WinMain show command applied during GUI initialization. | [`od_cmd_show`](../control/customization.md#od_cmd_show) |
