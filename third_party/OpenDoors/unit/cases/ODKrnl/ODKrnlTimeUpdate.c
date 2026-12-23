#include <stdarg.h>

#define UT_CUSTOM_MOCK_time
#define UT_CUSTOM_MOCK_ODInQueueGetLastActivity
#define UT_CUSTOM_MOCK_ODInQueueResetLastActivity
#define UT_CUSTOM_MOCK_ODKrnlDeliverTimeMessage
#define UT_CUSTOM_MOCK_sprintf

static time_t ut_times[8];
static unsigned ut_time_index;
static unsigned ut_time_count;
static time_t ut_last_activity;
static unsigned ut_reset_calls;
static unsigned ut_delivery_calls;
static BOOL ut_delivery_result;
static BOOL ut_reset_during_warning;
static BYTE ut_delivery_reason;
static BOOL ut_delivery_allows_callbacks;
static char ut_delivery_text[80];

time_t utm_time(time_t *result)
{
   time_t value;
   UT_ASSERT(ut_time_index < ut_time_count);
   value = ut_times[ut_time_index++];
   if(result != NULL)
      *result = value;
   return(value);
}
time_t utm_ODInQueueGetLastActivity(tODInQueueHandle queue)
{
   UT_ASSERT(queue == hODInputQueue);
   return(ut_last_activity);
}
void utm_ODInQueueResetLastActivity(tODInQueueHandle queue)
{
   ++ut_reset_calls;
   UT_ASSERT(queue == hODInputQueue);
}
BOOL utm_ODKrnlDeliverTimeMessage(char *message, BYTE reason,
   BOOL allow_callbacks)
{
   ++ut_delivery_calls;
   strncpy(ut_delivery_text, message, sizeof(ut_delivery_text) - 1);
   ut_delivery_text[sizeof(ut_delivery_text) - 1] = '\0';
   ut_delivery_reason = reason;
   ut_delivery_allows_callbacks = allow_callbacks;
   if(ut_reset_during_warning)
   {
      /* Model a door resetting the timer from its warning callback. */
      ut_last_activity = ut_times[0];
      bWarnedAboutInactivity = FALSE;
   }
   return(ut_delivery_result);
}
int utm_sprintf(char *buffer, const char *format, ...)
{
   va_list arguments;
   int minutes;
   va_start(arguments, format);
   minutes = va_arg(arguments, int);
   va_end(arguments);
   UT_ASSERT(strcmp("%d minutes", format) == 0);
   UT_ASSERT(minutes >= 1 && minutes <= 3);
   strcpy(buffer, "0 minutes");
   buffer[0] = (char)('0' + minutes);
   return(9);
}

static void reset_time_update(void)
{
   bLauncherSession = bLauncherDeadlineSet = FALSE;
   memset(&od_control, 0, sizeof(od_control));
   hODInputQueue = (tODInQueueHandle)1;
   ut_times[0] = 100;
   ut_time_index = 0;
   ut_time_count = 1;
   ut_last_activity = 100;
   ut_reset_calls = 0;
   ut_delivery_calls = 0;
   ut_delivery_result = FALSE;
   ut_reset_during_warning = FALSE;
   ut_delivery_reason = 0;
   ut_delivery_allows_callbacks = FALSE;
   ut_delivery_text[0] = '\0';
   nLastInactivitySetting = 0;
   bWarnedAboutInactivity = FALSE;
   nNextTimeDeductTime = 200;
   bForceStatusUpdate = FALSE;
   bODInitialized = TRUE;
   od_control.user_timelimit = 10;
   od_control.od_inactivity_timeout = (char *)"inactive";
   od_control.od_inactivity_warning = (char *)"warning";
   od_control.od_time_warning = (char *)"%d minutes";
   od_control.od_no_time = (char *)"no time";
}

static void tracks_inactivity_setting_changes(void)
{
   reset_time_update();
   od_control.od_inactivity = 10;
   ut_last_activity = 100;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_reset_calls);
   UT_ASSERT_EQ_INT(10, nLastInactivitySetting);

   reset_time_update();
   nLastInactivitySetting = 5;
   od_control.od_inactivity = 10;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_reset_calls);

   reset_time_update();
   nLastInactivitySetting = 10;
   od_control.od_inactivity = 10;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_reset_calls);
}

