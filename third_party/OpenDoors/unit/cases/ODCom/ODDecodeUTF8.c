static void strict_decode(void)
{
   DWORD value;
#define DECODE(s,n) utt_ODDecodeUTF8((const BYTE *)(s), (n), &value)
   UT_ASSERT_EQ_INT(1, DECODE("A", 1));
   UT_ASSERT(value == 'A');
   UT_ASSERT_EQ_INT(2, DECODE("\xc3\xa9", 2));
   UT_ASSERT(value == 0xe9);
   UT_ASSERT_EQ_INT(3, DECODE("\xe0\xa0\x80", 3));
   UT_ASSERT(value == 0x800);
   UT_ASSERT_EQ_INT(3, DECODE("\xed\x9f\xbf", 3));
   UT_ASSERT(value == 0xd7ffU);
   UT_ASSERT_EQ_INT(4, DECODE("\xf0\x90\x80\x80", 4));
   UT_ASSERT(value == 0x10000UL);
   UT_ASSERT_EQ_INT(4, DECODE("\xf4\x8f\xbf\xbf", 4));
   UT_ASSERT(value == 0x10ffffUL);
   UT_ASSERT_EQ_INT(4, DECODE("\xf1\x80\x80\x80", 4));
   UT_ASSERT_EQ_INT(0, DECODE("\xf0\x9f", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\x80", 1));
   UT_ASSERT_EQ_INT(-1, DECODE("\xc1\xbf", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\xf5", 1));
   UT_ASSERT_EQ_INT(-1, DECODE("\xe0\x80", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\xed\xa0", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\xf0\x80", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\xf4\x90", 2));
   UT_ASSERT_EQ_INT(-1, DECODE("\xc3\xc3", 2));
   UT_ASSERT_EQ_INT(-2, DECODE("\xe2\x80!", 3));
#undef DECODE
}
static const UTTestCase ut_cases[] = {{"strict UTF-8", strict_decode}};
