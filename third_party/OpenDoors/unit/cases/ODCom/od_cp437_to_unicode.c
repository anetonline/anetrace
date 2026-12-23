static void forward_mapping(void)
{
   UT_ASSERT_EQ_UINT(0, utt_od_cp437_to_unicode(0));
   UT_ASSERT_EQ_UINT(127, utt_od_cp437_to_unicode(127));
   UT_ASSERT_EQ_UINT(0xe9, utt_od_cp437_to_unicode(0x82));
   UT_ASSERT_EQ_UINT(160, utt_od_cp437_to_unicode(255));
}
static const UTTestCase ut_cases[] = {{"CP437", forward_mapping}};
