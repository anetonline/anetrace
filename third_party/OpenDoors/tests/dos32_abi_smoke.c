#include <stddef.h>
typedef enum { before_value } BeforeEnum;
typedef struct { char tag; long value; } BeforePack;
#include "OpenDoor.h"
typedef enum { after_value } AfterEnum;
typedef struct { char tag; long value; } AfterPack;

#define ABI_ASSERT(name, condition) typedef char name[(condition) ? 1 : -1]

ABI_ASSERT(enum_restored, sizeof(BeforeEnum) == sizeof(AfterEnum));
ABI_ASSERT(pack_restored, offsetof(BeforePack, value) == offsetof(AfterPack, value));
ABI_ASSERT(enum_bitmap_result_is_byte, sizeof(tODBitmapResult) == 1);
ABI_ASSERT(enum_bitmap_format_is_byte, sizeof(tODBitmapPixelFormat) == 1);
ABI_ASSERT(enum_bitmap_event_is_byte, sizeof(tODBitmapEventType) == 1);
ABI_ASSERT(enum_send_result_is_byte, sizeof(tODSendResult) == 1);
ABI_ASSERT(enum_reserve_result_is_byte, sizeof(tODReserveResult) == 1);
ABI_ASSERT(bitmap_mode_size, sizeof(tODBitmapMode) == 24);
ABI_ASSERT(bitmap_mode_format_offset, offsetof(tODBitmapMode, pixel_format) == 16);
ABI_ASSERT(bitmap_mode_palette_offset, offsetof(tODBitmapMode, palette_size) == 20);
ABI_ASSERT(bitmap_color_size, sizeof(tODBitmapColor) == 3);
ABI_ASSERT(bitmap_frame_size, sizeof(tODBitmapFrame) == 16);
ABI_ASSERT(bitmap_frame_palette_offset, offsetof(tODBitmapFrame, palette) == 12);
ABI_ASSERT(bitmap_event_size, sizeof(tODBitmapEvent) == 24);
ABI_ASSERT(bitmap_event_data_offset, offsetof(tODBitmapEvent, data) == 4);
ABI_ASSERT(enum_text_format_is_int,
   sizeof(tODEditTextFormat) == sizeof(int));
ABI_ASSERT(enum_menu_result_is_int,
   sizeof(tODEditMenuResult) == sizeof(int));
ABI_ASSERT(enum_input_event_is_int,
   sizeof(tODInputEventType) == sizeof(int));
ABI_ASSERT(edit_options_size, sizeof(tODEditOptions) == 40);
ABI_ASSERT(edit_options_format_offset,
   offsetof(tODEditOptions, TextFormat) == 16);
ABI_ASSERT(edit_options_callback_offset,
   offsetof(tODEditOptions, pfMenuCallback) == 20);
ABI_ASSERT(input_event_size, sizeof(tODInputEvent) == 12);
ABI_ASSERT(input_event_codepoint_offset,
   offsetof(tODInputEvent, dwCodePoint) == 8);
ABI_ASSERT(input_event_remote_offset,
   offsetof(tODInputEvent, bFromRemote) == 4);
ABI_ASSERT(input_event_flags_offset, offsetof(tODInputEvent, btFlags) == 6);
ABI_ASSERT(input_event_key_offset,
   offsetof(tODInputEvent, chKeyPress) == 5);
ABI_ASSERT(control_size, sizeof(tODControl) == 5704);
ABI_ASSERT(control_baud_offset, offsetof(tODControl, baud) == 60);
ABI_ASSERT(control_connect_offset,
   offsetof(tODControl, od_connect_speed) == 64);
ABI_ASSERT(control_address_offset,
   offsetof(tODControl, od_com_address) == 68);
ABI_ASSERT(control_handle_offset,
   offsetof(tODControl, od_open_handle) == 83);

int main(void)
{
   return(od_control_get() == &od_control ? 0 : 1);
}
