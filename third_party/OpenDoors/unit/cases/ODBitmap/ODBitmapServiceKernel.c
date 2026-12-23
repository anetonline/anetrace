#define UT_CUSTOM_MOCK_ODTimerElapsed
#define UT_CUSTOM_MOCK_od_kernel

static BOOL ut_elapsed;
static unsigned ut_calls;
static unsigned ut_action;

BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT_EQ_PTR(&RunKernelTimer, timer);
   return ut_elapsed;
}

ODAPIDEF void ODCALL utm_od_kernel(void)
{
   ++ut_calls;
   ut_elapsed = FALSE;
   if(ut_action == 1) bODInitialized = FALSE;
   if(ut_action == 2) eODLifecycleState = kODLifecycleExitPending;
   if(ut_action == 3) LocalBitmap.console = NULL;
   if(ut_action == 4) LocalBitmap.close_requested = TRUE;
}

static void reset_service(void)
{
   bODInitialized = TRUE;
   eODLifecycleState = kODLifecycleActive;
   LocalBitmap.console = (st_console_t *)1;
   LocalBitmap.close_requested = FALSE;
   ut_calls = 0;
   ut_elapsed = FALSE;
}

static void services_due_or_idle_sessions(void)
{
   reset_service();
   ut_action = 0;
   UT_ASSERT(utt_ODBitmapServiceKernel(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_calls);
   ut_elapsed = TRUE;
   UT_ASSERT(utt_ODBitmapServiceKernel(FALSE));
   UT_ASSERT(utt_ODBitmapServiceKernel(FALSE));
   UT_ASSERT_EQ_UINT(1, ut_calls);
   UT_ASSERT(utt_ODBitmapServiceKernel(TRUE));
   UT_ASSERT_EQ_UINT(2, ut_calls);
}

static void rejects_session_or_bitmap_loss_during_callbacks(void)
{
   for(ut_action = 1; ut_action <= 4; ++ut_action)
   {
      reset_service();
      ut_elapsed = TRUE;
      UT_ASSERT(!utt_ODBitmapServiceKernel(FALSE));
      UT_ASSERT_EQ_UINT(1, ut_calls);
   }
}

static const UTTestCase ut_cases[] = {
   {"elapsed and idle service", services_due_or_idle_sessions},
   {"callback shutdown", rejects_session_or_bitmap_loss_during_callbacks}
};
