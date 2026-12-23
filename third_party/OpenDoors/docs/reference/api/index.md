# C API reference {#api-function-reference}

The high-level C interface consists of the `od_*` functions declared in
`OpenDoor.h`. The functions are grouped here by the task they perform.

Most functions initialize OpenDoors automatically if necessary. Functions which
must run before initialization say so explicitly. Unless a page states
otherwise, failures place an [`ERR_*`](../constants/errors.md) value in
[`od_control.od_error`](../control/runtime.md).

After [`od_exit()`](od_exit.md) completes, the session is permanently closed.
Calls guarded by the session lifecycle report
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure). A host using
[`od_noexit`](../control/customization.md#od_noexit) may continue without
OpenDoors and may directly inspect the exported
[`od_control`](../control/index.md) object, but it cannot start a second session.

OpenDoors leaves serialization to the application. Use one lock for all API
calls, public globals and returned pointers. See [Session lifecycle](../../guides/session-lifecycle.md)
for thread handoff and Unix shutdown requirements.

See also [Getting started in C](../../getting-started.md), [types and callbacks](../types.md),
[constants](../constants.md), the [control structure](../control/index.md) and
the [console personality SDK](../personality/index.md). For other languages,
[choose a binding](../../index.md#choose-a-language).

## Function groups

### Session and caller

[`od_init`](od_init.md),
[`od_kernel`](od_kernel.md),
[`od_sleep`](od_sleep.md),
[`od_get_time`](od_get_time.md),
[`od_reset_inactivity`](od_reset_inactivity.md),
[`od_get_user_id`](od_get_user_id.md),
[`od_control_get`](od_control_get.md),
[`od_exit`](od_exit.md)

### Text display

[`od_printf`](od_printf.md),
[`od_disp_str`](od_disp_str.md),
[`od_disp`](od_disp.md),
[`od_send`](od_send.md),
[`od_enable_unsolicited_output`](od_enable_unsolicited_output.md),
[`od_disp_emu`](od_disp_emu.md),
[`od_emulate`](od_emulate.md),
[`od_repeat`](od_repeat.md),
[`od_putch`](od_putch.md)

### Color and cursor control

[`od_set_color`](od_set_color.md),
[`od_set_attrib`](od_set_attrib.md),
[`od_set_cursor`](od_set_cursor.md),
[`od_get_cursor`](od_get_cursor.md),
[`od_color_config`](od_color_config.md)

### Screen manipulation

[`od_clr_scr`](od_clr_scr.md),
[`od_save_screen`](od_save_screen.md),
[`od_restore_screen`](od_restore_screen.md),
[`od_save_screen_size`](od_save_screen_size.md),
[`od_save_screen_ex`](od_save_screen_ex.md),
[`od_restore_screen_ex`](od_restore_screen_ex.md)

### Block manipulation

[`od_clr_line`](od_clr_line.md),
[`od_gettext`](od_gettext.md),
[`od_puttext`](od_puttext.md),
[`od_scroll`](od_scroll.md)

### Windows and menus

[`od_draw_box`](od_draw_box.md),
[`od_window_create`](od_window_create.md),
[`od_window_remove`](od_window_remove.md),
[`od_popup_menu`](od_popup_menu.md)

### File display

[`od_send_file`](od_send_file.md),
[`od_send_file_section`](od_send_file_section.md),
[`od_hotkey_menu`](od_hotkey_menu.md),
[`od_list_files`](od_list_files.md)

### Input

[`od_get_answer`](od_get_answer.md),
[`od_get_key`](od_get_key.md),
[`od_get_input`](od_get_input.md),
[`od_get_input_until`](od_get_input_until.md),
[`od_set_input_utf8`](od_set_input_utf8.md),
[`od_unicode_to_cp437`](od_unicode_to_cp437.md),
[`od_cp437_to_unicode`](od_cp437_to_unicode.md),
[`od_utf8_to_cp437`](od_utf8_to_cp437.md),
[`od_cp437_to_utf8`](od_cp437_to_utf8.md),
[`od_input_str`](od_input_str.md),
[`od_edit_str`](od_edit_str.md),
[`od_clear_keybuffer`](od_clear_keybuffer.md),
[`od_multiline_edit`](od_multiline_edit.md),
[`od_key_pending`](od_key_pending.md)

### Door activity and command lines

[`od_page`](od_page.md),
[`od_spawn`](od_spawn.md),
[`od_spawnvpe`](od_spawnvpe.md),
[`od_log_open`](od_log_open.md),
[`od_log_write`](od_log_write.md),
[`od_parse_cmd_line`](od_parse_cmd_line.md),
[`od_parse_cmd_line_cons`](od_parse_cmd_line_cons.md),
[`od_split_cmd_line`](od_split_cmd_line.md),
[`od_free_split_cmd_line`](od_free_split_cmd_line.md)

### Connection and terminal

[`od_carrier`](od_carrier.md),
[`od_notify_hangup`](od_notify_hangup.md),
[`od_set_dtr`](od_set_dtr.md),
[`od_set_port`](od_set_port.md),
[`od_autodetect`](od_autodetect.md),
[`od_set_user_8bit`](od_set_user_8bit.md),
[`od_get_user_8bit`](od_get_user_8bit.md),
[`od_set_telnet_binary_fallback`](od_set_telnet_binary_fallback.md),
[`od_get_telnet_binary`](od_get_telnet_binary.md)

### Operator and personalities

[`od_chat`](od_chat.md),
[`od_add_personality`](od_add_personality.md),
[`od_set_personality`](od_set_personality.md),
[`od_set_statusline`](od_set_statusline.md)

### Reservations

[`od_reserve_configure`](od_reserve_configure.md),
[`od_reserve_request`](od_reserve_request.md),
[`od_reserve_wait`](od_reserve_wait.md),
[`od_reserve_wait_until`](od_reserve_wait_until.md),
[`od_reserve_end`](od_reserve_end.md)

### Local display

[`od_local_display_is_tty`](od_local_display_is_tty.md),
[`od_local_bitmap_open`](od_local_bitmap_open.md),
[`od_local_bitmap_present`](od_local_bitmap_present.md),
[`od_local_bitmap_wait`](od_local_bitmap_wait.md),
[`od_local_bitmap_set_pointer_visible`](od_local_bitmap_set_pointer_visible.md),
[`od_local_bitmap_close`](od_local_bitmap_close.md)