static void enforces_or_suppresses_inactivity_timeout(void)
{
   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   ut_last_activity = 0;
   UT_ASSERT(utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT_EQ_UINT(ERRORLEVEL_INACTIVITY, ut_delivery_reason);
   UT_ASSERT(ut_delivery_allows_callbacks);

   reset_time_update();
   ut_last_activity = 0;
   od_control.od_inactivity = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   od_control.od_disable_inactivity = TRUE;
   ut_last_activity = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
}

static void warns_once_and_propagates_a_callback_stop(void)
{
   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   od_control.od_inactive_warning = 5;
   ut_last_activity = 92;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(strcmp("warning", ut_delivery_text) == 0);
   UT_ASSERT(bWarnedAboutInactivity);

   ut_time_index = 0;
   ut_delivery_calls = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   od_control.od_inactivity = 0;
   od_control.od_inactive_warning = 5;
   ut_last_activity = 100;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   od_control.od_inactive_warning = 5;
   od_control.od_disable_inactivity = TRUE;
   ut_last_activity = 92;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   od_control.od_inactive_warning = 5;
   ut_last_activity = 92;
   ut_delivery_result = TRUE;
   UT_ASSERT(utt_ODKrnlTimeUpdate(TRUE));

   reset_time_update();
   bWarnedAboutInactivity = TRUE;
   ut_last_activity = 100;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT(!bWarnedAboutInactivity);
}

static void respects_a_reset_from_the_warning_callback(void)
{
   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   od_control.od_inactive_warning = 5;
   ut_last_activity = 92;
   ut_reset_during_warning = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(!bWarnedAboutInactivity);

   /* The next check is already in the new interval's warning window. */
   ut_reset_during_warning = FALSE;
   ut_time_index = 0;
   ut_times[0] = 108;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(2, ut_delivery_calls);
   UT_ASSERT(bWarnedAboutInactivity);
}

static void preserves_time_during_chat(void)
{
   reset_time_update();
   od_control.od_chat_active = TRUE;
   ut_times[1] = 125;
   ut_time_count = 2;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT((time_t)185, nNextTimeDeductTime);

   reset_time_update();
   od_control.od_chat_active = FALSE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT((time_t)200, nNextTimeDeductTime);
}

static void deducts_elapsed_minutes_and_covers_warning_policy(void)
{
   reset_time_update();
   nNextTimeDeductTime = 100;
   od_control.user_timelimit = 5;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(4, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
   UT_ASSERT(bForceStatusUpdate);

   reset_time_update();
   nNextTimeDeductTime = 100;
   od_control.user_timelimit = 4;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(3, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(strcmp("3 minutes", ut_delivery_text) == 0);

   reset_time_update();
   nNextTimeDeductTime = 100;
   od_control.user_timelimit = 1;
   UT_ASSERT(utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(ERRORLEVEL_TIMEOUT, ut_delivery_reason);

   reset_time_update();
   nNextTimeDeductTime = 100;
   od_control.user_timelimit = 4;
   od_control.od_disable = DIS_TIMEOUT;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   nNextTimeDeductTime = 100;
   od_control.user_timelimit = 4;
   ut_delivery_result = TRUE;
   UT_ASSERT(utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
}

static void preserves_unlimited_time_until_the_door_sets_a_limit(void)
{
   static const INT balances[] = {1439, 1440, 2000, 1995, 32762, 32766};
   unsigned i;
   for(i = 0; i < DIM(balances); ++i)
   {
      reset_time_update();
      bLauncherSession = TRUE;
      od_control.user_timelimit = balances[i];
      nNextTimeDeductTime = 100;
      UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
      UT_ASSERT_EQ_INT(balances[i] - 1, od_control.user_timelimit);
   }

   reset_time_update();
   bLauncherSession = TRUE;
   od_control.user_timelimit = 32767;
   nNextTimeDeductTime = 40;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(32767, od_control.user_timelimit);
   UT_ASSERT_EQ_INT((time_t)160, nNextTimeDeductTime);
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   od_control.user_timelimit = 1;
   ut_times[ut_time_count++] = 160;
   UT_ASSERT(utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(0, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(ERRORLEVEL_TIMEOUT, ut_delivery_reason);

   reset_time_update();
   bLauncherSession = bLauncherDeadlineSet = TRUE;
   od_control.user_timelimit = 32767;
   nNextTimeDeductTime = 100;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(32766, od_control.user_timelimit);

   reset_time_update();
   od_control.user_timelimit = 32767;
   nNextTimeDeductTime = 100;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(32766, od_control.user_timelimit);
}

static void stops_deduction_when_the_library_is_no_longer_initialized(void)
{
   reset_time_update();
   nNextTimeDeductTime = 100;
   bODInitialized = FALSE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));
   UT_ASSERT_EQ_INT(10, od_control.user_timelimit);
}

static void applies_final_time_limit_policy(void)
{
   reset_time_update();
   od_control.user_timelimit = 1;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));

   reset_time_update();
   od_control.user_timelimit = 0;
   od_control.od_disable = DIS_TIMEOUT;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(FALSE));

   reset_time_update();
   od_control.user_timelimit = 0;
   UT_ASSERT(utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT_EQ_UINT(ERRORLEVEL_TIMEOUT, ut_delivery_reason);
   UT_ASSERT(strcmp("no time", ut_delivery_text) == 0);
}

static void defers_only_current_warnings(void)
{
   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   ut_last_activity = 92;
   od_control.od_inactive_warning = 5;
   bDeferOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
   UT_ASSERT(!bWarnedAboutInactivity);
   bDeferOutput = FALSE;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(bWarnedAboutInactivity);

   reset_time_update();
   nLastInactivitySetting = od_control.od_inactivity = 10;
   ut_last_activity = 92;
   od_control.od_inactive_warning = 5;
   bDeferOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   ut_last_activity = 100;
   bDeferOutput = FALSE;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);

   reset_time_update();
   od_control.user_timelimit = 4;
   nNextTimeDeductTime = 40;
   bDeferOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_INT(2, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
   bDeferOutput = FALSE;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(strcmp("2 minutes", ut_delivery_text) == 0);
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);

   reset_time_update();
   od_control.user_timelimit = 4;
   nNextTimeDeductTime = 100;
   bDeferOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   od_control.user_timelimit = 10;
   bDeferOutput = FALSE;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
}

static void first_kernel_pass_after_a_long_transfer(void)
{
   reset_time_update();
   od_control.user_timelimit = 4;
   nNextTimeDeductTime = 40;
   bResumingOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_INT(2, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(strcmp("2 minutes", ut_delivery_text) == 0);
   bResumingOutput = FALSE;

   /* An ordinary update still delivers each warning as before. */
   reset_time_update();
   od_control.user_timelimit = 4;
   nNextTimeDeductTime = 40;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(2, ut_delivery_calls);
}

static void resume_after_two_more_elapsed_minutes(void)
{
   reset_time_update();
   od_control.user_timelimit = 4;
   nNextTimeDeductTime = 100;
   bDeferOutput = TRUE;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_UINT(0, ut_delivery_calls);
   bDeferOutput = FALSE;
   ut_time_index = 0;
   ut_times[0] = 220;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_INT(1, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(1, ut_delivery_calls);
   UT_ASSERT(strcmp("1 minutes", ut_delivery_text) == 0);
}

#define UT_CUSTOM_MOCK_ODDropRemaining
static DWORD ut_remaining;
DWORD utm_ODDropRemaining(void) { return ut_remaining; }

static void honors_host_deadline(void)
{
   reset_time_update();
   bLauncherDeadlineSet = TRUE;
   od_control.od_info_type = DOORDROPINI;
   od_control.od_disable = DIS_TIMEOUT;
   ut_remaining = 0;
   UT_ASSERT(utt_ODKrnlTimeUpdate(TRUE));
   UT_ASSERT_EQ_INT(ERRORLEVEL_TIMEOUT, ut_delivery_reason);
   reset_time_update();
   od_control.od_info_type = DOORDROPINI;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   bLauncherDeadlineSet = TRUE;
   od_control.od_info_type = BBSDEVDRP;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
   od_control.od_info_type = DOORDROPINI;
   ut_remaining = 5;
   ut_time_index = 0;
   UT_ASSERT(!utt_ODKrnlTimeUpdate(TRUE));
}

static const UTTestCase ut_cases[] = {
   {"host deadline", honors_host_deadline},
   {"resume without intervening calls", first_kernel_pass_after_a_long_transfer},
   {"resume after delay", resume_after_two_more_elapsed_minutes},
   {"deferred warnings", defers_only_current_warnings},
   {"setting", tracks_inactivity_setting_changes},
   {"inactivity timeout", enforces_or_suppresses_inactivity_timeout},
   {"inactivity warning", warns_once_and_propagates_a_callback_stop},
   {"reset in warning", respects_a_reset_from_the_warning_callback},
   {"chat", preserves_time_during_chat},
   {"deduction", deducts_elapsed_minutes_and_covers_warning_policy},
   {"unlimited BBSDEV", preserves_unlimited_time_until_the_door_sets_a_limit},
   {"not initialized", stops_deduction_when_the_library_is_no_longer_initialized},
   {"final timeout", applies_final_time_limit_policy}
};
