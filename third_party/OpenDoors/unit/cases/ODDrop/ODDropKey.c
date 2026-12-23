#include "drop_strings.h"

static void identity(void)
{
   char key[66];
   UT_ASSERT(utt_ODDropKey("4-A_b.c"));
   UT_ASSERT(!utt_ODDropKey(""));
   UT_ASSERT(!utt_ODDropKey(".A"));
   UT_ASSERT(!utt_ODDropKey("joe/bob"));
   memset(key, 'a', 65);
   key[65] = 0;
   UT_ASSERT(!utt_ODDropKey(key));
   key[64] = 0;
   UT_ASSERT(utt_ODDropKey(key));
}
static const UTTestCase ut_cases[] = {{"opaque ID", identity}};
