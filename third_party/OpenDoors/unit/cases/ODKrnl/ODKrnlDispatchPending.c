#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_ODMutexLock
#define UT_CUSTOM_MOCK_ODMutexUnlock
#define UT_CUSTOM_MOCK_ODKrnlForceOpenDoorsShutdown
#define UT_CUSTOM_MOCK_ODKrnlChatMode
#define UT_CUSTOM_MOCK_ODKrnlEndChatMode
#define UT_CUSTOM_MOCK_ODKrnlRefreshUIState
#define UT_CUSTOM_MOCK_ODKrnlAdjustedTime
#define UT_CUSTOM_MOCK_od_exit
#define UT_CUSTOM_MOCK_free

static BOOL ut_refresh;
static unsigned ut_refresh_failures;
static unsigned ut_force_calls;
static unsigned ut_chat_start_calls;
static unsigned ut_freed_at_start;
static BOOL ut_kernel_active_at_start;
static BOOL ut_exit_in_chat;
static unsigned ut_chat_end_calls;
static unsigned ut_free_calls;
static BYTE ut_reason;
static unsigned ut_exit_calls;
static INT ut_exit_error;
static BOOL ut_exit_term;
static tODUIChange ut_changes[8];

static INT utm_ODKrnlAdjustedTime(INT balance, INT minutes)
{
   ut_mock_called(1);
   UT_ASSERT_EQ_INT(od_control.user_timelimit, balance);
   if(balance == 10 && minutes == -20) return 0;
   if(balance == 10 && minutes == 2000) return 1440;
   if(balance == 10 && minutes == 2) return 12;
   if(balance == 2000 && minutes == -5) return 1995;
   UT_ASSERT_EQ_INT(OD_TIMELIMIT_MAX, balance);
   UT_ASSERT(minutes == 5 || minutes == -1);
   return minutes == 5 ? OD_TIMELIMIT_MAX : 32766;
}

void utm_ODMutexLock(tODMutex *mutex) { UT_ASSERT_EQ_PTR(&KernelStateLock, mutex); }
void utm_ODMutexUnlock(tODMutex *mutex) { UT_ASSERT_EQ_PTR(&KernelStateLock, mutex); }
void utm_ODKrnlForceOpenDoorsShutdown(BYTE reason) { ++ut_force_calls; ut_reason = reason; }
void utm_ODKrnlChatMode(void)
{
   ++ut_chat_start_calls;
   ut_freed_at_start = ut_free_calls;
   ut_kernel_active_at_start = bKernelActive;
   UT_ASSERT(!(nKrnlFuncPending & KERNEL_FUNC_CHATTOGGLE));
   od_control.od_chat_active = TRUE;
   if(ut_exit_in_chat) eODLifecycleState = kODLifecycleExitPending;
}
void utm_ODKrnlEndChatMode(void) { ++ut_chat_end_calls; od_control.od_chat_active = FALSE; }
BOOL utm_ODKrnlRefreshUIState(void)
{
   UT_ASSERT_EQ_INT(kODLifecycleActive, eODLifecycleState);
   if(ut_refresh_failures != 0) { --ut_refresh_failures; return(FALSE); }
   return(ut_refresh);
}
void utm_free(void *memory) { (void)memory; ++ut_free_calls; }
void ODCALL utm_od_exit(INT error_level, BOOL term_call)
{
   ++ut_exit_calls; ut_exit_error = error_level; ut_exit_term = term_call;
   eODLifecycleState = kODLifecycleExitPending;
}

static void reset_pending(void)
{
   memset(&od_control, 0, sizeof(od_control));
   memset(ut_changes, 0, sizeof(ut_changes));
   bKernelStateLockInitialized = TRUE;
   bKernelActive = FALSE;
   ut_exit_in_chat = FALSE;
   nKrnlFuncPending = 0;
   pPendingUIHead = pPendingUITail = NULL;
   ut_refresh = TRUE;
   ut_refresh_failures = 0;
   ut_force_calls = ut_chat_start_calls = ut_chat_end_calls = ut_free_calls = 0;
   ut_reason = 0;
   bODInitialized = TRUE;
   eODLifecycleState = kODLifecycleActive;
   ut_exit_calls = 0;
   od_control.user_timelimit = 10;
   od_control.user_security = 50;
}

