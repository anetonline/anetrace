#include "drop_strings.h"
#define UT_CUSTOM_MOCK_od_set_user_8bit
#define UT_CUSTOM_MOCK_od_set_input_utf8
#define UT_CUSTOM_MOCK_od_cp437_to_utf8
#define UT_CUSTOM_MOCK_ODBBSDevCopyText

static tDoorDrop r;
static BOOL input_utf8;
static unsigned conversions;
BOOL ODCALL utm_od_set_user_8bit(BOOL b) { UT_ASSERT(b); return TRUE; }
void ODCALL utm_od_set_input_utf8(BOOL b) { input_utf8 = b; }
void utm_ODBBSDevCopyText(char *d, size_t n, const char *s)
{
   UT_ASSERT(utm_strlen(s) < n);
   utm_strcpy(d, s);
}
size_t ODCALL utm_od_cp437_to_utf8(char *d, size_t n, const char *s)
{
   ++conversions;
   utm_ODBBSDevCopyText(d, n, s);
   return utm_strlen(s);
}

static void apply(void)
{
   utm_strcpy(r.value[Comm], "local");
   utm_strcpy(r.value[Sysop], "Operator");
   r.number[Number] = 65536UL;
   r.number[Idle] = 32768UL;
   utt_ODDropApply(&r);
   UT_ASSERT(od_control.od_force_local && od_control.od_page_pausing);
   UT_ASSERT(utm_strcmp(od_control.user_name, "Operator") == 0);
   UT_ASSERT(od_control.user_num == 0 && wDoorDropIdle == 0);
   UT_ASSERT(!bDoorDropMute && !bLauncherDeadlineSet && !od_control.user_ansi);
   UT_ASSERT_EQ_UINT(5, conversions);

   utm_strcpy(r.value[Comm], "socket");
   utm_strcpy(r.value[Charset], "UTF-8");
   utm_strcpy(r.value[Alias], "Alias");
   utm_strcpy(r.value[Terminal], "ansi");
   r.method = kComMethodSocket;
   r.seen[Alias] = r.seen[TimeLeft] = TRUE;
   r.number[TimeLeft] = 61;
   r.number[Number] = 77;
   r.number[Idle] = 90;
   r.number[Level] = 88;
   r.number[Port] = 1;
   r.number[FileUTF8] = 2;
   utt_ODDropApply(&r);
   UT_ASSERT(utm_strcmp(od_control.user_name, "Alias") == 0);
   UT_ASSERT(od_control.user_ansi && !od_control.user_rip);
   UT_ASSERT(od_control.user_num == 77 && od_control.user_security == 88);
   UT_ASSERT(od_control.od_use_socket && bLauncherOpenHandleSet && input_utf8);
   UT_ASSERT(wDoorDropIdle == 90 && bLauncherDeadlineSet && dwTimeLeft == 61);
   UT_ASSERT_EQ_UINT(5, conversions);

   utm_strcpy(r.value[RealName], "First Last");
   utm_strcpy(r.value[Rip], "unknown");
   r.seen[RealName] = r.seen[Pause] = r.seen[Sound] = r.seen[Display] = TRUE;
   r.number[Rate] = 38400UL;
   r.method = kComMethodTelnetSocket;
   utt_ODDropApply(&r);
   UT_ASSERT(utm_strcmp(od_control.user_name, "First Last") == 0);
   UT_ASSERT(utm_strcmp(od_control.user_handle, "Alias") == 0);
   UT_ASSERT(od_control.user_rip && bDoorDropMute && od_control.od_silent_mode);
   UT_ASSERT(!od_control.od_page_pausing);

   utm_strcpy(r.value[Comm], "serial");
   utm_strcpy(r.value[Terminal], "avatar");
   r.method = kComMethodWin32;
   r.number[Pause] = r.number[Sound] = r.number[Display] = 2;
   od_control.od_silent_mode = FALSE;
   utt_ODDropApply(&r);
   UT_ASSERT(od_control.user_ansi && od_control.user_avatar && !od_control.user_rip);
   UT_ASSERT(!bDoorDropMute && !od_control.od_silent_mode);
   UT_ASSERT(bLauncherOpenHandleSet && od_control.od_page_pausing);
}
static const UTTestCase ut_cases[] = {{"map session", apply}};
