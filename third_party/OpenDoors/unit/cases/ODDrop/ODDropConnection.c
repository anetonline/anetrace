#include "drop_strings.h"
#define UT_CUSTOM_MOCK_ODParseOpenHandle
static tDoorDrop r;
static DWORD_PTR supplied;
BOOL utm_ODParseOpenHandle(const char *s, DWORD_PTR *p)
{
   *p = supplied;
   return *s != 0;
}
static BOOL connect_as(const char *type)
{
   utm_strcpy(r.value[Comm], type);
   return utt_ODDropConnection(&r);
}
static void connections(void)
{
   UT_ASSERT(connect_as("local"));
   UT_ASSERT(!connect_as("socket"));
   utm_strcpy(r.value[Charset], "UTF-8");
   UT_ASSERT(!connect_as("other"));
   utm_strcpy(r.value[Charset], "CP437");
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
#ifdef ODPLAT_NIX
   UT_ASSERT(connect_as("stdio") && r.method == kComMethodStdIO);
#endif
   UT_ASSERT(!connect_as("socket"));
   utm_strcpy(r.value[Handle], "+1");
   UT_ASSERT(!connect_as("serial"));
   utm_strcpy(r.value[Handle], "01");
   UT_ASSERT(!connect_as("socket"));
   utm_strcpy(r.value[Handle], "0");
   UT_ASSERT(connect_as("socket") && r.method == kComMethodSocket);
   utm_strcpy(r.value[Handle], "32");
   supplied = 32;
   UT_ASSERT(connect_as("telnet") && r.method == kComMethodTelnetSocket);
   UT_ASSERT(connect_as("serial") && r.handle == 32);
   supplied = (DWORD_PTR)-1;
   UT_ASSERT(!connect_as("socket"));
#else
   r.number[Port] = 256;
   UT_ASSERT(!connect_as("uart"));
   r.number[Port] = 1;
   UT_ASSERT(!connect_as("other"));
   UT_ASSERT(connect_as("fossil") && r.method == kComMethodFOSSIL);
   UT_ASSERT(!connect_as("uart"));
   r.number[Base] = 65536UL;
   UT_ASSERT(!connect_as("uart"));
   r.number[Base] = 1016;
   UT_ASSERT(!connect_as("uart"));
   r.seen[Irq] = TRUE;
   r.number[Irq] = 16;
   UT_ASSERT(!connect_as("uart"));
   r.number[Irq] = 0;
   UT_ASSERT(connect_as("uart") && r.method == kComMethodUART);
#endif
}
static const UTTestCase ut_cases[] = {{"platform transports", connections}};
