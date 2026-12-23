#if defined(ODPLAT_DOS) || defined(ODPLAT_DOS32)
#define UT_CUSTOM_MOCK_ODTimerElapsed
static BOOL ut_elapsed_values[2];
static unsigned ut_elapsed_index;
static tODTimer *ut_expected_timer;

BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT(timer == ut_expected_timer);
   UT_ASSERT(ut_elapsed_index < 2);
   return(ut_elapsed_values[ut_elapsed_index++]);
}

#ifdef ODPLAT_DOS
#define UT_CUSTOM_MOCK_od_sleep
static unsigned ut_sleep_calls;

void ODCALL utm_od_sleep(tODMilliSec milliseconds)
{
   ++ut_sleep_calls;
   UT_ASSERT_EQ_UINT(0, milliseconds);
}
#endif
#else
#define UT_CUSTOM_MOCK_ODTimerLeft
#define UT_CUSTOM_MOCK_od_sleep
static unsigned ut_left_calls;
static unsigned ut_sleep_calls;

tODMilliSec utm_ODTimerLeft(tODTimer *timer)
{
   ++ut_left_calls;
   UT_ASSERT_NOT_NULL(timer);
   return(37);
}

void ODCALL utm_od_sleep(tODMilliSec milliseconds)
{
   ++ut_sleep_calls;
   UT_ASSERT_EQ_UINT(37, milliseconds);
}
#endif

static tODTimer ut_timer;

static void waits_until_the_timer_elapses(void)
{
   memset(&ut_timer, 0, sizeof(ut_timer));
#if defined(ODPLAT_DOS) || defined(ODPLAT_DOS32)
   ut_expected_timer = &ut_timer;
   ut_elapsed_index = 0;
   ut_elapsed_values[0] = FALSE;
   ut_elapsed_values[1] = TRUE;
#ifdef ODPLAT_DOS
   ut_sleep_calls = 0;
#else
   ut_timer.Start = OD_DOS32_TICKS_PER_DAY - 5;
   ut_timer.Duration = 1636364UL;
#endif
   utt_ODTimerWaitForElapse(&ut_timer);
   UT_ASSERT_EQ_UINT(2, ut_elapsed_index);
#ifdef ODPLAT_DOS
   UT_ASSERT_EQ_UINT(1, ut_sleep_calls);
#endif
#else
   ut_left_calls = 0;
   ut_sleep_calls = 0;
   utt_ODTimerWaitForElapse(&ut_timer);
   UT_ASSERT_EQ_UINT(1, ut_left_calls);
   UT_ASSERT_EQ_UINT(1, ut_sleep_calls);
#endif
}

static const UTTestCase ut_cases[] = {
   {"wait", waits_until_the_timer_elapses}
};
