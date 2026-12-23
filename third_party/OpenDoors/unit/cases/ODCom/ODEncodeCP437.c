static void encode_widths(void)
{
   BYTE bytes[3];
   UT_ASSERT_EQ_UINT(1, utt_ODEncodeCP437('A', bytes));
   UT_ASSERT_EQ_UINT('A', bytes[0]);
   UT_ASSERT_EQ_UINT(2, utt_ODEncodeCP437(0x80, bytes));
   UT_ASSERT_EQ_UINT(0xc3, bytes[0]);
   UT_ASSERT_EQ_UINT(0x87, bytes[1]);
   UT_ASSERT_EQ_UINT(3, utt_ODEncodeCP437(0xb0, bytes));
   UT_ASSERT_EQ_UINT(0xe2, bytes[0]);
   UT_ASSERT_EQ_UINT(0x96, bytes[1]);
   UT_ASSERT_EQ_UINT(0x91, bytes[2]);
}
static const UTTestCase ut_cases[] = {{"UTF-8 widths", encode_widths}};
