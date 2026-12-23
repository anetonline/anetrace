#define UT_CUSTOM_MOCK_ODSpawnVPEInternal

static const char *ut_arguments[] = {"program", "argument", NULL};
static const char *ut_environment[] = {"NAME=value", NULL};
static unsigned ut_calls;
static BOOL ut_no_arguments;

INT16 utm_ODSpawnVPEInternal(INT16 mode, const char *path,
   const char *const arguments[], const char *const environment[]
#ifdef ODPLAT_WIN32
   , BOOL quote_arguments
#endif
   )
{
   ++ut_calls;
   if(ut_no_arguments)
   {
      UT_ASSERT_EQ_INT(P_WAIT, mode);
      UT_ASSERT_EQ_INT(0, strcmp("test shell", path));
      UT_ASSERT_NOT_NULL(arguments);
      if(arguments != NULL)
      {
         UT_ASSERT_EQ_PTR(path, arguments[0]);
         UT_ASSERT_NULL(arguments[1]);
      }
   }
   else
   {
      UT_ASSERT_EQ_INT(P_NOWAIT, mode);
      UT_ASSERT_EQ_INT(0, strcmp("program", path));
      UT_ASSERT_EQ_PTR(ut_arguments, arguments);
   }
   UT_ASSERT_EQ_PTR(ut_environment, environment);
#ifdef ODPLAT_WIN32
   UT_ASSERT(quote_arguments);
#endif
   return(23);
}

static void delegates_to_the_internal_spawn_path(void)
{
   ut_calls = 0;
   ut_no_arguments = FALSE;
   UT_ASSERT_EQ_INT(23, utt_od_spawnvpe(P_NOWAIT, "program",
      ut_arguments, ut_environment));
   UT_ASSERT_EQ_UINT(1, ut_calls);
}

static void supplies_only_the_program_name_for_null_arguments(void)
{
   ut_calls = 0;
   ut_no_arguments = TRUE;
   UT_ASSERT_EQ_INT(23, utt_od_spawnvpe(P_WAIT, "test shell",
      NULL, ut_environment));
   UT_ASSERT_EQ_UINT(1, ut_calls);
}

static const UTTestCase ut_cases[] = {
   {"delegate", delegates_to_the_internal_spawn_path},
   {"no extra arguments", supplies_only_the_program_name_for_null_arguments}
};
