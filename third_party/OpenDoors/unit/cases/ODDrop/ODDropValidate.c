#include "drop_strings.h"
#define UT_CUSTOM_MOCK_ODDropNumber
#define UT_CUSTOM_MOCK_ODDropKey
#define UT_CUSTOM_MOCK_ODDropText
#define UT_CUSTOM_MOCK_ODDropConnection
static tDoorDrop r;
static BOOL utm_ODDropNumber(const char *s, DWORD *n) { return *s != '!'; }
static BOOL utm_ODDropKey(const char *s) { return *s != '!'; }
static BOOL utm_ODDropText(const char *s, BOOL utf8)
{
   UT_ASSERT(!!utf8 == !!r.number[FileUTF8]);
   return *s != '!';
}
static BOOL utm_ODDropConnection(tDoorDrop *record) { return TRUE; }
static void validation(void)
{
   unsigned i;
   for(i = 0; i <= Comm; ++i)
   {
      r.value[i][0] = 'x';
      r.seen[i] = TRUE;
   }
   utm_strcpy(r.value[Comm], "local");
   r.number[Node] = 1;
   UT_ASSERT(utt_ODDropValidate(&r));
   UT_ASSERT(r.number[Columns] == 80 && r.number[Rows] == 24);
   r.seen[FileUTF8] = TRUE;
   r.number[FileUTF8] = 2;
   utm_strcpy(r.value[Comm], "socket");
   UT_ASSERT(!utt_ODDropValidate(&r));
   for(i = Charset; i <= Rows; ++i)
   {
      r.value[i][0] = 'x';
      r.seen[i] = TRUE;
   }
   UT_ASSERT(utt_ODDropValidate(&r));
   r.number[Node] = 0;
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.number[Node] = 65536UL;
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.number[Node] = 65535UL;
   r.number[Level] = 100;
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.number[Level] = 99;
   r.number[Columns] = 0;
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.number[Columns] = 65536UL;
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.number[Columns] = 80;
   UT_ASSERT(utt_ODDropValidate(&r));
   r.value[UserKey][0] = '!';
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.value[UserKey][0] = 'a';
   r.value[Alias][0] = '!';
   UT_ASSERT(!utt_ODDropValidate(&r));
   r.value[Alias][0] = 'a';
   r.value[Node][0] = '!';
   UT_ASSERT(!utt_ODDropValidate(&r));
}
static const UTTestCase ut_cases[] = {{"required fields and bounds", validation}};
