#define UT_CUSTOM_MOCK_ODComSendBuffer
#define UT_CUSTOM_MOCK_free
static unsigned sends, releases;
static BYTE data[] = {1, 0, 2};
#ifdef OD_THREAD_SUPPORT
#define UT_CUSTOM_MOCK_ODSyncAPIRelease
#define UT_CUSTOM_MOCK_ODSyncAPIReacquire
static BOOL released;
unsigned utm_ODSyncAPIRelease(void)
{
   released = TRUE;
   return 3;
}
void utm_ODSyncAPIReacquire(unsigned level)
{
   UT_ASSERT_EQ_UINT(3, level);
   released = FALSE;
}
#endif
tODResult utm_ODComSendBuffer(tPortHandle port, BYTE *buffer, int size,
   tODMilliSec maxWait)
{
#ifdef OD_THREAD_SUPPORT
   UT_ASSERT(released);
#endif
   UT_ASSERT_EQ_PTR(hSerialPort, port);
   UT_ASSERT_EQ_PTR(data, buffer);
   UT_ASSERT_EQ_INT(3, size);
   UT_ASSERT_EQ_UINT(25, maxWait);
   ++sends;
   return kODRCGeneralFailure;
}
void utm_free(void *buffer)
{
   UT_ASSERT_EQ_PTR(data, buffer);
   ++releases;
}
static void flushes_once_and_clears_storage_even_after_failure(void)
{
   pDrawing = data;
   nDrawingSize = nDrawingCapacity = 3;
   utt_ODCoreFlushOutput(25);
#ifdef OD_THREAD_SUPPORT
   UT_ASSERT(!released);
#endif
   UT_ASSERT_EQ_UINT(1, sends);
   UT_ASSERT_EQ_UINT(1, releases);
   UT_ASSERT_NULL(pDrawing);
   UT_ASSERT_EQ_INT(0, nDrawingCapacity);
   UT_ASSERT_EQ_INT(0, nDrawingSize);
   utt_ODCoreFlushOutput(OD_NO_TIMEOUT);
   pDrawing = data;
   nDrawingSize = -1;
   utt_ODCoreFlushOutput(OD_NO_TIMEOUT);
   UT_ASSERT_EQ_UINT(1, sends);
   UT_ASSERT_EQ_UINT(2, releases);
}
static const UTTestCase ut_cases[] = {
   {"flush and release", flushes_once_and_clears_storage_even_after_failure}
};
