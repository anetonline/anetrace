#define UT_CUSTOM_MOCK_ODSizeAdd
static BOOL ut_overflow;
int utm_ODSizeAdd(size_t a, size_t b, size_t *sum)
{
   *sum = a + b;
   return !ut_overflow;
}
#define UT_CUSTOM_MOCK_ODEncodeCP437
static unsigned utm_ODEncodeCP437(BYTE ch, BYTE *out)
{
   out[0] = ch;
   out[1] = 'Y';
   out[2] = 'Z';
   return ch == 'X' ? 3 : 1;
}
static void truncates_at_character_boundary(void)
{
   char buf[6];
   UT_ASSERT_EQ_UINT(5, utt_od_cp437_to_utf8(NULL, 0, "aXb"));
   UT_ASSERT_EQ_UINT(5, utt_od_cp437_to_utf8(buf, 6, "aXb"));
   UT_ASSERT(strcmp(buf, "aXYZb") == 0);
   UT_ASSERT_EQ_UINT(5, utt_od_cp437_to_utf8(buf, 4, "aXb"));
   UT_ASSERT(strcmp(buf, "a") == 0);
   UT_ASSERT_EQ_UINT(0, utt_od_cp437_to_utf8(buf, 1, ""));
   UT_ASSERT(buf[0] == 0);
   ut_overflow = TRUE;
   UT_ASSERT(utt_od_cp437_to_utf8(buf, 6, "X") == (size_t)-1);
   UT_ASSERT(buf[0] == 0);
}
static const UTTestCase ut_cases[] = {{"whole characters", truncates_at_character_boundary}};
