#include "../output_mock.h"
#define UT_CUSTOM_MOCK_ODGetInputCore
#define UT_CUSTOM_MOCK_ODDecodeUTF8
#define UT_CUSTOM_MOCK_od_cp437_to_unicode
#define UT_CUSTOM_MOCK_od_unicode_to_cp437
#define UT_CUSTOM_MOCK_ODTimerStart
#define UT_CUSTOM_MOCK_ODTimerLeft
#define UT_CUSTOM_MOCK_ODGetInputDeadlineSlice

static tODInputEvent ut_data[8], ut_event;

static unsigned ut_pos, ut_end;
static tODMilliSec ut_remaining;
static BOOL ut_expire_during_read;
static WORD ut_seen_flags;
static BOOL ut_seen_literal;

BOOL utm_ODGetInputCore(tODInputEvent *e, tODMilliSec wait, WORD flags,
   const tODInputDeadline *deadline, BOOL literal)
{
   if(ut_expire_during_read) ut_remaining = 0;
   ut_seen_flags = flags;
   ut_seen_literal = literal;
   UT_ASSERT(wait <= 50 || wait == OD_NO_TIMEOUT);
   if(ut_end == 65)
   {
      ++ut_pos;
      e->chKeyPress = (char)0xa9;
      e->EventType = EVENT_CHARACTER;
      e->bFromRemote = TRUE;
      return TRUE;
   }
   if(ut_pos == ut_end) return FALSE;
   *e = ut_data[ut_pos++];
   return TRUE;
}
int utm_ODDecodeUTF8(const BYTE *s, unsigned n, DWORD *value)
{
   if(*s < 128) { *value = *s; return 1; }
   if(*s == 0xa9) return -1;
   if(n == 1) return 0;
   if(s[1] != 0xa9) return -1;
   *value = s[0] == 0xc3 ? 0xe9 : 0x100;
   return 2;
}
DWORD ODCALL utm_od_cp437_to_unicode(BYTE ch)
{
   return ch == 0x82 ? 0xe9 : ch;
}
int ODCALL utm_od_unicode_to_cp437(DWORD ch)
{
   if(ch < 128) return (int)ch;
   return ch == 0xe9 ? 0x82 : -1;
}
void utm_ODTimerStart(tODTimer *timer, tODMilliSec duration)
{
   UT_ASSERT_EQ_UINT(50, duration);
}
tODMilliSec utm_ODTimerLeft(tODTimer *timer) { return ut_remaining; }
tODMilliSec utm_ODGetInputDeadlineSlice(const tODInputDeadline *deadline)
{
   UT_ASSERT_NOT_NULL(deadline);
   return ut_remaining;
}

