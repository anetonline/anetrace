#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
#define UT_CUSTOM_MOCK_od_get_key
#define UT_CUSTOM_MOCK_od_init
#define UT_CUSTOM_MOCK_tolower

static char ut_keys[4];
static unsigned ut_key_count;
static unsigned ut_key_index;
static unsigned ut_shutdown_key;
static unsigned ut_pending_key;
static unsigned ut_init_calls;
static unsigned ut_entries;
static unsigned ut_exits;
static BOOL ut_init_succeeds;

void ODCALL utm_od_init(void)
{
   ++ut_init_calls;
   if(ut_init_succeeds) bODInitialized = TRUE;
}

void utm_ODSyncAPIEntry(void) { ++ut_entries; }
void utm_ODSyncAPIExit(void) { ++ut_exits; }

char ODCALL utm_od_get_key(BOOL wait)
{
   UT_ASSERT_EQ_INT(TRUE, wait);
   UT_ASSERT(ut_key_index < ut_key_count);
   if(ut_key_index >= ut_key_count)
   {
      bODInitialized = FALSE;
      return 0;
   }
   ++ut_key_index;
   if(ut_key_index == ut_shutdown_key) bODInitialized = FALSE;
   if(ut_key_index == ut_pending_key) eODLifecycleState = kODLifecycleExitPending;
   return ut_keys[ut_key_index - 1];
}

int utm_tolower(int value)
{
   UT_ASSERT_EQ_INT((int)(unsigned char)value, value);
   if(value >= 'A' && value <= 'Z') return value - 'A' + 'a';
   return value;
}

static void reset_answer(void)
{
   bODInitialized = TRUE;
   ut_key_count = 0;
   ut_key_index = 0;
   ut_shutdown_key = 0;
   ut_pending_key = 0;
   eODLifecycleState = kODLifecycleActive;
   ut_init_calls = 0;
   ut_entries = 0;
   ut_exits = 0;
   ut_init_succeeds = TRUE;
}

static void terminal_session_is_rejected(void)
{
   reset_answer(); bODInitialized = FALSE; ut_init_succeeds = FALSE;
   UT_ASSERT_EQ_INT(0, utt_od_get_answer("nY"));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_UINT(0, ut_entries);
}

static void rejects_unreachable_choices_without_reading(void)
{
   static const char *choices[] = {NULL, "", "\n", "\n\n"};
   unsigned i;

   for(i = 0; i < sizeof(choices) / sizeof(choices[0]); ++i)
   {
      reset_answer();
      od_control.od_error = ERR_NONE;
      UT_ASSERT_EQ_INT(0, utt_od_get_answer(choices[i]));
      UT_ASSERT_EQ_INT(ERR_PARAMETER, od_control.od_error);
      UT_ASSERT_EQ_UINT(0, ut_key_index);
      UT_ASSERT_EQ_UINT(1, ut_entries);
      UT_ASSERT_EQ_UINT(1, ut_exits);
   }
}

static void accepts_enter_and_ignores_lf_in_mixed_choices(void)
{
   reset_answer();
   ut_keys[0] = '\r';
   ut_keys[1] = 'y';
   ut_key_count = 2;
   UT_ASSERT_EQ_INT('\r', utt_od_get_answer("\r"));
   UT_ASSERT_EQ_INT('Y', utt_od_get_answer("\nY\r"));
}

static void ignores_invalid_keys_and_returns_the_option_spelling(void)
{
   reset_answer();
   bODInitialized = FALSE;
   ut_keys[0] = 'x';
   ut_keys[1] = 'y';
   ut_key_count = 2;
   UT_ASSERT_EQ_INT('Y', utt_od_get_answer("nY"));
   UT_ASSERT_EQ_UINT(1, ut_init_calls);
   UT_ASSERT_EQ_UINT(1, ut_entries);
   UT_ASSERT_EQ_UINT(1, ut_exits);
   UT_ASSERT_EQ_UINT(2, ut_key_index);
}

static void returns_nul_if_the_session_ends_while_waiting(void)
{
   reset_answer();
   ut_keys[0] = 'n';
   ut_key_count = 1;
   ut_shutdown_key = 1;
   UT_ASSERT_EQ_INT('\0', utt_od_get_answer("nY"));
   UT_ASSERT_EQ_UINT(1, ut_entries);
   UT_ASSERT_EQ_UINT(1, ut_exits);
}

static void matches_high_bit_options_without_invalid_ctype_input(void)
{
   char options[] = {(char)0x80, 'Y', '\0'};
   reset_answer();
   ut_keys[0] = (char)0x80;
   ut_key_count = 1;
   UT_ASSERT_EQ_UINT(0x80, (unsigned char)utt_od_get_answer(options));
   UT_ASSERT_EQ_UINT(1, ut_key_index);
}

static void stops_on_pending_exit_even_while_initialized(void)
{
   reset_answer();
   ut_keys[0] = '\0';
   ut_keys[1] = 'y';
   ut_key_count = 2;
   ut_pending_key = 1;
   UT_ASSERT_EQ_INT(0, utt_od_get_answer("YN"));
   UT_ASSERT_EQ_UINT(1, ut_exits);
   UT_ASSERT_EQ_UINT(1, ut_key_index);

   reset_answer();
   ut_key_count = 2;
   UT_ASSERT_EQ_INT('Y', utt_od_get_answer("YN"));
}

#ifdef ODPLAT_NIX
#define UT_CUSTOM_MOCK_ODInputExhausted
static BOOL ut_exhausted;
BOOL utm_ODInputExhausted(void) { return ut_exhausted; }
static void stops_on_stream_eof(void)
{
   reset_answer();
   ut_keys[0] = 0;
   ut_keys[1] = 'Y';
   ut_key_count = 2;
   ut_exhausted = TRUE;
   UT_ASSERT_EQ_INT(0, utt_od_get_answer("YN"));
   UT_ASSERT_EQ_UINT(1, ut_key_index);
   ut_exhausted = FALSE;
}
#endif

static const UTTestCase ut_cases[] = {
#ifdef ODPLAT_NIX
   {"stream EOF", stops_on_stream_eof},
#endif
   {"unreachable choices", rejects_unreachable_choices_without_reading},
   {"enter and mixed choices", accepts_enter_and_ignores_lf_in_mixed_choices},
   {"pending exit", stops_on_pending_exit_even_while_initialized},
   {"matching answer", ignores_invalid_keys_and_returns_the_option_spelling},
   {"high-bit answer", matches_high_bit_options_without_invalid_ctype_input},
   {"session shutdown", returns_nul_if_the_session_ends_while_waiting},
   {"terminal session", terminal_session_is_rejected}
};
