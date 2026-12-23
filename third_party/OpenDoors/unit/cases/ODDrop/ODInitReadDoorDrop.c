#include "drop_strings.h"
#define UT_CUSTOM_MOCK_ODBBSDevAbsolutePath
#define UT_CUSTOM_MOCK_ODStringHasTail
#define UT_CUSTOM_MOCK_fopen
#define UT_CUSTOM_MOCK_fclose
#define UT_CUSTOM_MOCK_malloc
#define UT_CUSTOM_MOCK_calloc
#define UT_CUSTOM_MOCK_free
#define UT_CUSTOM_MOCK_ODDropRead
#define UT_CUSTOM_MOCK_ODDropValidate
#define UT_CUSTOM_MOCK_ODDropApply
static tDoorDrop r;
static char key[65];
static unsigned fail_at, applied, closed, released;
BOOL utm_ODBBSDevAbsolutePath(const char *path) { return fail_at != 1; }
BOOL utm_ODStringHasTail(char *path, char *tail)
{
   UT_ASSERT(utm_strcmp(tail, ".ini") == 0);
   return fail_at != 2;
}
FILE *utm_fopen(const char *path, const char *mode)
{
   UT_ASSERT(utm_strcmp(mode, "rb") == 0);
   return fail_at == 3 ? NULL : (FILE *)&r;
}
int utm_fclose(FILE *file) { ++closed; return 0; }
void *utm_calloc(size_t n, size_t size)
{
   UT_ASSERT(n * size == sizeof(r));
   return fail_at == 4 ? NULL : &r;
}
void *utm_malloc(size_t size)
{
   UT_ASSERT(size == sizeof(key));
   return fail_at == 7 ? NULL : key;
}
void utm_free(void *ptr) { UT_ASSERT(ptr == NULL || ptr == &r); ++released; }
static BOOL utm_ODDropRead(FILE *file, tDoorDrop *p)
{
   utm_strcpy(p->value[UserKey], "Mixed.Key");
   return fail_at != 5;
}
static BOOL utm_ODDropValidate(tDoorDrop *p) { return fail_at != 6; }
static void utm_ODDropApply(tDoorDrop *p) { ++applied; }
static void load(void)
{
   for(fail_at = 1; fail_at <= 7; ++fail_at)
   {
      UT_ASSERT(!utt_ODInitReadDoorDrop("/node.ini"));
      UT_ASSERT_EQ_UINT(0, applied);
   }
   UT_ASSERT(utt_ODInitReadDoorDrop("/node.ini"));
   UT_ASSERT_EQ_UINT(1, applied);
   UT_ASSERT_EQ_UINT(5, closed);
   UT_ASSERT_EQ_UINT(5, released);
   UT_ASSERT(utm_strcmp(pszLauncherUserID, "Mixed.Key") == 0);
}
static const UTTestCase ut_cases[] = {{"launcher ownership", load}};
