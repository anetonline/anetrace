#define UT_CUSTOM_MOCK_memcpy
#ifdef OD_THREAD_SUPPORT
#define UT_CUSTOM_MOCK_ODPlatGetWindowsSubsystem
#define UT_CUSTOM_MOCK_ODMutexLock
#define UT_CUSTOM_MOCK_ODMutexUnlock
#define UT_CUSTOM_MOCK_ODSemaphoreDown
#define UT_CUSTOM_MOCK_ODSemaphoreUp
#define UT_CUSTOM_MOCK_ODTimerElapsed
#define UT_CUSTOM_MOCK_ODTimerLeft
#define UT_CUSTOM_MOCK_ODTimerStart
#define UT_CUSTOM_MOCK_od_kernel
#define UT_CUSTOM_MOCK_od_sleep
#else
#define UT_CUSTOM_MOCK_ODTimerElapsed
#define UT_CUSTOM_MOCK_ODTimerLeft
#define UT_CUSTOM_MOCK_ODTimerStart
#define UT_CUSTOM_MOCK_od_kernel
#define UT_CUSTOM_MOCK_od_sleep
#endif

#include "common.h"

static tODMilliSec ut_kernel_wait;
static unsigned ut_copy_calls;
static unsigned ut_exit_on_kernel;
static unsigned ut_expire_on_kernel;

void *utm_memcpy(void *output, const void *input, size_t size)
{
   unsigned char *destination = output;
   const unsigned char *source = input;
   size_t index;
   UT_ASSERT_EQ_UINT(sizeof(tQueuedEvent), size);
   for(index = 0; index < size; ++index) destination[index] = source[index];
   ++ut_copy_calls;
   return output;
}

#ifdef OD_THREAD_SUPPORT
static tODResult ut_semaphore_result;
static tODMilliSec ut_seen_timeout;
static tODMilliSec ut_timer_left;
static tODWindowsSubsystem ut_subsystem;
static BOOL ut_timer_elapsed;
static unsigned ut_semaphore_calls;
static unsigned ut_semaphore_success_call;
static unsigned ut_restored;
static unsigned ut_locks;
static unsigned ut_unlocks;
static unsigned ut_kernel_calls;
static unsigned ut_sleep_calls;
static unsigned ut_timer_start_calls;
static unsigned ut_timer_elapsed_calls;
static unsigned ut_timer_left_calls;

tODWindowsSubsystem utm_ODPlatGetWindowsSubsystem(void)
{
   return(ut_subsystem);
}

tODResult utm_ODSemaphoreDown(tODSemaphoreHandle semaphore,
   tODMilliSec timeout)
{
   UT_ASSERT(semaphore == ut_queue.hItemCountSemaphore);
   ++ut_semaphore_calls;
   ut_seen_timeout = timeout;
   if(ut_semaphore_success_call != 0
      && ut_semaphore_calls == ut_semaphore_success_call)
      return(kODRCSuccess);
   return ut_semaphore_result;
}

void utm_ODSemaphoreUp(tODSemaphoreHandle semaphore, INT count)
{
   UT_ASSERT(semaphore == ut_queue.hItemCountSemaphore);
   UT_ASSERT_EQ_INT(1, count);
   ++ut_restored;
}

void utm_ODTimerStart(tODTimer *timer, tODMilliSec timeout)
{
   UT_ASSERT(timer != NULL); UT_ASSERT(timeout == 100 || timeout == 123);
   ++ut_timer_start_calls;
}
BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT(timer != NULL); ++ut_timer_elapsed_calls;
   return(ut_timer_elapsed);
}
tODMilliSec utm_ODTimerLeft(tODTimer *timer)
{
   UT_ASSERT(timer != NULL); ++ut_timer_left_calls;
   return(ut_timer_left);
}
void ODCALL utm_od_kernel(void)
{
   ut_kernel_wait = ODMaxMSToWait;
   ++ut_kernel_calls;
   if(ut_kernel_calls == ut_expire_on_kernel) ut_timer_elapsed = TRUE;
   if(ut_kernel_calls == ut_exit_on_kernel)
      eODLifecycleState = kODLifecycleTerminal;
}
void ODCALL utm_od_sleep(tODMilliSec milliseconds)
{
   UT_ASSERT_EQ_UINT(0, milliseconds); ++ut_sleep_calls;
}

