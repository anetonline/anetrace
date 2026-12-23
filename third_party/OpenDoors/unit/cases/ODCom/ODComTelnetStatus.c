static void reads_client_directions_and_skips_nested_options(void)
{
   static const BYTE empty[] = {5,0};
   static const BYTE rx[] = {5,0,251,0,253,1};
   static const BYTE tx[] = {5,0,251,3,253,0};
   static const BYTE both[] = {5,0,251,0,250,24,0,240,240,240,253,0};
   static const BYTE nested[] = {5,0,250,31,251,0,253,0,240};
   UT_ASSERT_EQ_INT(0, utt_ODComTelnetStatus(empty, sizeof(empty)));
   UT_ASSERT_EQ_INT(1, utt_ODComTelnetStatus(rx, sizeof(rx)));
   UT_ASSERT_EQ_INT(2, utt_ODComTelnetStatus(tx, sizeof(tx)));
   UT_ASSERT_EQ_INT(3, utt_ODComTelnetStatus(both, sizeof(both)));
   UT_ASSERT_EQ_INT(0, utt_ODComTelnetStatus(nested, sizeof(nested)));
}
static void rejects_incomplete_or_unrelated_reports(void)
{
   static const BYTE bad[] = {5,0,251,0,99,0};
   static const BYTE other[] = {24,0,251,0};
   static const BYTE send[] = {5,1};
   static const BYTE nested[] = {5,0,250,24,0,240,240};
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(bad, 1));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(bad, 3));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(bad, sizeof(bad)));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(other, sizeof(other)));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(send, sizeof(send)));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(nested, sizeof(nested)));
   UT_ASSERT_EQ_INT(-1, utt_ODComTelnetStatus(nested, 3));
}
static const UTTestCase ut_cases[] = {
   {"directions", reads_client_directions_and_skips_nested_options},
   {"malformed", rejects_incomplete_or_unrelated_reports}
};
