#define UT_CUSTOM_MOCK_od_init
#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
#define UT_CUSTOM_MOCK_ODInQueueResetLastActivity

static unsigned init_calls, depth, resets;
static BOOL init_ok;

void ODCALL utm_od_init(void)
{
   ut_mock_called(1);
   ++init_calls;
   bODInitialized = init_ok;
   if(init_ok) eODLifecycleState = kODLifecycleActive;
}

void utm_ODSyncAPIEntry(void)
{
   ut_mock_called(2);
   ++depth;
}

void utm_ODSyncAPIExit(void)
{
   ut_mock_called(3);
   UT_ASSERT_EQ_UINT(1, depth);
   --depth;
}

void utm_ODInQueueResetLastActivity(tODInQueueHandle queue)
{
   ut_mock_called(4);
   UT_ASSERT_EQ_UINT(1, depth);
   UT_ASSERT_EQ_PTR(hODInputQueue, queue);
   UT_ASSERT_NOT_NULL(queue);
   ++resets;
}

static void setup_reset(void)
{
   init_calls = depth = resets = 0;
   init_ok = bODInitialized = TRUE;
   eODLifecycleState = kODLifecycleActive;
   hODInputQueue = (tODInQueueHandle)1;
   od_control.od_inactivity = 45;
   od_control.od_inactive_warning = 12;
   od_control.user_timelimit = 17;
   od_control.od_disable_inactivity = TRUE;
   bWarnedAboutInactivity = TRUE;
   nLastInactivitySetting = 0;
}

static void resets_without_changing_policy(void)
{
   setup_reset();
   UT_ASSERT(utt_od_reset_inactivity());
   UT_ASSERT_EQ_UINT(1, resets);
   UT_ASSERT_EQ_UINT(0, depth);
   UT_ASSERT_EQ_UINT(0, init_calls);
   UT_ASSERT(!bWarnedAboutInactivity);
   UT_ASSERT_EQ_INT(45, nLastInactivitySetting);
   UT_ASSERT(od_control.od_disable_inactivity);
   UT_ASSERT_EQ_INT(45, od_control.od_inactivity);
   UT_ASSERT_EQ_INT(12, od_control.od_inactive_warning);
   UT_ASSERT_EQ_INT(17, od_control.user_timelimit);

   od_control.od_disable_inactivity = FALSE;
   UT_ASSERT(utt_od_reset_inactivity());
   UT_ASSERT_EQ_UINT(2, resets);
   UT_ASSERT(!od_control.od_disable_inactivity);
}

static void initializes_on_first_call(void)
{
   setup_reset();
   bODInitialized = FALSE;
   eODLifecycleState = kODLifecycleNeverStarted;
   UT_ASSERT(utt_od_reset_inactivity());
   UT_ASSERT_EQ_UINT(1, init_calls);
   UT_ASSERT_EQ_UINT(1, resets);
}

static void rejects_unavailable_sessions(void)
{
   setup_reset();
   bODInitialized = init_ok = FALSE;
   eODLifecycleState = kODLifecycleNeverStarted;
   UT_ASSERT(!utt_od_reset_inactivity());
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   bODInitialized = TRUE;
   eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT(!utt_od_reset_inactivity());
   eODLifecycleState = kODLifecycleInitializing;
   UT_ASSERT(!utt_od_reset_inactivity());
   eODLifecycleState = kODLifecycleActive;
   hODInputQueue = NULL;
   UT_ASSERT(!utt_od_reset_inactivity());
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_UINT(0, depth);
   UT_ASSERT_EQ_UINT(0, resets);
   UT_ASSERT(bWarnedAboutInactivity);
}

static const UTTestCase ut_cases[] = {
   {"reset and policy", resets_without_changing_policy},
   {"automatic initialization", initializes_on_first_call},
   {"session guards", rejects_unavailable_sessions}
};
