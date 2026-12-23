#define UT_CUSTOM_MOCK_ODSessionTimeGet
static DWORD elapsed;
void utm_ODSessionTimeGet(DWORD *seconds, WORD *fraction)
{
   UT_ASSERT_NULL(fraction);
   *seconds = elapsed;
}
static void budget(void)
{
   dwTimeLeft = 61;
   elapsed = 0;
   UT_ASSERT(utt_ODDropRemaining() == 61);
   elapsed = 60;
   UT_ASSERT(utt_ODDropRemaining() == 1);
   elapsed = 61;
   UT_ASSERT(utt_ODDropRemaining() == 0);
   elapsed = 70;
   UT_ASSERT(utt_ODDropRemaining() == 0);
   dwTimeLeft = 2147483647UL;
   UT_ASSERT(utt_ODDropRemaining() == 2147483577UL);
}
static const UTTestCase ut_cases[] = {{"elapsed seconds", budget}};
