#define UT_CUSTOM_MOCK_ODConsoleShiftStatus
#define UT_CUSTOM_MOCK_PeekConsoleInputA
#define UT_CUSTOM_MOCK_ReadConsoleInputA
#define UT_CUSTOM_MOCK_PeekConsoleInputW
#define UT_CUSTOM_MOCK_ReadConsoleInputW

static INPUT_RECORD ut_records[12];
static unsigned ut_record_count;
static unsigned ut_record_index;
static unsigned ut_wide_peeks, ut_wide_reads;
static BOOL ut_peek_succeeds;
static BOOL ut_read_succeeds;
static BOOL ut_read_is_empty;

BYTE utm_ODConsoleShiftStatus(DWORD state)
{
   UT_ASSERT_EQ_UINT(0x1234, state);
   return(0x42);
}
BOOL WINAPI utm_PeekConsoleInputA(HANDLE handle, PINPUT_RECORD record,
   DWORD length, LPDWORD read_count)
{
   (void)handle; (void)record; UT_ASSERT_EQ_UINT(1, length);
   if(!ut_peek_succeeds) return(FALSE);
   *read_count = ut_record_index < ut_record_count ? 1 : 0;
   return(TRUE);
}
BOOL WINAPI utm_ReadConsoleInputA(HANDLE handle, PINPUT_RECORD record,
   DWORD length, LPDWORD read_count)
{
   (void)handle; UT_ASSERT_EQ_UINT(1, length);
   if(!ut_read_succeeds) return(FALSE);
   if(ut_read_is_empty) { *read_count = 0; return(TRUE); }
   if(ut_record_index >= ut_record_count) { *read_count = 0; return(TRUE); }
   *record = ut_records[ut_record_index++]; *read_count = 1; return(TRUE);
}

BOOL WINAPI utm_PeekConsoleInputW(HANDLE handle, PINPUT_RECORD record,
   DWORD length, LPDWORD read_count)
{
   ++ut_wide_peeks;
   return utm_PeekConsoleInputA(handle, record, length, read_count);
}
BOOL WINAPI utm_ReadConsoleInputW(HANDLE handle, PINPUT_RECORD record,
   DWORD length, LPDWORD read_count)
{
   ++ut_wide_reads;
   return utm_ReadConsoleInputA(handle, record, length, read_count);
}

static void reset_fixture(void)
{
   memset(ut_records, 0, sizeof(ut_records));
   ut_record_count = ut_record_index = 0;
   ut_wide_peeks = ut_wide_reads = 0;
   bLegacyConsole = FALSE;
   ut_peek_succeeds = ut_read_succeeds = TRUE;
   ut_read_is_empty = FALSE;
   bConsoleActive = TRUE; hConsoleInput = (HANDLE)(UINT_PTR)1;
   wRepeatCount = 0;
}

static void converts_unicode_keys_to_cp437(void)
{
   static const WCHAR input[] = {
      0x00e9, 0x2502, 0x263a, 0x2302, 0x2603, 13, 0, 0x00a0, 0xfffd, 0xd83d
   };
   static const BYTE expected[] = {0x82, 0xb3, 1, 0x7f, '?', 13, 0, 0xff, '?', '?'};
   WORD key;
   BYTE shift;
   unsigned i;

   reset_fixture();
   for(i = 0; i < sizeof(expected); ++i)
   {
      KEY_EVENT_RECORD *event = &ut_records[i].Event.KeyEvent;
      ut_records[i].EventType = KEY_EVENT;
      event->bKeyDown = TRUE;
      event->wVirtualScanCode = 0x1e;
      event->dwControlKeyState = 0x1234;
      event->uChar.UnicodeChar = input[i];
      ++ut_record_count;
      UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
      UT_ASSERT_EQ_UINT(0x1e00 | expected[i], key);
      UT_ASSERT_EQ_UINT(0x42, shift);
   }
   UT_ASSERT_EQ_UINT(sizeof(expected), ut_wide_peeks);
   UT_ASSERT_EQ_UINT(sizeof(expected), ut_wide_reads);
   ut_records[i] = ut_records[i - 1];
   ut_records[i].Event.KeyEvent.uChar.UnicodeChar = 0xde00;
   ++ut_record_count;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
}

static void reads_legacy_console_bytes(void)
{
   WORD key;
   BYTE shift;
   KEY_EVENT_RECORD *event;
   reset_fixture();
   bLegacyConsole = TRUE;
   ut_record_count = 1;
   ut_records[0].EventType = KEY_EVENT;
   event = &ut_records[0].Event.KeyEvent;
   event->bKeyDown = TRUE;
   event->uChar.AsciiChar = (CHAR)0x82;
   event->wVirtualScanCode = 0x12;
   event->dwControlKeyState = 0x1234;
   UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
   UT_ASSERT_EQ_UINT(0x1282, key);
   UT_ASSERT_EQ_UINT(0, ut_wide_peeks);
   UT_ASSERT_EQ_UINT(0, ut_wide_reads);
}

static void rejects_invalid_or_empty_input(void)
{
   WORD key; BYTE shift;
   reset_fixture(); bConsoleActive = FALSE;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   reset_fixture(); UT_ASSERT(!utt_ODConsoleReadKey(NULL, &shift));
   reset_fixture(); UT_ASSERT(!utt_ODConsoleReadKey(&key, NULL));
   reset_fixture(); ut_peek_succeeds = FALSE;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   reset_fixture(); UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
}

