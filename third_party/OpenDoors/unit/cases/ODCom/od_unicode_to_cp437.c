static void exact_reverse_mapping(void)
{
   UT_ASSERT_EQ_INT(0, utt_od_unicode_to_cp437(0));
   UT_ASSERT_EQ_INT(127, utt_od_unicode_to_cp437(127));
   UT_ASSERT_EQ_INT(0x82, utt_od_unicode_to_cp437(0xe9));
   UT_ASSERT_EQ_INT(255, utt_od_unicode_to_cp437(160));
   UT_ASSERT_EQ_INT(-1, utt_od_unicode_to_cp437(0x100e9UL));
   UT_ASSERT_EQ_INT(-1, utt_od_unicode_to_cp437(0x263a));
}
static const UTTestCase ut_cases[] = {{"exact CP437", exact_reverse_mapping}};
