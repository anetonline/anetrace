#define UT_CUSTOM_MOCK_od_init
#define UT_CUSTOM_MOCK_od_kernel
#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit

static unsigned ut_inits, ut_depth, ut_kernels;
static BOOL ut_init_ok;

void ODCALL utm_od_init(void)
{
   ++ut_inits;
   bODInitialized = ut_init_ok;
   if(ut_init_ok) eODLifecycleState = kODLifecycleActive;
}

void utm_ODSyncAPIEntry(void) { ++ut_depth; }
void utm_ODSyncAPIExit(void)
{
   UT_ASSERT_EQ_UINT(1, ut_depth);
   --ut_depth;
}

void ODCALL utm_od_kernel(void)
{
   UT_ASSERT_EQ_UINT(1, ut_depth);
   UT_ASSERT(!bDeferOutput);
   UT_ASSERT(bResumingOutput);
   ++ut_kernels;
}

static void nested_restore_services_pending_work_once(void)
{
   BOOL outer, inner;
   ut_inits = ut_depth = ut_kernels = 0;
   ut_init_ok = TRUE;
   eODLifecycleState = kODLifecycleNeverStarted;
   bODInitialized = FALSE;
   outer = utt_od_enable_unsolicited_output(FALSE);
   UT_ASSERT(outer);
   UT_ASSERT_EQ_UINT(1, ut_inits);
   UT_ASSERT(bDeferOutput);
   inner = utt_od_enable_unsolicited_output(FALSE);
   UT_ASSERT(!inner);
   UT_ASSERT(!utt_od_enable_unsolicited_output(inner));
   UT_ASSERT(bDeferOutput);
   UT_ASSERT_EQ_UINT(0, ut_kernels);
   UT_ASSERT(!utt_od_enable_unsolicited_output(outer));
   UT_ASSERT(!bDeferOutput);
   UT_ASSERT_EQ_UINT(1, ut_kernels);
   UT_ASSERT(!bResumingOutput);
   UT_ASSERT(utt_od_enable_unsolicited_output(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_kernels);
   UT_ASSERT_EQ_UINT(0, ut_depth);
}

static void unavailable_sessions_keep_their_setting(void)
{
   ut_inits = ut_depth = ut_kernels = 0;
   bDeferOutput = TRUE;
   ut_init_ok = bODInitialized = FALSE;
   eODLifecycleState = kODLifecycleNeverStarted;
   UT_ASSERT(!utt_od_enable_unsolicited_output(TRUE));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   bODInitialized = TRUE;
   eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT(!utt_od_enable_unsolicited_output(TRUE));
   UT_ASSERT(bDeferOutput);
   UT_ASSERT_EQ_UINT(0, ut_kernels);
   UT_ASSERT_EQ_UINT(0, ut_depth);
}

static const UTTestCase ut_cases[] = {
   {"nested restoration", nested_restore_services_pending_work_once},
   {"unavailable session", unavailable_sessions_keep_their_setting}
};
