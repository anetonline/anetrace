#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
#define UT_CUSTOM_MOCK_ODCoreFlushOutput
static unsigned ut_output_flushes;
static tODMilliSec ut_output_budget;
void utm_ODCoreFlushOutput(tODMilliSec budget)
{
   ++ut_output_flushes;
   ut_output_budget = budget;
}
#define UT_FLUSHES(n) UT_ASSERT_EQ_UINT(n, ut_output_flushes)
#define UT_BUDGET(ms) UT_ASSERT_EQ_UINT(ms, ut_output_budget)
#define UT_FLUSHED() UT_ASSERT(ut_output_flushes > 0)
#else
#define UT_FLUSHES(n) ((void)0)
#define UT_BUDGET(ms) ((void)0)
#define UT_FLUSHED() ((void)0)
#endif
