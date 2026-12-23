#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_pdef_opendoors
void ODCALLBACK utm_pdef_opendoors(BYTE operation) { (void)operation; }
#else
void ODCALLBACK pdef_opendoors(BYTE operation) { (void)operation; }
#endif
void ODCALLBACK pdef_od_onerow(BYTE operation) { (void)operation; }
void ODCALLBACK pdef_pcboard(BYTE operation) { (void)operation; }
void ODCALLBACK pdef_ra(BYTE operation) { (void)operation; }
void ODCALLBACK pdef_wildcat(BYTE operation) { (void)operation; }

#ifdef ODPLAT_DOS32
#define UT_PERSONALITY_CALL ODCALL
#else
#define UT_PERSONALITY_CALL
#endif

static void UT_PERSONALITY_CALL ut_custom_personality(BYTE operation)
{ (void)operation; }

static void preserves_public_callbacks(void)
{
   UT_ASSERT_EQ_PTR(ut_custom_personality,
      utt_ODMultiResolvePersonality(ut_custom_personality));
}

#ifdef ODPLAT_WIN32
static void uses_default_for_null(void)
{
   UT_ASSERT_EQ_PTR(utm_pdef_opendoors, utt_ODMultiResolvePersonality(NULL));
   UT_ASSERT_EQ_PTR(utm_pdef_opendoors, utt_ODMultiResolvePersonality(utm_pdef_opendoors));
}
#endif

static const UTTestCase ut_cases[] = {
   {"custom callback", preserves_public_callbacks},
#ifdef ODPLAT_WIN32
   {"default personality", uses_default_for_null}
#endif
};
