# `Door::user` (Rust)

Copy the active caller’s identity and profile.

## Synopsis

```rust
pub fn user(&mut self) -> Result<User>
```

Related type · [`User`](types.md#user)

## Description

Use `name`, `alias` and `location` for owned strings and `security` for the `u16`
access level. `name_bytes()` preserves the original field for legacy record matching.
BBSDEV fields use UTF-8 independently of the wire encoding. Other legacy fields use
CP437.

Prefer the opaque ID for persistent records. BBSDEV provides the exact key. Legacy
keys can depend on a reused user number or name. Never normalize, split or display an
ID as if it were a caller name.

## Fields

Use [`Door::edit_user`](Door-edit_user.md) to apply changes. Editing a
snapshot by itself has no effect on the session. Availability and writeback
depend on the [selected file](Door-drop_file_info.md). The last column links
to the BBS-specific behavior. Text limits are in encoded bytes per string.

Compare `login_security` with `i32::from(user.security)` for an EXITINFO
caller. The former records access at login. The login time has its own
`login_time` field. Use [the remaining balance](Door-time_remaining.md)
for the door clock.

`password`, `login_password` and their CRCs use [`Secret`](Secret-expose.md).
Their debug output is redacted. Other caller data can still be private.
Passwords preserve the bytes V6 provided after parsing the file. A blank
value or zero checksum cannot establish whether the host supplied the field.

| Field | Type | Meaning | Native record |
| --- | --- | --- | --- |
| `name` | `String` | Current caller’s name. Up to 35 bytes. | [`user_name`](../control/caller.md#user_name) |
| `location` | `String` | Caller’s city or other location text. Up to 25 bytes. | [`user_location`](../control/caller.md#user_location) |
| `password` | `Secret<Vec<u8>>` | BBS password field when supplied. Keep private. Up to 15 bytes. | [`user_password`](../control/caller.md#user_password) |
| `data_phone` | `String` | Data or business telephone number. Up to 15 bytes. | [`user_dataphone`](../control/caller.md#user_dataphone) |
| `home_phone` | `String` | Home telephone number from the caller record. Up to 15 bytes. | [`user_homephone`](../control/caller.md#user_homephone) |
| `last_time` | `String` | Time of the previous call, normally HH:MM. Up to 5 bytes. | [`user_lasttime`](../control/caller.md#user_lasttime) |
| `last_date` | `String` | Date of the previous call in the host’s format. Up to 8 bytes. | [`user_lastdate`](../control/caller.md#user_lastdate) |
| `attribute` | `u8` | First EXITINFO attribute mask, including the screen-clearing preference. | [`user_attribute`](../control/caller.md#user_attribute) |
| `flags` | `[u8; 4]` | Four bytes of BBS-defined access flags. | [`user_flags`](../control/caller.md#user_flags) |
| `account_credit` | `u32` | Separate session credit in pre-RA2 EXITINFO records. | [`user_account_credit`](../control/caller.md#user_account_credit) |
| `net_credit` | `u32` | Remaining NetMail credit. | [`user_net_credit`](../control/caller.md#user_net_credit) |
| `pending` | `u32` | Value of NetMail written by this caller and pending processing. | [`user_pending`](../control/caller.md#user_pending) |
| `messages` | `u16` | Total messages written by the caller. | [`user_messages`](../control/caller.md#user_messages) |
| `last_read` | `u32` | Highest message number read. | [`user_lastread`](../control/caller.md#user_lastread) |
| `security` | `u16` | Current numeric BBS access level. | [`user_security`](../control/caller.md#user_security) |
| `calls` | `u32` | Number of calls made by this user. | [`user_numcalls`](../control/caller.md#user_numcalls) |
| `uploads` | `u32` | Files uploaded by the caller. | [`user_uploads`](../control/caller.md#user_uploads) |
| `downloads` | `u32` | Files downloaded by the caller. | [`user_downloads`](../control/caller.md#user_downloads) |
| `upload_kb` | `u32` | Total uploaded kilobytes. | [`user_upk`](../control/caller.md#user_upk) |
| `download_kb` | `u32` | Total downloaded kilobytes. | [`user_downk`](../control/caller.md#user_downk) |
| `today_kb` | `u32` | Kilobytes downloaded today. | [`user_todayk`](../control/caller.md#user_todayk) |
| `minutes_used` | `u16` | Elapsed BBS session minutes reported by EXITINFO. | [`user_time_used`](../control/caller.md#user_time_used) |
| `screen_length` | `u16` | Reported terminal rows. | [`user_screen_length`](../control/caller.md#user_screen_length) |
| `calls_since_password_change` | `u8` | Calls since the last password change. | [`user_last_pwdchange`](../control/caller.md#user_last_pwdchange) |
| `attrib2` | `u8` | Second EXITINFO caller attribute mask. | [`user_attrib2`](../control/caller.md#user_attrib2) |
| `group` | `u16` | Caller’s RemoteAccess group number. | [`user_group`](../control/caller.md#user_group) |
| `netmail_entered` | `bool` | True when new NetMail has been entered. | [`user_netmailentered`](../control/caller.md#user_netmailentered) |
| `echomail_entered` | `bool` | True when new EchoMail has been entered. | [`user_echomailentered`](../control/caller.md#user_echomailentered) |
| `login_time` | `String` | Time of the current BBS login, normally HH:MM. Up to 5 bytes. | [`user_logintime`](../control/caller.md#user_logintime) |
| `login_date` | `String` | Date of the current BBS login. Up to 8 bytes. | [`user_logindate`](../control/caller.md#user_logindate) |
| `login_security` | `i32` | Security level at login from EXITINFO.BBS. | [`user_loginsec`](../control/caller.md#user_loginsec) |
| `number` | `u16` | BBS user database record number. Numbering depends on the host. | [`user_num`](../control/caller.md#user_num) |
| `read_through` | `i16` | Raw signed EXITINFO read-through value. | [`user_readthru`](../control/caller.md#user_readthru) |
| `pages` | `i16` | Number of requests to page the operator. | [`user_numpages`](../control/caller.md#user_numpages) |
| `download_limit_kb` | `i16` | Download allowance for this call in kilobytes. | [`user_downlimit`](../control/caller.md#user_downlimit) |
| `created_at` | `String` | Creation time recorded by EXITINFO. Up to 5 bytes. | [`user_timeofcreation`](../control/caller.md#user_timeofcreation) |
| `login_password` | `Secret<Vec<u8>>` | Password captured at login. Keep private. Up to 15 bytes. | [`user_logonpassword`](../control/caller.md#user_logonpassword) |
| `wants_chat` | `bool` | True when the caller has requested chat. | [`user_wantchat`](../control/caller.md#user_wantchat) |
| `ansi` | `bool` | True permits ANSI terminal commands. | [`user_ansi`](../control/caller.md#user_ansi) |
| `minutes_deducted` | `i16` | Time deducted during this call in extended RemoteAccess records. | [`user_deducted_time`](../control/caller.md#user_deducted_time) |
| `menu_stack` | `[String; 50]` | BBS menu history with up to 50 menu names. Up to 8 bytes. | [`user_menustack`](../control/caller.md#user_menustack) |
| `menu_depth` | `u8` | BBS menu stack position. QuickBBS allows 0 through 20, other layouts through 50. | [`user_menustackpointer`](../control/caller.md#user_menustackpointer) |
| `alias` | `String` | Caller’s handle when available. Up to 35 bytes. | [`user_handle`](../control/caller.md#user_handle) |
| `comment` | `String` | Operator’s private note about this caller. Up to 80 bytes. | [`user_comment`](../control/caller.md#user_comment) |
| `first_call` | `String` | First call date from the host. Up to 8 bytes. | [`user_firstcall`](../control/caller.md#user_firstcall) |
| `combined_record` | `[u8; 200]` | Bitmap of combined message areas, starting with the low bit of byte zero. | [`user_combinedrecord`](../control/caller.md#user_combinedrecord) |
| `birthday` | `String` | Birth date used by supported status displays. Up to 8 bytes. | [`user_birthday`](../control/caller.md#user_birthday) |
| `subscription_expiry_date` | `String` | Subscription expiration date in the host’s date format. Up to 8 bytes. | [`user_subdate`](../control/caller.md#user_subdate) |
| `screen_width` | `u16` | Reported terminal columns. | [`user_screenwidth`](../control/caller.md#user_screenwidth) |
| `language` | `u8` | RemoteAccess language table index. | [`user_language`](../control/caller.md#user_language) |
| `date_format` | `u8` | RemoteAccess date display selector. | [`user_date_format`](../control/caller.md#user_date_format) |
| `forward_to` | `String` | RemoteAccess message forwarding destination. Up to 35 bytes. | [`user_forward_to`](../control/caller.md#user_forward_to) |
| `error_free` | `bool` | True denotes a connection reported as error-corrected. | [`user_error_free`](../control/caller.md#user_error_free) |
| `emsi_session` | `bool` | IEMSI session flag from RemoteAccess. | [`user_emsi_session`](../control/caller.md#user_emsi_session) |
| `emsi_terminal` | `String` | IEMSI terminal definition. Up to 40 bytes. | [`user_emsi_crtdef`](../control/caller.md#user_emsi_crtdef) |
| `emsi_protocols` | `String` | Transfer protocols reported by the IEMSI client. Up to 40 bytes. | [`user_emsi_protocols`](../control/caller.md#user_emsi_protocols) |
| `emsi_capabilities` | `String` | Client capability list from the IEMSI handshake. Up to 40 bytes. | [`user_emsi_capabilities`](../control/caller.md#user_emsi_capabilities) |
| `emsi_requests` | `String` | Client requests from the IEMSI handshake. Up to 40 bytes. | [`user_emsi_requests`](../control/caller.md#user_emsi_requests) |
| `emsi_software` | `String` | IEMSI client software identification. Up to 40 bytes. | [`user_emsi_software`](../control/caller.md#user_emsi_software) |
| `hold_attr1` | `u8` | First held-message attribute byte. | [`user_hold_attr1`](../control/caller.md#user_hold_attr1) |
| `hold_attr2` | `u8` | Second held-message attribute byte. | [`user_hold_attr2`](../control/caller.md#user_hold_attr2) |
| `hold_len` | `u8` | Raw held-message length byte. | [`user_hold_len`](../control/caller.md#user_hold_len) |
| `chat_reason` | `String` | Reason given for requesting an operator chat. Up to 77 bytes. | [`user_reasonforchat`](../control/caller.md#user_reasonforchat) |
| `call_sign` | `String` | Caller’s amateur radio call sign. Up to 11 bytes. | [`user_callsign`](../control/caller.md#user_callsign) |
| `message_area` | `u16` | Current message area number. | [`user_msg_area`](../control/caller.md#user_msg_area) |
| `file_area` | `u16` | Current file area number. | [`user_file_area`](../control/caller.md#user_file_area) |
| `protocol` | `u8` | RemoteAccess default transfer protocol selector. | [`user_protocol`](../control/caller.md#user_protocol) |
| `file_group` | `u16` | Current file group number. | [`user_file_group`](../control/caller.md#user_file_group) |
| `last_birthday_check` | `u8` | RemoteAccess last date-of-birth check byte. | [`user_last_birthday_check`](../control/caller.md#user_last_birthday_check) |
| `sex` | `u8` | Single-byte value supplied by the BBS. | [`user_sex`](../control/caller.md#user_sex) |
| `xi_record` | `u32` | Record number in USERXI.BBS. | [`user_xi_record`](../control/caller.md#user_xi_record) |
| `message_group` | `u16` | Current message group number. | [`user_msg_group`](../control/caller.md#user_msg_group) |
| `avatar` | `bool` | True permits AVATAR terminal commands. | [`user_avatar`](../control/caller.md#user_avatar) |
| `organization` | `String` | Organization from the extended caller record. Up to 50 bytes. | [`user_org`](../control/caller.md#user_org) |
| `address` | `[String; 3]` | Up to three postal address lines. Up to 50 bytes. | [`user_address`](../control/caller.md#user_address) |
| `password_crc` | `Secret<i32>` | Stored RemoteAccess password checksum. Keep private. | [`user_pwd_crc`](../control/caller.md#user_pwd_crc) |
| `login_password_crc` | `Secret<i32>` | Password checksum at login. Keep private. | [`user_logon_pwd_crc`](../control/caller.md#user_logon_pwd_crc) |
| `last_cost_menu` | `String` | Base name of the last chargeable menu. Up to 8 bytes. | [`user_last_cost_menu`](../control/caller.md#user_last_cost_menu) |
| `menu_cost` | `u16` | Cost per minute associated with `last_cost_menu`. | [`user_menu_cost`](../control/caller.md#user_menu_cost) |
| `rip` | `bool` | True when RIP graphics are active. | [`user_rip`](../control/caller.md#user_rip) |
| `rip_version` | `u8` | Raw RIP version byte supplied by RemoteAccess. | [`user_rip_ver`](../control/caller.md#user_rip_ver) |
| `attrib3` | `u8` | Third RemoteAccess caller attribute mask. | [`user_attrib3`](../control/caller.md#user_attrib3) |
| `expert` | `bool` | Expert mode preference from TRIBBS.SYS. | [`user_expert`](../control/caller.md#user_expert) |

## Return value

`Ok(User)` with `id: Option<UserId>`. The snapshot survives later calls and shutdown.

## Errors

Malformed UTF-8 in a BBSDEV field reports `Error::Encoding` under strict conversion.
Replacement mode substitutes U+FFFD. Borrow the active door on the opening thread. It
cannot cross threads.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let u = door.user()?;
door.println(if u.id.is_some() { "Ranked play" } else { "Guest play" })?;
```

## See also

[`Door::system`](Door-system.md),
[`Door::terminal`](Door-terminal.md),
[`UserId::as_bytes`](UserId-as_bytes.md),
[`User::name_bytes`](User-name_bytes.md),
[`od_get_user_id`](../api/od_get_user_id.md),
[Rust errors](index.md#errors)
