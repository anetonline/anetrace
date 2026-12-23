# Python operations by task

[Startup options](startup.md) · [Types and fields](types.md) · [Helper methods](resources.md) · [Ownership and errors](index.md#ownership-and-errors)

All entries below belong to `Door`. Assign new settings to writable properties. Use
`dataclasses.replace` to change individual fields in frozen snapshots.

## Session, display and input basics

| Operation | Purpose |
| --- | --- |
| [`answer()`](Door-answer.md) | Match a printable ASCII choice without echo, ignoring case. |
| [`cell()`](Door-cell.md) | Read a zero-based screen position without moving the cursor. |
| [`clear_input()`](Door-clear_input.md) | Discard both queued input and partially decoded characters. |
| [`clear_line()`](Door-clear_line.md) | Erase from the cursor through the end of the line. |
| [`clear_screen()`](Door-clear_screen.md) | Clear the active screen and home the cursor. |
| [`close()`](Door-close.md) | Return to the BBS, keeping the caller connected. |
| [`connection`](Door-connection.md) | Current local, connected or disconnected state. |
| [`cursor`](Door-cursor.md) | Zero-based row and column in the active window. |
| [`drain_notifications()`](Door-drain_notifications.md) | Collect pending notifications. Display intercepted warnings yourself. |
| [`draw_box()`](Door-draw_box.md) | Draw a box with inclusive edges in the first 80 columns and 25 rows. |
| [`from_args()`](Door-from_args.md) | Parse launcher options without invoking the native exiting parser. |
| [`hangup()`](Door-hangup.md) | End the caller's connection and close this door. |
| [`inactivity`](Door-inactivity.md) | Timeout and advance warning as whole-second durations. Zero disables each. |
| [`key_pending()`](Door-key_pending.md) | Check for a queued byte or replayed event without consuming it. |
| [`log()`](Door-log.md) | Append a line to the configured log file and flush it. |
| [`menu()`](Door-menu.md) | Display a menu and read a choice. Return None if the file cannot open. |
| [`page_sysop()`](Door-page_sysop.md) | Prompt the caller for a reason and request an operator page. |
| [`Door.notify_hangup()`](Door-notify_hangup.md) | Forward a Unix standard I/O hangup from any thread. |
| [`poll()`](Door-poll.md) | Service the cooperative kernel during computation. |
| [`print()`](Door-print.md) | Display literal text on both screens. |
| [`println()`](Door-println.md) | Display literal text followed by CR LF. |
| [`read_event()`](Door-read_event.md) | Return the next decoded event, or None when the wait expires. |
| [`read_key()`](Door-read_key.md) | Wait for a key. Only a finite timeout can return None. |
| [`read_line()`](Door-read_line.md) | Echo and edit up to max_bytes on the wire. CR, LF and CRLF end a line. |
| [`read_raw()`](Door-read_raw.md) | Read up to size remote bytes (at most 64 KiB per call). |
| [`reset_inactivity()`](Door-reset_inactivity.md) | Restart the caller inactivity timer after meaningful activity. |
| [`restore_screen()`](Door-restore_screen.md) | Restore a saved screen from this session at the same dimensions. |
| [`save_screen()`](Door-save_screen.md) | Capture the screen for later restoration in this session. |
| [`scroll()`](Door-scroll.md) | Scroll an inclusive rectangle up by positive rows or down by negative rows. |
| [`send_file()`](Door-send_file.md) | Display a file, selecting a suitable extension when omitted. |
| [`set_attribute()`](Door-set_attribute.md) | Set the display attribute byte for subsequent output. |
| [`set_color()`](Door-set_color.md) | Select foreground and background colors for subsequent output. |
| [`set_cursor()`](Door-set_cursor.md) | Move to a zero-based row and column within the active window. |
| [`sleep()`](Door-sleep.md) | Service the caller during a finite, nonnegative delay. |
| [`suppress_unsolicited_output()`](Door-suppress_unsolicited_output.md) | Defer warnings and chat across a binary exchange on the owner thread. |
| [`system`](Door-system.md) | Copy BBS information. The active node cannot change. |
| [`telnet_binary`](Door-telnet_binary.md) | Effective Telnet BINARY directions and source, or None outside Telnet. |
| [`terminal`](Door-terminal.md) | Copy the screen size, capabilities and wire encoding. |
| [`time_remaining`](Door-time_remaining.md) | Whole-minute balance or TimeRemaining.AT_MAXIMUM. Assign a timedelta. |
| [`user`](Door-user.md) | Copy the caller profile. Assign a modified snapshot to update it. |
| [`with_reservation()`](Door-with_reservation.md) | Call work synchronously under a named ticket, with no door calls. |
| [`write_emulated()`](Door-write_emulated.md) | Interpret a trusted display stream. |
| [`write_encoded()`](Door-write_encoded.md) | Display counted CP437, including NUL. |
| [`write_raw()`](Door-write_raw.md) | Return accepted source bytes or raise SendError with retry progress. |

## Session settings

| Operation | Purpose |
| --- | --- |
| [`program_info`](Door-program_info.md) | Program name, version and copyright. |
| [`launch_settings`](Door-launch_settings.md) | Effective paths, time cap and local launch flags. |
| [`config_file`](Door-config_file.md) | Selected configuration path, if enabled. |
| [`config_keyword()`](Door-config_keyword.md) | Get the active configuration spelling. |
| [`custom_line()`](Door-custom_line.md) | Get the active custom drop-file field spelling. |
| [`legacy`](Door-legacy.md) | Read or replace registration and swapping settings. |
| [`window_options`](Door-window_options.md) | Windows frame startup settings. |
| [`input_capacity`](Door-input_capacity.md) | Native input queue capacity. |
| [`session_policy`](Door-session_policy.md) | Read or replace the session and paging policies. |
| [`exit_policy`](Door-exit_policy.md) | Exit codes and automatic termination policy. |
| [`feature_enabled()`](Door-feature_enabled.md) | Check a native feature switch. |
| [`set_feature_enabled()`](Door-set_feature_enabled.md) | Change an adjustable native feature switch. |
| [`withheld_time`](Door-withheld_time.md) | Time kept back by the maximum session limit. |
| [`last_diagnostic`](Door-last_diagnostic.md) | Most recent native diagnostic without clearing it. |
| [`take_diagnostic()`](Door-take_diagnostic.md) | Return and clear the last diagnostic. |
| [`shutdown()`](Door-shutdown.md) | Close with a native exit code and optional disconnect. |
| [`exit_process()`](Door-exit_process.md) | Shut down, then signal normal Python process exit. |

## Connection and encoding

| Operation | Purpose |
| --- | --- |
| [`drop_file_info`](Door-drop_file_info.md) | Active drop-file format and extended record indicators. |
| [`line_settings`](Door-line_settings.md) | Current line rate, port and carrier detection policy. |
| [`communications`](Door-communications.md) | Effective transport, serial settings and diagnostic handle. |
| [`local_display_is_tty`](Door-local_display_is_tty.md) | Whether the local display is attached to a terminal. |
| [`carrier_detection`](Door-carrier_detection.md) | Read or change the live carrier detection setting. |
| [`set_dtr()`](Door-set_dtr.md) | Raise or lower the serial DTR line. |
| [`set_disable_dtr_command()`](Door-set_disable_dtr_command.md) | Replace the modem hangup command. |
| [`ansi`](Door-ansi.md) | Read or change the live ANSI setting. |
| [`avatar`](Door-avatar.md) | Read or change the live AVATAR setting. |
| [`rip`](Door-rip.md) | Read or change the live RIP setting. |
| [`eight_bit`](Door-eight_bit.md) | Read or change the live eight bit setting. |
| [`encoding`](Door-encoding.md) | Read or change the live encoding setting. |
| [`autodetect()`](Door-autodetect.md) | Probe for terminal capabilities and return a fresh snapshot. |

## Text, files and windows

| Operation | Purpose |
| --- | --- |
| [`attribute`](Door-attribute.md) | Current screen attribute when available. |
| [`color_name()`](Door-color_name.md) | Get the localized color word. |
| [`parse_color()`](Door-parse_color.md) | Parse a localized attribute description. |
| [`color_markup`](Door-color_markup.md) | Delimiters for explicitly marked-up output. |
| [`print_colored()`](Door-print_colored.md) | Display trusted text with color markup. |
| [`write_colored()`](Door-write_colored.md) | Display marked-up CP437 bytes. |
| [`repeat()`](Door-repeat.md) | Display a character up to 255 times. |
| [`file_display`](Door-file_display.md) | File paging, controls, modem simulation and listing colors. |
| [`list_files()`](Door-list_files.md) | Display a FILES.BBS listing or a directory listing. |
| [`send_file_section()`](Door-send_file_section.md) | Display one named section of a screen file. |
| [`display_style`](Door-display_style.md) | Frame glyphs and built-in attributes for future drawing. |
| [`read_cells()`](Door-read_cells.md) | Copy an inclusive rectangle in row-major order. |
| [`write_cells()`](Door-write_cells.md) | Replace an inclusive rectangle with row-major character/attribute pairs. |
| [`screen_snapshot_size`](Door-screen_snapshot_size.md) | Bytes required for a complete native screen snapshot. |
| [`save_local_screen()`](Door-save_local_screen.md) | Capture the legacy local window, up to 80 by 25. |
| [`restore_local_screen()`](Door-restore_local_screen.md) | Restore a legacy local snapshot. |
| [`window()`](Door-window.md) | Draw a temporary framed window and restore its contents on exit. |

## Keyboard, editors and menus

| Operation | Purpose |
| --- | --- |
| [`elapsed`](Door-elapsed.md) | Session wall time with millisecond resolution. |
| [`read_event_until()`](Door-read_event_until.md) | Read through an absolute session deadline. Expired deadlines consume nothing. |
| [`read_byte()`](Door-read_byte.md) | Read one remote data byte, returning None on timeout. |
| [`read_byte_event()`](Door-read_byte_event.md) | Read a wire or CP437 byte or an extended key with source information. |
| [`read_key_byte()`](Door-read_key_byte.md) | Wait for a legacy keyboard byte, skipping LF. |
| [`poll_key_byte()`](Door-poll_key_byte.md) | Return an available non-LF byte. NUL and an empty queue both give None. |
| [`last_key_source`](Door-last_key_source.md) | Source of the most recent legacy byte queue read. |
| [`answer_byte()`](Door-answer_byte.md) | Match single-byte choices without echo, retaining their supplied case. |
| [`read_line_bytes()`](Door-read_line_bytes.md) | Echo bytes in the inclusive range. Enter completes and Backspace erases. |
| [`edit_field()`](Door-edit_field.md) | Edit a formatted byte field and return the text and navigation action. |
| [`edit_multiline()`](Door-edit_multiline.md) | Edit a byte document, optionally calling menu on Escape or Ctrl-Z. |
| [`hotkey_menu()`](Door-hotkey_menu.md) | Accept a single-byte choice during display or optionally wait afterwards. |
| [`popup_menu()`](Door-popup_menu.md) | Display a one-shot menu and return a zero-based index or navigation result. |
| [`popup()`](Door-popup.md) | Retain the menu between selections inside a with block. |

## Logging, prompts and callbacks

| Operation | Purpose |
| --- | --- |
| [`open_log()`](Door-open_log.md) | Open the configured log or DOOR.LOG. |
| [`logging_enabled`](Door-logging_enabled.md) | Policy for future log entries. |
| [`prompt()`](Door-prompt.md) | Read a message template, or None for a suppressed message. |
| [`set_prompt()`](Door-set_prompt.md) | Replace a literal or formatted native message. |
| [`suppress_prompt()`](Door-suppress_prompt.md) | Suppress an optional chat, shell or hangup message. |
| [`page_keys`](Door-page_keys.md) | Case-insensitive responses to the listing prompt. |
| [`chat()`](Door-chat.md) | Start native operator chat. |
| [`chat_active`](Door-chat_active.md) | Whether native operator chat is running. |
| [`chat_control`](Door-chat_control.md) | A stop handle safe to use in an owner-thread callback. |
| [`check_callbacks()`](Door-check_callbacks.md) | Raise the first pending exception from a synchronous native hook. |
| [`operator_keys`](Door-operator_keys.md) | Built-in local command mappings. |
| [`hotkeys`](Door-hotkeys.md) | Additional keys registered by the application or personality. |
| [`last_hotkey`](Door-last_hotkey.md) | Last custom operator key if still recorded. |
| [`bind_key()`](Door-bind_key.md) | Call handler synchronously on a local operator key. |
| [`unbind_key()`](Door-unbind_key.md) | Remove an application hotkey, returning whether it existed. |
| [`set_personality()`](Door-set_personality.md) | Select a built-in or registered Windows console personality. |
| [`status_line`](Door-status_line.md) | Selected Windows console status display. |
| [`status_redraw_pending`](Door-status_redraw_pending.md) | Whether the console needs a full redraw. |
| [`request_status_redraw()`](Door-request_status_redraw.md) | Schedule a full console redraw. |
| [`force_status_update()`](Door-force_status_update.md) | Refresh the Windows operator status immediately. |

## Graphics and shared files

| Operation | Purpose |
| --- | --- |
| [`bitmap()`](Door-bitmap.md) | Open indexed operator graphics until context exit. |
| [`request_reservation()`](Door-request_reservation.md) | Queue a ticket on entry. Wait for acquisition before opening shared files. |
| [`reservation()`](Door-reservation.md) | Acquire a named ticket before entering the protected block. |
| [`set_unsolicited_output()`](Door-set_unsolicited_output.md) | Set kernel output policy and return the previous value. |

## Child processes

| Operation | Purpose |
| --- | --- |
| [`split_command_line()`](Door-split_command_line.md) | Split native command bytes, retaining the program-name position. |
| [`run_program()`](Door-run_program.md) | Run a program with literal arguments and return the native exit status. |
| [`launch_program()`](Door-launch_program.md) | Launch without waiting. The child may outlive this session. |
| [`run_command()`](Door-run_command.md) | Run trusted native command text and wait. |
| [`spawn_freeze_time`](Door-spawn_freeze_time.md) | Whether a waited child freezes the caller clock. |