static void reset_threaded_wait(void)
{
   eODLifecycleState = kODLifecycleActive;
   od_control.baud = 0;
   od_control.od_com_method = COM_SOCKET;
   ut_subsystem = kODWindowsSubsystemGUI;
   ut_semaphore_result = kODRCTimeout;
   ut_semaphore_calls = ut_semaphore_success_call = 0;
   ut_restored = ut_expire_on_kernel = 0;
   ut_kernel_calls = ut_sleep_calls = 0;
   ut_exit_on_kernel = 0;
   ut_timer_start_calls = ut_timer_elapsed_calls = ut_timer_left_calls = 0;
   ut_timer_elapsed = FALSE; ut_timer_left = 25;
   ut_copy_calls = ut_locks = ut_unlocks = 0;
}

void utm_ODMutexLock(tODMutex *mutex)
{
   UT_ASSERT_EQ_PTR(&ut_queue.QueueMutex, mutex);
   ++ut_locks;
}

void utm_ODMutexUnlock(tODMutex *mutex)
{
   UT_ASSERT_EQ_PTR(&ut_queue.QueueMutex, mutex);
   ++ut_unlocks;
}

static void reports_semaphore_timeout(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_threaded_wait();
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 123));
   UT_ASSERT_EQ_INT(123, ut_seen_timeout);
   UT_ASSERT_EQ_INT(0, ut_copy_calls);
   UT_ASSERT_EQ_INT(0, ut_locks);
   UT_ASSERT_EQ_INT(0, ut_unlocks);
}

static void removes_event_after_semaphore_wait(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 3);
   ut_events[3].EventType = EVENT_EXTENDED_KEY;
   ut_events[3].bFromRemote = TRUE;
   ut_events[3].chKeyPress = 'q';
   output.btFlags = 0xff;
   output.dwCodePoint = 0xffffffffUL;
   reset_threaded_wait();
   ut_semaphore_result = kODRCSuccess;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT('q', output.chKeyPress);
   UT_ASSERT_EQ_INT(EVENT_EXTENDED_KEY, output.EventType);
   UT_ASSERT(output.bFromRemote);
   UT_ASSERT(output.dwCodePoint == 0);
   UT_ASSERT_EQ_UINT(0, output.btFlags);
   UT_ASSERT_EQ_INT(0, ut_queue.nOutIndex);
   UT_ASSERT_EQ_INT(1, ut_copy_calls);
   UT_ASSERT_EQ_INT(1, ut_locks);
   UT_ASSERT_EQ_INT(1, ut_unlocks);
}

static void console_wait_polls_the_cooperative_kernel(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 1, 0);
   ut_events[0].EventType = EVENT_CHARACTER;
   ut_events[0].chKeyPress = 'c';
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   ut_semaphore_success_call = 2;

   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT('c', output.chKeyPress);
   UT_ASSERT_EQ_UINT(2, ut_semaphore_calls);
   UT_ASSERT_EQ_UINT(0, ut_seen_timeout);
   UT_ASSERT_EQ_UINT(1, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(0, ut_sleep_calls);
   UT_ASSERT_EQ_UINT(1, ut_locks);
   UT_ASSERT_EQ_UINT(1, ut_unlocks);
}

static void console_wait_continues_during_initialization(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 1, 0);
   ut_events[0].EventType = EVENT_CHARACTER;
   ut_events[0].chKeyPress = 'i';
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   eODLifecycleState = kODLifecycleInitializing;
   ut_semaphore_success_call = 3;

   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT('i', output.chKeyPress);
   UT_ASSERT_EQ_UINT(3, ut_semaphore_calls);
   UT_ASSERT_EQ_UINT(2, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(1, ut_sleep_calls);
}

static void shutdown_stops_semaphore_polling(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   unsigned call;

   for(call = 1; call <= 2; ++call)
   {
      reset_threaded_wait();
      ut_subsystem = kODWindowsSubsystemConsole;
      ut_exit_on_kernel = call;
      UT_ASSERT_EQ_INT(kODRCGeneralFailure,
         utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
      UT_ASSERT_EQ_UINT(call, ut_semaphore_calls);
      UT_ASSERT_EQ_UINT(call, ut_kernel_calls);
      UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
      UT_ASSERT_EQ_UINT(0, ut_locks);
      UT_ASSERT_EQ_UINT(0, ut_copy_calls);
   }
}

static void console_wait_handles_timeout_and_lifecycle_paths(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);

   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_UINT(0, ut_semaphore_calls);
   UT_ASSERT_EQ_UINT(0, ut_kernel_calls);

   handle = ut_queue_handle(4, 0, 0);
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 0));

   handle = ut_queue_handle(4, 0, 0);
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   ut_timer_elapsed = TRUE;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_timer_start_calls);
   UT_ASSERT_EQ_UINT(1, ut_timer_elapsed_calls);
}

