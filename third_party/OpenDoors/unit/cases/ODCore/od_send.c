#define UT_CUSTOM_MOCK_od_init
#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
#define UT_CUSTOM_MOCK_ODSyncAPICheckpoint
#define UT_CUSTOM_MOCK_ODSyncAPIRelease
#define UT_CUSTOM_MOCK_ODSyncAPIReacquire
#define UT_CUSTOM_MOCK_ODTimerStart
#define UT_CUSTOM_MOCK_ODTimerLeft
#define UT_CUSTOM_MOCK_ODTimerElapsed
#define UT_CUSTOM_MOCK_ODComSendSome
#define UT_CUSTOM_MOCK_od_sleep

static const BYTE ut_data[] = {0xff, 0, 'a', 'b'};
static int counts[5], attempts, ut_offset, checks, sleeps, depth, starts;
static int failure, expire_on_write;
static tODMilliSec left, delay;
static tODTimer *deadline;
static BOOL active, due, init_ok;
void ODCALL utm_od_init(void) { bODInitialized = init_ok; }
void utm_ODSyncAPIEntry(void) { ++depth; }
void utm_ODSyncAPIExit(void) { UT_ASSERT_EQ_INT(1, depth); --depth; }
unsigned utm_ODSyncAPIRelease(void) { UT_ASSERT_EQ_INT(1, depth); depth = 0; return 1; }
void utm_ODSyncAPIReacquire(unsigned level) { UT_ASSERT_EQ_UINT(1, level); depth = 1; }
BOOL utm_ODSyncAPICheckpoint(void)
{
   UT_ASSERT_EQ_INT(1, depth); ++checks; due = FALSE; return active;
}
void utm_ODTimerStart(tODTimer *timer, tODMilliSec duration)
{
   UT_ASSERT_EQ_UINT(left, duration);
   deadline = timer; ++starts;
}
tODMilliSec utm_ODTimerLeft(tODTimer *timer)
{
   UT_ASSERT_EQ_PTR(deadline, timer); return left;
}
BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT_EQ_PTR(&RunKernelTimer, timer); return due;
}
void ODCALL utm_od_sleep(tODMilliSec ms)
{
   UT_ASSERT(ms > 0 && ms <= 10); UT_ASSERT(ms <= left);
   delay = ms; left -= ms; ++sleeps; due = TRUE;
}
tODResult utm_ODComSendSome(tPortHandle port, const BYTE *buf, INT size, INT *sent)
{
   UT_ASSERT_EQ_PTR(hSerialPort, port);
   UT_ASSERT_EQ_PTR(ut_data + ut_offset, buf); UT_ASSERT_EQ_INT(4 - ut_offset, size);
   UT_ASSERT_EQ_INT(0, depth);
   UT_ASSERT(attempts < 5);
   if(attempts >= 5) { *sent = 0; return kODRCGeneralFailure; }
   *sent = counts[attempts++];
   ut_offset += *sent;
   if(expire_on_write) left = 0;
   if(attempts == failure) return kODRCGeneralFailure;
   if(failure == -1) return kODRCUnsupported;
   return kODRCSuccess;
}

static void reset_send(void)
{
   attempts = ut_offset = checks = sleeps = depth = starts = failure = 0;
   memset(counts, 0, sizeof(counts));
   active = init_ok = bODInitialized = TRUE; due = FALSE;
   od_control.baud = 9600; hSerialPort = (tPortHandle)1;
   eODLifecycleState = kODLifecycleActive;
   left = 13; expire_on_write = 0;
}
static void validates_session_and_arguments(void)
{
   INT n = 10;
   reset_send(); bODInitialized = init_ok = FALSE;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(0, n);
   reset_send(); eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 0));
   reset_send();
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, NULL, 0));
   UT_ASSERT_EQ_INT(ERR_PARAMETER, od_control.od_error);
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(NULL, 1, &n, 0));
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, -1, &n, 0));
   UT_ASSERT_EQ_INT(OD_SEND_OK, utt_od_send(NULL, 0, &n, 0));
   UT_ASSERT_EQ_INT(0, n);
   od_control.baud = 0;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(ERR_NOREMOTE, od_control.od_error);
   UT_ASSERT_EQ_INT(0, attempts); UT_ASSERT_EQ_INT(0, depth);
}
static void poll_and_resume(void)
{
   INT n;
   reset_send(); counts[0] = 2; counts[1] = 2;
   UT_ASSERT_EQ_INT(OD_SEND_TIMEOUT, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(2, n); UT_ASSERT_EQ_INT(0, sleeps);
   UT_ASSERT_EQ_INT(OD_SEND_OK, utt_od_send(ut_data + n, 4 - n, &n, 0));
   UT_ASSERT_EQ_INT(2, n); UT_ASSERT_EQ_INT(0, depth);
   reset_send();
   UT_ASSERT_EQ_INT(OD_SEND_TIMEOUT, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(0, n); UT_ASSERT_EQ_INT(1, attempts);
}
static void one_budget_for_all_retries(void)
{
   INT n;
   reset_send(); counts[0] = 1; counts[2] = 2;
   UT_ASSERT_EQ_INT(OD_SEND_TIMEOUT, utt_od_send(ut_data, 4, &n, 13));
   UT_ASSERT_EQ_INT(3, n); UT_ASSERT_EQ_INT(1, starts);
   UT_ASSERT_EQ_INT(2, sleeps); UT_ASSERT_EQ_UINT(3, delay);
   UT_ASSERT_EQ_INT(4, attempts); UT_ASSERT(checks > 0);
   UT_ASSERT_EQ_INT(0, depth);
   reset_send(); expire_on_write = 1;
   UT_ASSERT_EQ_INT(OD_SEND_TIMEOUT, utt_od_send(ut_data, 4, &n, 13));
   UT_ASSERT_EQ_INT(0, sleeps);
   reset_send(); counts[1] = 4;
   UT_ASSERT_EQ_INT(OD_SEND_OK, utt_od_send(ut_data, 4, &n, 13));
   UT_ASSERT_EQ_INT(4, n);
}
static void services_unlimited_wait_and_stops_on_shutdown(void)
{
   INT n;
   reset_send(); bODInitialized = FALSE; counts[1] = 4;
   UT_ASSERT_EQ_INT(OD_SEND_OK, utt_od_send(ut_data, 4, &n, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT(4, n); UT_ASSERT_EQ_INT(1, checks);
   reset_send(); counts[0] = 1; active = FALSE;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(2, attempts);
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_INT(0, depth);
}
static void preserves_progress_on_failure(void)
{
   INT n;
   reset_send(); counts[0] = 2; failure = 2;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 13));
   UT_ASSERT_EQ_INT(2, n); UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   reset_send(); counts[0] = -1;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(0, n);
   reset_send(); counts[0] = 5;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 0));
   UT_ASSERT_EQ_INT(0, n);
   reset_send(); failure = -1;
   UT_ASSERT_EQ_INT(OD_SEND_ERROR, utt_od_send(ut_data, 4, &n, 13));
   UT_ASSERT_EQ_INT(ERR_UNSUPPORTED, od_control.od_error);
}
static const UTTestCase ut_cases[] = {
   {"guards", validates_session_and_arguments},
   {"poll and resume", poll_and_resume},
   {"deadline", one_budget_for_all_retries},
   {"session timers", services_unlimited_wait_and_stops_on_shutdown},
   {"failure", preserves_progress_on_failure}
};
