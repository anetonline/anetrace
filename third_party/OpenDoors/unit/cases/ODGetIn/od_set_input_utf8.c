static void selects_input_independently(void)
{
   utt_od_set_input_utf8(TRUE);
   UT_ASSERT(bInputUTF8);
   utt_od_set_input_utf8(FALSE);
   UT_ASSERT(!bInputUTF8);
}
static const UTTestCase ut_cases[] = {{"select", selects_input_independently}};
