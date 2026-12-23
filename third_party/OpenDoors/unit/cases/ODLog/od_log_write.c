#define UT_CUSTOM_MOCK_ODLogWriteEntry
#define UT_CUSTOM_MOCK_ODSyncAPIEntry
#define UT_CUSTOM_MOCK_ODSyncAPIExit
#define UT_CUSTOM_MOCK_od_init
#define UT_CUSTOM_MOCK_od_log_open

#include "errno_mock.h"
#include <string.h>

static FILE *ut_stream = (FILE *)1;
static BOOL ut_open_result;
static BOOL ut_write_result;
static unsigned ut_init_calls;
static unsigned ut_entries;
static unsigned ut_exits;
static unsigned ut_open_calls;
static unsigned ut_write_calls;
static BOOL ut_init_succeeds;

void ODCALL utm_od_init(void)
{
   if(ut_init_succeeds) bODInitialized = TRUE;
   ++ut_init_calls;
}

void utm_ODSyncAPIEntry(void) { ++ut_entries; }
void utm_ODSyncAPIExit(void) { ++ut_exits; errno = 42; }

BOOL ODCALL utm_od_log_open(void)
{
   ++ut_open_calls;
   if(ut_open_result) logfile_pointer = ut_stream;
   return ut_open_result;
}

BOOL ODCALL utm_ODLogWriteEntry(const char *message)
{
   UT_ASSERT_EQ_PTR(ut_stream, logfile_pointer);
   UT_ASSERT_EQ_INT(0, strcmp("message", message));
   ++ut_write_calls;
   errno = 77;
   return ut_write_result;
}

static void reset_write(void)
{
   memset(&od_control, 0, sizeof(od_control));
   bODInitialized = TRUE;
   logfile_pointer = ut_stream;
   ut_open_result = TRUE;
   ut_write_result = TRUE;
   ut_init_succeeds = TRUE;
   ut_init_calls = 0;
   ut_entries = 0;
   ut_exits = 0;
   ut_open_calls = 0;
   ut_write_calls = 0;
   errno = 0;
}

static void terminal_session_is_rejected(void)
{
   reset_write(); bODInitialized = FALSE; ut_init_succeeds = FALSE;
   UT_ASSERT(!utt_od_log_write("message"));
   UT_ASSERT_EQ_INT(ERR_GENERALFAILURE, od_control.od_error);
   UT_ASSERT_EQ_UINT(0, ut_entries);
}

static void initializes_and_honors_disabled_logging(void)
{
   reset_write();
   bODInitialized = FALSE;
   od_control.od_logfile_disable = TRUE;
   UT_ASSERT(utt_od_log_write("message"));
   UT_ASSERT_EQ_UINT(1, ut_init_calls);
   UT_ASSERT_EQ_UINT(1, ut_entries);
   UT_ASSERT_EQ_UINT(1, ut_exits);
   UT_ASSERT_EQ_UINT(0, ut_write_calls);
}

static void reports_lazy_open_failure(void)
{
   reset_write();
   logfile_pointer = NULL;
   ut_open_result = FALSE;
   UT_ASSERT(!utt_od_log_write("message"));
   UT_ASSERT_EQ_UINT(1, ut_open_calls);
   UT_ASSERT_EQ_UINT(1, ut_entries);
   UT_ASSERT_EQ_UINT(1, ut_exits);
   UT_ASSERT_EQ_UINT(0, ut_write_calls);
}

static void writes_after_lazy_open(void)
{
   reset_write();
   logfile_pointer = NULL;
   UT_ASSERT(utt_od_log_write("message"));
   UT_ASSERT_EQ_UINT(1, ut_open_calls);
   UT_ASSERT_EQ_UINT(1, ut_write_calls);
   UT_ASSERT_EQ_UINT(1, ut_exits);
}

static void preserves_error_across_api_exit(void)
{
   reset_write();
   ut_write_result = FALSE;
   UT_ASSERT(!utt_od_log_write("message"));
   UT_ASSERT_EQ_UINT(1, ut_write_calls);
   UT_ASSERT_EQ_INT(77, errno);
   UT_ASSERT_EQ_UINT(1, ut_exits);
}

static const UTTestCase ut_cases[] = {
   {"disabled", initializes_and_honors_disabled_logging},
   {"lazy open failure", reports_lazy_open_failure},
   {"write after lazy open", writes_after_lazy_open},
   {"write error", preserves_error_across_api_exit},
   {"terminal session", terminal_session_is_rejected}
};
