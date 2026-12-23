#define UT_CUSTOM_MOCK_sigprocmask
static int ut_result;
static unsigned ut_calls;
int utm_sigprocmask(int operation, const sigset_t *set, sigset_t *old)
{
   UT_ASSERT_EQ_INT(SIG_UNBLOCK, operation);
   UT_ASSERT_EQ_PTR(&HangupMask, set);
   UT_ASSERT_NULL(old);
   ++ut_calls;
   return ut_result;
}

static void unblocks_only_an_owned_signal_once(void)
{
   bRestoreHangup = FALSE;
   UT_ASSERT_EQ_INT(0, utt_ODKrnlRestoreHangup());
   UT_ASSERT_EQ_UINT(0, ut_calls);
   bRestoreHangup = TRUE;
   ut_result = -1;
   UT_ASSERT_EQ_INT(-1, utt_ODKrnlRestoreHangup());
   UT_ASSERT(bRestoreHangup);
   ut_result = 0;
   UT_ASSERT_EQ_INT(0, utt_ODKrnlRestoreHangup());
   UT_ASSERT(!bRestoreHangup);
   UT_ASSERT_EQ_INT(0, utt_ODKrnlRestoreHangup());
   UT_ASSERT_EQ_UINT(2, ut_calls);
}

static const UTTestCase ut_cases[] = {
   {"restore once", unblocks_only_an_owned_signal_once}
};
