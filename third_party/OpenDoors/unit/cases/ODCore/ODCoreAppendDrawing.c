#define UT_CUSTOM_MOCK_realloc
#define UT_CUSTOM_MOCK_memcpy
static BYTE storage[16384];
static unsigned allocations;
static BOOL fail;
void *utm_realloc(void *old, size_t size)
{
   UT_ASSERT_EQ_PTR(pDrawing, old);
   ++allocations;
   if(fail) return NULL;
   UT_ASSERT(size <= sizeof(storage));
   return storage;
}
void *utm_memcpy(void *target, const void *source, size_t length)
{
   size_t i;
   for(i = 0; i < length; ++i)
      ((BYTE *)target)[i] = ((const BYTE *)source)[i];
   return target;
}
static void appends_across_growth(void)
{
   static BYTE block[8192];
   BYTE first[] = {1, 0, 2};
   pDrawing = NULL;
   nDrawingSize = nDrawingCapacity = 0;
   fail = FALSE;
   allocations = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODCoreAppendDrawing(NULL, 0));
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODCoreAppendDrawing(first, 3));
   first[0] = 9;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODCoreAppendDrawing(first, 3));
   UT_ASSERT_EQ_UINT(1, allocations);
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODCoreAppendDrawing(block, sizeof(block)));
   UT_ASSERT_EQ_UINT(2, allocations);
   UT_ASSERT_EQ_INT(8198, nDrawingSize);
   UT_ASSERT_EQ_INT(1, storage[0]);
   UT_ASSERT_EQ_INT(0, storage[1]);
   UT_ASSERT_EQ_INT(9, storage[3]);
}
static void rejects_failed_or_oversize_drawings(void)
{
   nDrawingCapacity = nDrawingSize = 0;
   fail = TRUE;
   UT_ASSERT_EQ_INT(kODRCNoMemory, utt_ODCoreAppendDrawing("x", 1));
   UT_ASSERT_EQ_INT(ERR_MEMORY, od_control.od_error);
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODCoreAppendDrawing("y", 1));
   nDrawingSize = INT_MAX;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODCoreAppendDrawing("x", 1));
   UT_ASSERT_EQ_INT(ERR_LIMIT, od_control.od_error);
   nDrawingSize = 0;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODCoreAppendDrawing("x", -1));
   UT_ASSERT_EQ_INT(-1, nDrawingSize);
}
static const UTTestCase ut_cases[] = {
   {"growth", appends_across_growth},
   {"errors", rejects_failed_or_oversize_drawings}
};
