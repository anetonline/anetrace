#include "drop_strings.h"
#define UT_CUSTOM_MOCK_ODDecodeUTF8
static DWORD code;
static int count;
int utm_ODDecodeUTF8(const BYTE *s, unsigned length, DWORD *value)
{
   UT_ASSERT(length > 0);
   *value = code;
   return count;
}
static void characters(void)
{
   static const DWORD invalid[] = {0, 31, 127, 128, 160, 0x2028, 0x202e, 0x2066, 0x2069};
   unsigned i;
   UT_ASSERT(!utt_ODDropText("", FALSE));
   UT_ASSERT(!utt_ODDropText(" a", FALSE));
   UT_ASSERT(!utt_ODDropText("a ", FALSE));
   UT_ASSERT(!utt_ODDropText("a\377", FALSE));
   UT_ASSERT(utt_ODDropText("a\202b", FALSE));
   count = -1;
   UT_ASSERT(!utt_ODDropText("?", TRUE));
   count = 1;
   for(i = 0; i < DIM(invalid); ++i)
   {
      code = invalid[i];
      UT_ASSERT(!utt_ODDropText("x", TRUE));
   }
   code = 'x';
   UT_ASSERT(utt_ODDropText("x", TRUE));
   code = 0x1f600UL;
   count = 4;
   UT_ASSERT(utt_ODDropText("\360\237\230\200", TRUE));
}
static const UTTestCase ut_cases[] = {{"text encodings", characters}};
