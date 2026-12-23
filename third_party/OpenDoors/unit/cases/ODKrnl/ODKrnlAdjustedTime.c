static void caps_only_increases_below_the_operator_ceiling(void)
{
   UT_ASSERT_EQ_INT(1440, utt_ODKrnlAdjustedTime(1439, 1));
   UT_ASSERT_EQ_INT(1440, utt_ODKrnlAdjustedTime(1439, 5));
   UT_ASSERT_EQ_INT(1440, utt_ODKrnlAdjustedTime(1440, 5));
   UT_ASSERT_EQ_INT(2000, utt_ODKrnlAdjustedTime(2000, 1));
   UT_ASSERT_EQ_INT(32767, utt_ODKrnlAdjustedTime(32767, 5));
   UT_ASSERT_EQ_INT(32767, utt_ODKrnlAdjustedTime(32767, 0));
   UT_ASSERT_EQ_INT(1440, utt_ODKrnlAdjustedTime(1, INT_MAX));
   UT_ASSERT_EQ_INT(5, utt_ODKrnlAdjustedTime(0, 5));
}

static void subtracts_the_requested_amount_down_to_zero(void)
{
   UT_ASSERT_EQ_INT(32766, utt_ODKrnlAdjustedTime(32767, -1));
   UT_ASSERT_EQ_INT(32762, utt_ODKrnlAdjustedTime(32767, -5));
   UT_ASSERT_EQ_INT(1995, utt_ODKrnlAdjustedTime(2000, -5));
   UT_ASSERT_EQ_INT(1439, utt_ODKrnlAdjustedTime(1440, -1));
   UT_ASSERT_EQ_INT(0, utt_ODKrnlAdjustedTime(4, -5));
   UT_ASSERT_EQ_INT(0, utt_ODKrnlAdjustedTime(0, -1));
   UT_ASSERT_EQ_INT(0, utt_ODKrnlAdjustedTime(1, INT_MIN));
}

static const UTTestCase ut_cases[] = {
   {"increase ceiling", caps_only_increases_below_the_operator_ceiling},
   {"decrease floor", subtracts_the_requested_amount_down_to_zero}
};
