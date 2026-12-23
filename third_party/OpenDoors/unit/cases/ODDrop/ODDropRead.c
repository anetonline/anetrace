#include "drop_strings.h"
#define UT_CUSTOM_MOCK_fgetc
#define UT_CUSTOM_MOCK_ferror
static tDoorDrop ut_drop;
static const char *next_char;
static int input_error;
static int nul;
int utm_fgetc(FILE *f) { return nul ? 0 : *next_char ? (BYTE)*next_char++ : EOF; }
int utm_ferror(FILE *f) { return input_error; }
static BOOL read_record(const char *data)
{
   next_char = data;
   memset(&ut_drop, 0, sizeof(ut_drop));
   return utt_ODDropRead((FILE *)&ut_drop, &ut_drop);
}
static void lines(void)
{
   char line[260];
   UT_ASSERT(read_record("[file]\r\n;hi=4\n\nSYS_NAME=a=b;#c\nSYS_NAME=two\n"
      "UNKNOWN=1\nPREF_PAUSE=0\032USER_ALIAS=x"));
   UT_ASSERT(utm_strcmp(ut_drop.value[SystemName], "a=b;#c") == 0);
   UT_ASSERT(ut_drop.seen[Pause] && !ut_drop.seen[Alias]);
   UT_ASSERT(read_record("USER_ALIAS=X"));
   UT_ASSERT(ut_drop.seen[Alias]);
   memset(line, 'a', 257);
   utm_strcpy(line + 255, "\r\n");
   UT_ASSERT(read_record(line));
   line[255] = 'a';
   UT_ASSERT(!read_record(line));
   line[256] = 'b';
   UT_ASSERT(!read_record(line));
   nul = 1;
   UT_ASSERT(!read_record("x"));
   nul = 0;
   input_error = 1;
   UT_ASSERT(!read_record(""));
}
static const UTTestCase ut_cases[] = {{"physical lines", lines}};
