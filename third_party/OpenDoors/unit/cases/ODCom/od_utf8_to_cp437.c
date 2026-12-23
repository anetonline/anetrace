#define UT_CUSTOM_MOCK_ODDecodeUTF8
#define UT_CUSTOM_MOCK_od_unicode_to_cp437
int utm_ODDecodeUTF8(const BYTE *s, unsigned length, DWORD *value)
{
   if(*s == 0xff) return -1;
   if(*s == 0xc3)
   {
      if(length == 1) return 0;
      UT_ASSERT_EQ_UINT(0xa9, s[1]);
      *value = 0xe9;
      return 2;
   }
   *value = *s;
   return 1;
}
int ODCALL utm_od_unicode_to_cp437(DWORD value)
{
   if(value == 0xe9) return 0x82;
   if(value == 'X') return -1;
   return (int)value;
}
static void replace_or_strip(void)
{
   char buf[8];
   const char *s = "a\xc3\xa9X\xff\xc3";
   UT_ASSERT_EQ_UINT(5, utt_od_utf8_to_cp437(NULL, 0, s, '?'));
   UT_ASSERT_EQ_UINT(5, utt_od_utf8_to_cp437(buf, sizeof(buf), s, '?'));
   UT_ASSERT(strcmp(buf, "a\x82???") == 0);
   UT_ASSERT_EQ_UINT(2, utt_od_utf8_to_cp437(buf, sizeof(buf), s, 0));
   UT_ASSERT(strcmp(buf, "a\x82") == 0);
   UT_ASSERT_EQ_UINT(5, utt_od_utf8_to_cp437(buf, 2, s, '?'));
   UT_ASSERT(strcmp(buf, "a") == 0);
   UT_ASSERT_EQ_UINT(0, utt_od_utf8_to_cp437(buf, 1, "", '?'));
   UT_ASSERT(buf[0] == 0);
}
static const UTTestCase ut_cases[] = {{"replace or strip", replace_or_strip}};