static void console_finite_wait_uses_the_remaining_period(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 1, 0);
   ut_events[0].chKeyPress = 'z';
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   ut_timer_left = 0;
   ut_semaphore_success_call = 3;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(0, ut_copy_calls);
   UT_ASSERT_EQ_UINT(1, ut_timer_left_calls);
   UT_ASSERT_EQ_UINT(0, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);

   handle = ut_queue_handle(4, 1, 0);
   ut_events[0].chKeyPress = 'p';
   reset_threaded_wait();
   ut_subsystem = kODWindowsSubsystemConsole;
   ut_timer_left = 25;
   ut_semaphore_success_call = 3;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_timer_left_calls);
   UT_ASSERT_EQ_UINT(25, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
}

static void leaves_late_input_queued(void)
{
   unsigned call;
   tODInputEvent output;
   tODInQueueHandle handle;
   for(call = 1; call <= 2; ++call)
   {
      handle = ut_queue_handle(4, 1, 0);
      reset_threaded_wait();
      od_control.baud = 38400;
      ut_expire_on_kernel = call;
      ut_semaphore_success_call = call + 1;
      UT_ASSERT_EQ_INT(kODRCTimeout, utt_ODInQueueGetNextEvent(handle, &output, 100));
      UT_ASSERT_EQ_UINT(0, ut_copy_calls);
      UT_ASSERT_EQ_UINT(0, ut_queue.nOutIndex);
   }
   handle = ut_queue_handle(4, 1, 0);
   reset_threaded_wait();
   ut_semaphore_result = kODRCSuccess;
   ut_timer_elapsed = TRUE;
   UT_ASSERT_EQ_INT(kODRCTimeout, utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_restored);
   UT_ASSERT_EQ_UINT(0, ut_copy_calls);
   ut_timer_elapsed = FALSE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_copy_calls);
   UT_ASSERT_EQ_UINT(1, ut_restored);
}

static void remote_wait_uses_port_readiness(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 1, 0);
   reset_threaded_wait();
   od_control.baud = 9600;
   od_control.od_com_method = COM_SOCKET;
   ut_semaphore_success_call = 3;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(25, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ut_sleep_calls);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);

   handle = ut_queue_handle(4, 1, 0);
   reset_threaded_wait();
   od_control.baud = 9600;
   od_control.od_com_method = COM_DOOR32;
   ut_subsystem = kODWindowsSubsystemConsole;
   ut_semaphore_success_call = 3;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_UINT(250, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ut_sleep_calls);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);

   reset_threaded_wait();
   od_control.baud = 9600;
   od_control.od_com_method = COM_WIN32;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(100, ut_seen_timeout);
}

static const UTTestCase ut_cases[] = {
   {"remote readiness", remote_wait_uses_port_readiness},
   {"late input", leaves_late_input_queued},
   {"semaphore timeout", reports_semaphore_timeout},
   {"threaded dequeue", removes_event_after_semaphore_wait},
   {"console cooperative wait", console_wait_polls_the_cooperative_kernel},
   {"console initialization wait", console_wait_continues_during_initialization},
   {"shutdown during polling", shutdown_stops_semaphore_polling},
   {"console timeout paths", console_wait_handles_timeout_and_lifecycle_paths},
   {"console finite wait", console_finite_wait_uses_the_remaining_period}
};

#else

static BOOL ut_timer_elapsed;
static tODMilliSec ut_timer_left;
static unsigned ut_timer_starts;
static unsigned ut_elapsed_calls;
static unsigned ut_left_calls;
static unsigned ut_sleep_calls;
static unsigned ut_kernel_calls;
static unsigned ut_enqueue_on_kernel;

void utm_ODTimerStart(tODTimer *timer, tODMilliSec timeout)
{
   UT_ASSERT(timer != NULL);
   UT_ASSERT_EQ_INT(100, timeout);
   ++ut_timer_starts;
}

BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT(timer != NULL);
   ++ut_elapsed_calls;
   return ut_timer_elapsed;
}

tODMilliSec utm_ODTimerLeft(tODTimer *timer)
{
   UT_ASSERT(timer != NULL);
   ++ut_left_calls;
   return ut_timer_left;
}

void ODCALL utm_od_sleep(tODMilliSec milliseconds)
{
   UT_ASSERT_EQ_INT(0, milliseconds);
   ++ut_sleep_calls;
}

void ODCALL utm_od_kernel(void)
{
   ut_kernel_wait = ODMaxMSToWait;
   ++ut_kernel_calls;
   if(ut_kernel_calls == ut_enqueue_on_kernel)
      ut_queue.nInIndex = 1;
   if(ut_kernel_calls == ut_expire_on_kernel) ut_timer_elapsed = TRUE;
   if(ut_kernel_calls == ut_exit_on_kernel)
      eODLifecycleState = kODLifecycleTerminal;
}

static void reset_wait_mocks(void)
{
   eODLifecycleState = kODLifecycleActive;
#ifdef ODPLAT_NIX
   od_control.baud = 0;
#endif
   ut_timer_elapsed = FALSE;
   ut_timer_left = 50;
   ut_timer_starts = 0;
   ut_elapsed_calls = 0;
   ut_left_calls = 0;
   ut_sleep_calls = 0;
   ut_kernel_calls = 0;
   ut_enqueue_on_kernel = 0;
   ut_expire_on_kernel = 0;
   ut_exit_on_kernel = 0;
   ut_copy_calls = 0;
}

static void an_inactive_session_aborts_the_wait(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   eODLifecycleState = kODLifecycleExitPending;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_UINT(0, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(0, ut_sleep_calls);
}

static void shutdown_prevents_dequeue_after_kernel(void)
{
   tODInputEvent output;
   tODInQueueHandle handle;
   unsigned call;

   for(call = 1; call <= 2; ++call)
   {
      handle = ut_queue_handle(4, 0, 0);
      reset_wait_mocks();
      ut_exit_on_kernel = ut_enqueue_on_kernel = call;
      UT_ASSERT_EQ_INT(kODRCGeneralFailure,
         utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
      UT_ASSERT_EQ_UINT(call, ut_kernel_calls);
      UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
      UT_ASSERT_EQ_UINT(0, ut_copy_calls);
      UT_ASSERT_EQ_INT(0, ut_queue.nOutIndex);
   }
}

static void initializing_session_continues_waiting(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   eODLifecycleState = kODLifecycleInitializing;
   ut_events[0].chKeyPress = 'i';
   ut_enqueue_on_kernel = 2;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT('i', output.chKeyPress);
   UT_ASSERT_EQ_UINT(1, ut_sleep_calls);
   UT_ASSERT_EQ_UINT(2, ut_kernel_calls);
}

static void removes_immediately_waiting_event_and_wraps(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 3);
   ut_events[3].EventType = EVENT_EXTENDED_KEY;
   ut_events[3].bFromRemote = TRUE;
   ut_events[3].chKeyPress = 'q';
   output.btFlags = 0xff;
   output.dwCodePoint = 0xffffffffUL;
   reset_wait_mocks();
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, 0));
   UT_ASSERT_EQ_INT('q', output.chKeyPress);
   UT_ASSERT_EQ_INT(EVENT_EXTENDED_KEY, output.EventType);
   UT_ASSERT(output.bFromRemote);
   UT_ASSERT(output.dwCodePoint == 0);
   UT_ASSERT_EQ_UINT(0, output.btFlags);
   UT_ASSERT_EQ_INT(0, ut_queue.nOutIndex);
   UT_ASSERT_EQ_INT(0, ut_kernel_calls);
}

static void zero_timeout_checks_kernel_once(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 0));
   UT_ASSERT_EQ_INT(1, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(0, ut_kernel_wait);
   UT_ASSERT_EQ_INT(0, ut_sleep_calls);
}

static void finite_timeout_can_expire(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   ut_timer_elapsed = TRUE;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_INT(1, ut_timer_starts);
   UT_ASSERT_EQ_INT(1, ut_elapsed_calls);
   UT_ASSERT_EQ_INT(0, ut_sleep_calls);
}