static void ut_setup(void)
{
   bInputUTF8 = TRUE;
   nUTF8 = 0;
   ut_pos = ut_end = 0;
   ut_expire_during_read = FALSE;
   ut_remaining = 30;
}
static void ut_add(BYTE ch, BOOL remote)
{
   ut_data[ut_end].bFromRemote = remote;
   ut_data[ut_end].EventType = EVENT_CHARACTER;
   ut_data[ut_end++].chKeyPress = (char)ch;
}
#define READ(e,t,f) utt_ODReadInput(e,t,f,NULL,FALSE)
static void modes(void)
{
   ut_setup();
   UT_ASSERT(!READ(NULL,0,0));
   UT_ASSERT_EQ_INT(ERR_PARAMETER, od_control.od_error);
   ut_add(0xc3, TRUE); ut_add(0xa9, TRUE);
   UT_ASSERT(utt_ODReadInput(&ut_event,50,GETIN_RAW,NULL,TRUE));
   UT_ASSERT_EQ_UINT(0x82,(BYTE)ut_event.chKeyPress);
   UT_BUDGET(50);
   UT_ASSERT(ut_seen_literal);
   ut_add(0xc3, TRUE); ut_add(0xa9, TRUE);
   UT_ASSERT(READ(&ut_event,OD_NO_TIMEOUT,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xe9 && ut_event.bFromRemote);
   ut_add(0xc3, TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_RAW));
   UT_ASSERT_EQ_UINT(0xc3,(BYTE)ut_event.chKeyPress);
   UT_ASSERT_EQ_UINT(0,ut_event.btFlags);
   ut_add(0x82, FALSE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xe9 && !ut_event.bFromRemote);
   ut_add(0x82, TRUE);
   ut_data[ut_end-1].EventType = EVENT_EXTENDED_KEY;
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0x82 && ut_event.EventType == EVENT_EXTENDED_KEY);
   bInputUTF8 = FALSE;
   ut_add(0x82, TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE | GETIN_RAWCTRL));
   UT_ASSERT(ut_event.dwCodePoint == 0xe9);
   UT_ASSERT_EQ_UINT(GETIN_UNICODE | GETIN_RAWCTRL,ut_seen_flags);
}
static void encoded_bytes_with_key_translation(void)
{
   ut_setup();
   ut_add(0xc3, TRUE);
   ut_add(0xa9, TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UTF8 | GETIN_RAWCTRL));
   UT_ASSERT_EQ_UINT(0xc3,(BYTE)ut_event.chKeyPress);
   UT_ASSERT_EQ_UINT(0,ut_event.btFlags);
   UT_ASSERT_EQ_UINT(1,ut_pos);
   UT_ASSERT_EQ_UINT(GETIN_UTF8 | GETIN_RAWCTRL, ut_seen_flags);
}
static void unicode_keeps_unmapped_character(void)
{
   ut_setup();
   ut_add(0xc4, TRUE);
   ut_add(0xa9, TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT_EQ_INT(0,ut_event.chKeyPress);
   UT_ASSERT(ut_event.dwCodePoint == 0x100);
}
static void fragments(void)
{
   ut_setup();
   ut_add(0xc3, TRUE);
   UT_ASSERT(!READ(&ut_event,0,0));
   UT_ASSERT(READ(&ut_event,0,GETIN_RAW));
   UT_ASSERT_EQ_UINT(0xc3,(BYTE)ut_event.chKeyPress);
   UT_ASSERT_EQ_UINT(0,ut_event.btFlags);
   ut_add(0xa9,TRUE); ut_add(0xc4,TRUE); ut_add(0xa9,TRUE); ut_add('A',TRUE);
   UT_ASSERT(READ(&ut_event,0,0));
   UT_ASSERT_EQ_INT('A',ut_event.chKeyPress);
   ut_add(0xc3,TRUE); ut_add('b',FALSE); ut_add(0xa9,TRUE);
   UT_ASSERT(READ(&ut_event,0,0));
   UT_ASSERT_EQ_INT('b',ut_event.chKeyPress);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xe9);
}
static void malformed(void)
{
   ut_setup();
   szCurrentSequence[0] = 'B';
   ut_add(0xc3,TRUE); ut_add('A',TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xfffdUL);
   UT_ASSERT_EQ_UINT(OD_INPUT_MALFORMED, ut_event.btFlags);
   UT_ASSERT_EQ_INT('A',szCurrentSequence[0]);
   UT_ASSERT_EQ_INT('B',szCurrentSequence[1]);
   ut_add(0xc3,TRUE); ut_add(0,TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT_EQ_INT(kRemoteDoorwayPrefix,ePendingDoorwayPrefix);
   ut_add(0xa9,TRUE);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xfffdUL);
   UT_ASSERT_EQ_UINT(OD_INPUT_MALFORMED, ut_event.btFlags);
}
static void limits(void)
{
   tODInputDeadline d = {1, 0};
   ut_setup();
   ut_remaining = 0;
   ut_add(0xc3,TRUE);
   UT_ASSERT(!READ(&ut_event,50,0));
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
   UT_ASSERT_EQ_UINT(0, ut_pos);
   ut_remaining = 30;
   ut_expire_during_read = TRUE;
   UT_ASSERT(!READ(&ut_event,50,0));
   UT_ASSERT_EQ_UINT(1, ut_pos);
   ut_expire_during_read = FALSE;
#endif
   UT_ASSERT(!utt_ODReadInput(&ut_event,OD_NO_TIMEOUT,0,&d,FALSE));
   ut_remaining = 1;
   ut_add(0xa9,TRUE);
   UT_ASSERT(utt_ODReadInput(&ut_event,OD_NO_TIMEOUT,0,&d,FALSE));
   UT_ASSERT_EQ_UINT(0x82,(BYTE)ut_event.chKeyPress);
   nUTF8 = 2;
   abUTF8[0] = 0xe2; abUTF8[1] = 0x99;
   bInputUTF8 = FALSE;
   UT_ASSERT(READ(&ut_event,0,0));
   UT_ASSERT_EQ_UINT(0xe2,(BYTE)ut_event.chKeyPress);
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0x99);
   ut_setup();
   nUTF8 = 1;
   abUTF8[0] = 0xa9;
   UT_ASSERT(READ(&ut_event,0,GETIN_UNICODE));
   UT_ASSERT(ut_event.dwCodePoint == 0xfffdUL);
   UT_ASSERT_EQ_UINT(OD_INPUT_MALFORMED, ut_event.btFlags);
   nUTF8 = 1;
   abUTF8[0] = 0xa9;
   ut_end = 65;
   UT_ASSERT(!READ(&ut_event,0,0));
   UT_ASSERT_EQ_UINT(63,ut_pos);
}
static const UTTestCase ut_cases[] = {
   {"UTF-8 bytes",encoded_bytes_with_key_translation},
   {"Unicode flag",unicode_keeps_unmapped_character},
   {"modes",modes},{"fragment",fragments},{"bad",malformed},{"limits",limits}
};
