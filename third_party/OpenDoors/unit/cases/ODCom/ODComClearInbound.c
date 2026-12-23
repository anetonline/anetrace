#ifdef INCLUDE_SOCKET_COM
#define UT_CUSTOM_MOCK_ODComGetByte
#define UT_CUSTOM_MOCK_ODComInbound
#define UT_CUSTOM_MOCK_ODTimerStart
#define UT_CUSTOM_MOCK_ODTimerElapsed

static unsigned ut_reads, ut_available, ut_expire, ut_probes;
static tODResult ut_end;
static tODTimer *ut_timer;
tODMilliSec ODMaxMSToWait;

void utm_ODTimerStart(tODTimer *timer, tODMilliSec duration)
{
   UT_ASSERT_EQ_UINT(250, duration);
   ut_timer = timer;
}

BOOL utm_ODTimerElapsed(tODTimer *timer)
{
   UT_ASSERT_EQ_PTR(ut_timer, timer);
   return(ut_reads >= ut_expire);
}

tODResult utm_ODComGetByte(tPortHandle port, char *ch, BOOL wait)
{
   (void)port;
   UT_ASSERT(!wait);
   UT_ASSERT_EQ_UINT(0, ODMaxMSToWait);
   *ch = 'X';
   ++ut_reads;
   return(ut_reads <= ut_available ? kODRCSuccess : ut_end);
}

tODResult utm_ODComInbound(tPortHandle port, int *waiting)
{
   (void)port;
   ++ut_probes;
   *waiting = (ut_probes == 1);
   return(kODRCSuccess);
}

static void prepare_drain(void)
{
   ut_reads = ut_probes = 0;
   ut_timer = NULL;
   ut_available = 1024;
   ut_expire = 2048;
   ut_end = kODRCNothingWaiting;
   ODMaxMSToWait = 100;
}
#endif

#include "clear_fixture.h"
