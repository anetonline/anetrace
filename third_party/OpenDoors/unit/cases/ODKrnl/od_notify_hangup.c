static void latches_hangup_without_calling_the_library(void)
{
   UT_ASSERT(!bCarrierHangup);
   utt_od_notify_hangup();
   UT_ASSERT(bCarrierHangup);
   utt_od_notify_hangup();
   UT_ASSERT(bCarrierHangup);
}

static const UTTestCase ut_cases[] = {
   {"latch hangup", latches_hangup_without_calling_the_library}
};
