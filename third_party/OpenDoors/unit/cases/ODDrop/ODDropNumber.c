static void decimal(void)
{
   DWORD n;
   UT_ASSERT(utt_ODDropNumber("0", &n) && n == 0);
   UT_ASSERT(utt_ODDropNumber("2147483647", &n) && n == 2147483647UL);
   UT_ASSERT(!utt_ODDropNumber("2147483648", &n));
   UT_ASSERT(!utt_ODDropNumber("", &n));
   UT_ASSERT(!utt_ODDropNumber("00", &n));
   UT_ASSERT(!utt_ODDropNumber("+3", &n));
   UT_ASSERT(!utt_ODDropNumber("4z", &n));
}
static const UTTestCase ut_cases[] = {{"decimal range", decimal}};