static void finite_wait_uses_only_the_remaining_period(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   ut_events[0].chKeyPress = 'a';
   ut_enqueue_on_kernel = 2;
   ut_timer_left = 0;
   UT_ASSERT_EQ_INT(kODRCTimeout,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_UINT(1, ut_kernel_calls);
   UT_ASSERT_EQ_UINT(0, ut_copy_calls);
   UT_ASSERT_EQ_UINT(0, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
   UT_ASSERT_EQ_INT(1, ut_left_calls);
   UT_ASSERT_EQ_INT(1, ut_sleep_calls);

   handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
#ifdef ODPLAT_NIX
   od_control.baud = 9600;
#endif
   ut_events[0].chKeyPress = 'b';
   ut_enqueue_on_kernel = 2;
   ut_timer_left = 25;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, 100));
   UT_ASSERT_EQ_INT('b', output.chKeyPress);
   UT_ASSERT_EQ_UINT(25, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
#ifdef ODPLAT_NIX
   UT_ASSERT_EQ_UINT(0, ut_sleep_calls);
#endif
   UT_ASSERT_EQ_INT(1, ut_left_calls);
}

static void leaves_late_input_queued(void)
{
   unsigned call;
   tODInputEvent output;
   tODInQueueHandle handle;
   for(call = 1; call <= 2; ++call)
   {
      handle = ut_queue_handle(4, 0, 0);
      reset_wait_mocks();
      ut_events[0].chKeyPress = 'K';
      ut_expire_on_kernel = ut_enqueue_on_kernel = call;
      UT_ASSERT_EQ_INT(kODRCTimeout, utt_ODInQueueGetNextEvent(handle, &output, 100));
      UT_ASSERT_EQ_UINT(0, ut_copy_calls);
      UT_ASSERT_EQ_INT(0, ut_queue.nOutIndex);
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODInQueueGetNextEvent(handle, &output, 0));
      UT_ASSERT_EQ_INT('K', output.chKeyPress);
      UT_ASSERT_EQ_UINT(1, ut_copy_calls);
   }
}

static void unlimited_wait_uses_kernel_period(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 0, 0);
   reset_wait_mocks();
   ut_events[0].chKeyPress = 'u';
   ut_enqueue_on_kernel = 2;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODInQueueGetNextEvent(handle, &output, OD_NO_TIMEOUT));
   UT_ASSERT_EQ_INT('u', output.chKeyPress);
   UT_ASSERT_EQ_UINT(250, ut_kernel_wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
   UT_ASSERT_EQ_INT(0, ut_timer_starts);
   UT_ASSERT_EQ_INT(0, ut_elapsed_calls);
   UT_ASSERT_EQ_INT(0, ut_left_calls);
   UT_ASSERT_EQ_INT(1, ut_sleep_calls);
}

#ifdef ODPLAT_NIX
#define UT_CUSTOM_MOCK_ODStdioEOF
static BOOL ut_eof;
BOOL utm_ODStdioEOF(void) { return ut_eof; }
static void drains_queued_keys_before_eof(void)
{
   tODInputEvent output;
   tODInQueueHandle handle = ut_queue_handle(4, 1, 0);
   reset_wait_mocks();
   od_control.baud = 9600;
   ut_eof = TRUE;
   ut_events[0].chKeyPress = 'X';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODInQueueGetNextEvent(handle, &output, 0));
   UT_ASSERT_EQ_INT('X', output.chKeyPress);
   UT_ASSERT_EQ_INT(kODRCEndOfFile, utt_ODInQueueGetNextEvent(handle, &output, 0));
   ut_eof = FALSE;
}
#endif

static const UTTestCase ut_cases[] = {
#ifdef ODPLAT_NIX
   {"end of input", drains_queued_keys_before_eof},
#endif
   {"immediate dequeue", removes_immediately_waiting_event_and_wraps},
   {"zero timeout", zero_timeout_checks_kernel_once},
   {"finite timeout", finite_timeout_can_expire},
   {"late input", leaves_late_input_queued},
   {"finite wait", finite_wait_uses_only_the_remaining_period},
   {"unlimited wait", unlimited_wait_uses_kernel_period},
   {"initializing session", initializing_session_continues_waiting},
   {"shutdown during polling", shutdown_prevents_dequeue_after_kernel},
   {"inactive session", an_inactive_session_aborts_the_wait}
};
#endif