static void returns_saved_key_repetitions(void)
{
   WORD key; BYTE shift;
   reset_fixture(); wRepeatedKey = 0x1e41; btRepeatedShiftStatus = 2;
   wRepeatCount = 2;
   UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
   UT_ASSERT_EQ_UINT(0x1e41, key); UT_ASSERT_EQ_UINT(2, shift);
   UT_ASSERT_EQ_UINT(1, wRepeatCount);
}

static void skips_non_keys_keyups_and_modifiers(void)
{
   static const WORD modifiers[] = {
      VK_SHIFT, VK_CONTROL, VK_MENU, VK_CAPITAL, VK_NUMLOCK, VK_SCROLL
   };
   WORD key; BYTE shift; unsigned index;
   reset_fixture();
   ut_records[0].EventType = WINDOW_BUFFER_SIZE_EVENT;
   ut_records[1].EventType = KEY_EVENT;
   ut_records[1].Event.KeyEvent.bKeyDown = FALSE;
   for(index = 0; index < sizeof(modifiers) / sizeof(modifiers[0]); ++index)
   {
      ut_records[index + 2].EventType = KEY_EVENT;
      ut_records[index + 2].Event.KeyEvent.bKeyDown = TRUE;
      ut_records[index + 2].Event.KeyEvent.wVirtualKeyCode = modifiers[index];
   }
   ut_records[8].EventType = KEY_EVENT;
   ut_records[8].Event.KeyEvent.bKeyDown = TRUE;
   ut_records[8].Event.KeyEvent.wVirtualKeyCode = 'A';
   ut_records[8].Event.KeyEvent.wVirtualScanCode = 0x1e;
   ut_records[8].Event.KeyEvent.uChar.AsciiChar = 'A';
   ut_records[8].Event.KeyEvent.dwControlKeyState = 0x1234;
   ut_records[8].Event.KeyEvent.wRepeatCount = 3;
   ut_record_count = 9;
   UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
   UT_ASSERT_EQ_UINT(0x1e41, key); UT_ASSERT_EQ_UINT(0x42, shift);
   UT_ASSERT_EQ_UINT(2, wRepeatCount);
}

static void handles_read_failure_and_zero_repeat(void)
{
   WORD key; BYTE shift;
   reset_fixture(); ut_record_count = 1; ut_read_succeeds = FALSE;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   reset_fixture(); ut_record_count = 1; ut_read_is_empty = TRUE;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   reset_fixture(); ut_record_count = 1;
   ut_records[0].EventType = KEY_EVENT;
   ut_records[0].Event.KeyEvent.bKeyDown = TRUE;
   ut_records[0].Event.KeyEvent.wVirtualKeyCode = 'B';
   ut_records[0].Event.KeyEvent.wVirtualScanCode = 0x30;
   ut_records[0].Event.KeyEvent.uChar.AsciiChar = 'B';
   ut_records[0].Event.KeyEvent.dwControlKeyState = 0x1234;
   ut_records[0].Event.KeyEvent.wRepeatCount = 0;
   UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
   UT_ASSERT_EQ_UINT(0, wRepeatCount);
}

#ifdef OD_WINDOWS_LOCAL_DISPLAY

#define UT_CUSTOM_MOCK_ODDisplayConsoleReadKey
static int ut_window_result;
int utm_ODDisplayConsoleReadKey(tODDisplayConsole *console, unsigned short *key,
   unsigned char *shift)
{
   UT_ASSERT_EQ_PTR(pWindowConsole, console);
   *key = OD_KEY_F12 << 8;
   *shift = 2;
   return(ut_window_result);
}

static void distinguishes_gdi_keys_idle_and_close(void)
{
   WORD key;
   BYTE shift;

   pWindowConsole = (tODDisplayConsole *)1;
   UT_ASSERT(!utt_ODConsoleReadKey(NULL, &shift));
   UT_ASSERT(!utt_ODConsoleReadKey(&key, NULL));
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   ut_window_result = 1;
   UT_ASSERT(utt_ODConsoleReadKey(&key, &shift));
   UT_ASSERT_EQ_UINT(OD_KEY_F12 << 8, key);
   UT_ASSERT_EQ_UINT(2, shift);
   od_control.od_disable = DIS_SYSOP_KEYS;
   UT_ASSERT_EQ_INT(0, utt_ODConsoleReadKey(&key, &shift));
   ut_window_result = -1;
   UT_ASSERT_EQ_INT(-1, utt_ODConsoleReadKey(&key, &shift));
   od_control.od_disable = 0;
   UT_ASSERT_EQ_INT(-1, utt_ODConsoleReadKey(&key, &shift));
   pWindowConsole = NULL;
}
#endif

static void leaves_suppressed_native_input_unread(void)
{
   WORD key;
   BYTE shift;
   reset_fixture();
   wRepeatCount = 1;
   od_control.od_disable = DIS_SYSOP_KEYS;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   od_control.od_disable = 0;
   od_control.od_silent_mode = TRUE;
   UT_ASSERT(!utt_ODConsoleReadKey(&key, &shift));
   od_control.od_silent_mode = FALSE;
   UT_ASSERT_EQ_UINT(1, wRepeatCount);
}

static const UTTestCase ut_cases[] = {
   {"suppressed native input", leaves_suppressed_native_input_unread},
#ifdef OD_WINDOWS_LOCAL_DISPLAY
   {"GDI keyboard and close", distinguishes_gdi_keys_idle_and_close},
#endif

   {"Win9x keys", reads_legacy_console_bytes},
   {"Unicode keys", converts_unicode_keys_to_cp437},
   {"invalid and empty", rejects_invalid_or_empty_input},
   {"repeat", returns_saved_key_repetitions},
   {"event filtering", skips_non_keys_keyups_and_modifiers},
   {"read and repeat edge", handles_read_failure_and_zero_repeat}
};
