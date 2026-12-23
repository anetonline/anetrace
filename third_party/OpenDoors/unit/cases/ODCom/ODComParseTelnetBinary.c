#define UT_CUSTOM_MOCK_strcasecmp
#define UT_CUSTOM_MOCK_stricmp
#ifdef ODPLAT_NIX
int utm_strcasecmp(const char *a, const char *b)
#else
int utm_stricmp(const char *a, const char *b)
#endif
{
   while(*a && *b && toupper((unsigned char)*a) == toupper((unsigned char)*b))
   {
      ++a;
      ++b;
   }
   return (int)*a - (int)*b;
}
static void accepts_only_direction_names(void)
{
   UT_ASSERT_EQ_INT(-1, utt_ODComParseTelnetBinary(NULL));
   UT_ASSERT_EQ_INT(-1, utt_ODComParseTelnetBinary("bad"));
   UT_ASSERT_EQ_INT(0, utt_ODComParseTelnetBinary("NONE"));
   UT_ASSERT_EQ_INT(1, utt_ODComParseTelnetBinary("rx"));
   UT_ASSERT_EQ_INT(2, utt_ODComParseTelnetBinary("Tx"));
   UT_ASSERT_EQ_INT(3, utt_ODComParseTelnetBinary("BOTH"));
}
static const UTTestCase ut_cases[] = {
   {"directions", accepts_only_direction_names}
};
