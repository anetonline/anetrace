#define UT_CUSTOM_MOCK_ODReadInput
#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
#define UT_CUSTOM_MOCK_od_init

static unsigned calls, entries, exits, inits;
static BOOL wait_key, succeed, init_ok;

void ODCALL utm_od_init(void) { ++inits; bODInitialized = init_ok; }
void utm_ODSyncAPIEntry(void) { ++entries; }
void utm_ODSyncAPIExit(void) { ++exits; }

BOOL utm_ODReadInput(tODInputEvent *event,
   tODMilliSec timeout, WORD flags, const tODInputDeadline *deadline,
   BOOL literal)
{
   UT_ASSERT_NULL(deadline);
   UT_ASSERT(literal);
   UT_ASSERT_EQ_UINT(GETIN_RAW, flags);
   UT_ASSERT(timeout == (wait_key ? OD_NO_TIMEOUT : 0));
   ++calls;
   if(!succeed) return FALSE;
   event->EventType = EVENT_CHARACTER;
   event->bFromRemote = !wait_key;
   event->chKeyPress = calls == 1 ? '\n' : (char)0x82;
   return TRUE;
}

static void setup(void)
{
   calls = entries = exits = inits = 0;
   bODInitialized = init_ok = succeed = TRUE;
   wait_key = FALSE;
   eODLifecycleState = kODLifecycleActive;
   od_control.od_last_input = 99;
}
static void utf8_input_returns_one_cp437_byte(void)
{
   setup();
   bODInitialized = FALSE;
   UT_ASSERT_EQ_UINT(0x82, (BYTE)utt_od_get_key(FALSE));
   UT_ASSERT_EQ_UINT(1, inits);
   UT_ASSERT_EQ_UINT(2, calls);
   UT_ASSERT_EQ_UINT(0, od_control.od_last_input);
   UT_ASSERT_EQ_UINT(1, entries);
   UT_ASSERT_EQ_UINT(1, exits);
   setup();
   wait_key = TRUE;
   UT_ASSERT_EQ_UINT(0x82, (BYTE)utt_od_get_key(TRUE));
   UT_ASSERT_EQ_UINT(1, od_control.od_last_input);
}
static void empty_or_failed(void)
{
   setup();
   succeed = FALSE;
   UT_ASSERT_EQ_INT(0, utt_od_get_key(FALSE));
   UT_ASSERT_EQ_UINT(99, od_control.od_last_input);
   wait_key = TRUE;
   UT_ASSERT_EQ_INT(0, utt_od_get_key(TRUE));
   UT_ASSERT_EQ_UINT(2, exits);
}
static void terminal_session_is_rejected(void)
{
   setup();
   bODInitialized = init_ok = FALSE;
   UT_ASSERT_EQ_INT(0, utt_od_get_key(FALSE));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_UINT(0, entries);
   setup();
   eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT_EQ_INT(0, utt_od_get_key(FALSE));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_UINT(0, entries);
}
static const UTTestCase ut_cases[] = {
   {"UTF-8 input", utf8_input_returns_one_cp437_byte},
   {"empty or failed", empty_or_failed},
   {"terminal", terminal_session_is_rejected}
};
