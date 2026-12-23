#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
static unsigned entries, exits;
static tPortInfo port;
void utm_ODSyncAPIEntry(void) { ++entries; }
void utm_ODSyncAPIExit(void) { ++exits; }

static void checks_state_and_arguments(void)
{
   BOOL rx = TRUE, tx = TRUE, reported = TRUE;
   eODLifecycleState = kODLifecycleTerminal;
   entries = exits = 0;
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, &tx, &reported));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   eODLifecycleState = kODLifecycleActive;
   UT_ASSERT(!utt_od_get_telnet_binary(NULL, &tx, &reported));
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, NULL, &reported));
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, &tx, NULL));
   UT_ASSERT_EQ_INT(ERR_PARAMETER, od_control.od_error);
   hSerialPort = NULL;
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, &tx, &reported));
   hSerialPort = ODPTR2HANDLE(&port, tPortInfo);
   port.bIsOpen = FALSE;
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, &tx, &reported));
   port.bIsOpen = TRUE;
   port.bTelnetSocket = FALSE;
   UT_ASSERT(!utt_od_get_telnet_binary(&rx, &tx, &reported));
   UT_ASSERT_EQ_INT(ERR_UNSUPPORTED, od_control.od_error);
   UT_ASSERT(rx && tx && reported);
   UT_ASSERT_EQ_UINT(3, entries);
   UT_ASSERT_EQ_UINT(entries, exits);
}

static void reports_effective_mode(void)
{
   int mode;
   BOOL rx, tx, reported;
   entries = exits = 0;
   eODLifecycleState = kODLifecycleActive;
   hSerialPort = ODPTR2HANDLE(&port, tPortInfo);
   port.bIsOpen = port.bTelnetSocket = TRUE;
   for(mode = 0; mode <= 3; ++mode)
   {
      port.btTelnetBinary = (BYTE)mode;
      port.TelnetStatus = kStatusAwaitIs;
      UT_ASSERT(utt_od_get_telnet_binary(&rx, &tx, &reported));
      UT_ASSERT_EQ_INT(mode & 1, rx);
      UT_ASSERT_EQ_INT((mode & 2) != 0, tx);
      UT_ASSERT(!reported);
      port.TelnetStatus = kStatusReported;
      UT_ASSERT(utt_od_get_telnet_binary(&rx, &tx, &reported));
      UT_ASSERT(reported);
   }
   UT_ASSERT_EQ_UINT(8, entries);
   UT_ASSERT_EQ_UINT(entries, exits);
}
static const UTTestCase ut_cases[] = {
   {"state and arguments", checks_state_and_arguments},
   {"effective mode", reports_effective_mode}
};