static void append_change(unsigned index, tODUIChangeType type, BOOL value,
   INT number, BYTE reason)
{
   tODUIChange *change = &ut_changes[index];
   change->Type = type; change->bValue = value; change->nValue = number;
   change->btReason = reason; change->pNext = NULL;
   if(pPendingUITail == NULL) pPendingUIHead = change;
   else pPendingUITail->pNext = change;
   pPendingUITail = change;
}

static void rejects_uninitialized_dispatch(void)
{
   reset_pending(); bKernelStateLockInitialized = FALSE;
   utt_ODKrnlDispatchPending(FALSE); UT_ASSERT_EQ_UINT(0, ut_free_calls);
   reset_pending(); utt_ODKrnlDispatchPending(FALSE);
   UT_ASSERT_EQ_UINT(0, ut_free_calls);
   reset_pending(); ut_refresh_failures = 1;
   utt_ODKrnlDispatchPending(FALSE); UT_ASSERT_EQ_UINT(0, ut_free_calls);
}

static void applies_fifo_changes_in_order(void)
{
   reset_pending();
   append_change(0, kODUIChangeKeyboard, TRUE, 0, 0);
   append_change(1, kODUIChangeSysopNext, TRUE, 0, 0);
   append_change(2, kODUIChangeInactivity, TRUE, 0, 0);
   append_change(3, kODUIChangeTime, FALSE, -20, 0);
   append_change(4, kODUIChangeChat, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(FALSE);
   UT_ASSERT(od_control.od_user_keyboard_on);
   UT_ASSERT(od_control.sysop_next);
   UT_ASSERT(od_control.od_disable_inactivity);
   UT_ASSERT_EQ_INT(0, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(1, ut_chat_start_calls);
   UT_ASSERT_EQ_UINT(5, ut_free_calls);

   reset_pending(); od_control.od_chat_active = TRUE;
   append_change(0, kODUIChangeChat, FALSE, 0, 0);
   append_change(1, kODUIChangeTime, FALSE, 2000, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_chat_end_calls);
   UT_ASSERT_EQ_INT(OD_MAX_USER_TIME_MINUTES, od_control.user_timelimit);

   reset_pending(); od_control.od_chat_active = TRUE;
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   append_change(1, kODUIChangeChat, FALSE, 0, 0);
   append_change(2, kODUIChangeChat, FALSE, 0, 0);
   append_change(3, (tODUIChangeType)99, FALSE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_chat_end_calls);
}

static void adjusts_large_live_balances(void)
{
   reset_pending();
   od_control.user_timelimit = OD_TIMELIMIT_MAX;
   append_change(0, kODUIChangeTime, FALSE, 5, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(OD_TIMELIMIT_MAX, od_control.user_timelimit);

   append_change(0, kODUIChangeTime, FALSE, -1, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(32766, od_control.user_timelimit);

   reset_pending();
   od_control.user_timelimit = 2000;
   append_change(0, kODUIChangeTime, FALSE, -5, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(1995, od_control.user_timelimit);
   UT_ASSERT_EQ_UINT(3, ut_mock_count(1));
}

static void applies_lockout_and_shutdown(void)
{
   reset_pending();
   append_change(0, kODUIChangeLockout, FALSE, 0, 7);
   append_change(1, kODUIChangeShutdown, FALSE, 0, 8);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(0, od_control.user_security);
   UT_ASSERT_EQ_UINT(2, ut_force_calls);
   UT_ASSERT_EQ_UINT(8, ut_reason);

   reset_pending(); bODInitialized = FALSE;
   append_change(0, kODUIChangeKeyboard, TRUE, 0, 0);
   append_change(1, kODUIChangeSysopNext, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(2, ut_free_calls);

   reset_pending(); bODInitialized = FALSE;
   append_change(0, kODUIChangeKeyboard, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_free_calls);
}

static void applies_a_direct_exit_and_discards_later_changes(void)
{
   reset_pending();
   append_change(0, kODUIChangeExit, FALSE, 23, TRUE);
   append_change(1, kODUIChangeKeyboard, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_exit_calls);
   UT_ASSERT_EQ_INT(23, ut_exit_error);
   UT_ASSERT_EQ_INT(TRUE, ut_exit_term);
   UT_ASSERT(!od_control.od_user_keyboard_on);
   UT_ASSERT_EQ_UINT(2, ut_free_calls);
}

static void defers_gui_chat_but_processes_other_commands(void)
{
   reset_pending();
   bDeferOutput = TRUE;
   nKrnlFuncPending = 0;
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   append_change(1, kODUIChangeTime, FALSE, 2, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(0, ut_chat_start_calls);
   UT_ASSERT_EQ_INT(KERNEL_FUNC_CHATTOGGLE, nKrnlFuncPending);
   UT_ASSERT_EQ_INT(12, od_control.user_timelimit);
   append_change(0, kODUIChangeChat, FALSE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(0, nKrnlFuncPending);
   UT_ASSERT_EQ_UINT(0, ut_chat_end_calls);
   bDeferOutput = FALSE;

   /* A stop/start pair supersedes a start still pending at resume. */
   reset_pending();
   nKrnlFuncPending = KERNEL_FUNC_CHATTOGGLE | KERNEL_FUNC_SHELL;
   append_change(0, kODUIChangeChat, FALSE, 0, 0);
   append_change(1, kODUIChangeChat, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_chat_start_calls);
   UT_ASSERT_EQ_INT(KERNEL_FUNC_SHELL, nKrnlFuncPending);
}

static void drains_commands_before_entering_blocking_chat(void)
{
   reset_pending();
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   append_change(1, kODUIChangeChat, FALSE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(0, ut_chat_start_calls);
   UT_ASSERT_EQ_UINT(2, ut_free_calls);

   reset_pending();
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   append_change(1, kODUIChangeExit, FALSE, 23, TRUE);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(0, ut_chat_start_calls);
   UT_ASSERT_EQ_UINT(1, ut_exit_calls);

   reset_pending();
   bKernelActive = TRUE;
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   append_change(1, kODUIChangeKeyboard, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(1, ut_chat_start_calls);
   UT_ASSERT_EQ_UINT(2, ut_freed_at_start);
   UT_ASSERT(!ut_kernel_active_at_start);
   UT_ASSERT(bKernelActive);

   reset_pending();
   ut_exit_in_chat = TRUE;
   append_change(0, kODUIChangeChat, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_INT(kODLifecycleExitPending, eODLifecycleState);
   UT_ASSERT(!bKernelActive);

   reset_pending();
   od_control.od_chat_active = TRUE;
   append_change(0, kODUIChangeChat, FALSE, 0, 0);
   append_change(1, kODUIChangeChat, TRUE, 0, 0);
   utt_ODKrnlDispatchPending(TRUE);
   UT_ASSERT_EQ_UINT(0, ut_chat_start_calls);
   UT_ASSERT(od_control.od_chat_active);
}

static const UTTestCase ut_cases[] = {
   {"chat batch", drains_commands_before_entering_blocking_chat},
   {"deferred GUI chat", defers_gui_chat_but_processes_other_commands},
   {"initialization", rejects_uninitialized_dispatch},
   {"FIFO", applies_fifo_changes_in_order},
   {"large time balance", adjusts_large_live_balances},
   {"shutdown", applies_lockout_and_shutdown},
   {"direct exit", applies_a_direct_exit_and_discards_later_changes}
};
#else
static void has_no_pending_ui_work(void)
{ utt_ODKrnlDispatchPending(FALSE); utt_ODKrnlDispatchPending(TRUE); UT_ASSERT(TRUE); }
static const UTTestCase ut_cases[] = {{"no UI queue", has_no_pending_ui_work}};
#endif
