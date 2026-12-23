static void sets_each_direction_before_startup(void)
{
   int mode;
   eODLifecycleState = kODLifecycleNeverStarted;
   for(mode = 0; mode <= 3; ++mode)
   {
      UT_ASSERT(utt_od_set_telnet_binary_fallback(mode & 1, mode & 2));
      UT_ASSERT_EQ_INT(mode, nODTelnetBinary);
   }
}

static void refuses_late_changes(void)
{
   eODLifecycleState = kODLifecycleInitializing;
   nODTelnetBinary = 2;
   UT_ASSERT(!utt_od_set_telnet_binary_fallback(TRUE, FALSE));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_INT(2, nODTelnetBinary);
}

static const UTTestCase ut_cases[] = {
   {"directions", sets_each_direction_before_startup},
   {"lifecycle", refuses_late_changes}
};
