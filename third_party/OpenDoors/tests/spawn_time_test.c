#include <time.h>
#include <unistd.h>

#include "acceptance/test_support.h"
#include "ODCore.h"
#include "ODGen.h"
#include "ODInQue.h"
#include "ODKrnl.h"
#include "ODInEx.h"

/* Only this statically linked test replaces time(). The child's marker
 * advances the clock between launch and the real kernel's next poll. */
static time_t elapsed;
#define MARKER "spawn-time.marker"
time_t time(time_t *out)
{
   time_t now = 100;
   if(elapsed && access(MARKER, F_OK) == 0) now += elapsed;
   if(out != NULL) *out = now;
   return(now);
}

static int CheckWait(int seconds, int first, int balance, int next)
{
   const char *args[] = {"sh", "-c", ": > " MARKER, NULL};
   remove(MARKER);
   elapsed = seconds;
   nNextTimeDeductTime = 100 + first;
   od_control.user_timelimit = 20;
   OD_TEST_CHECK(od_spawnvpe(P_WAIT, "/bin/sh", args, NULL) == 0);
   OD_TEST_CHECK(time(NULL) == 100 + seconds);
   OD_TEST_CHECK(od_control.user_timelimit == balance);
   od_kernel();
   OD_TEST_CHECK(od_control.user_timelimit == balance);
   OD_TEST_CHECK(nNextTimeDeductTime == next);
   OD_TEST_CHECK(remove(MARKER) == 0);
   return(0);
}

int main(void)
{
   ODTestConfigureLocal();
   od_init();
   OD_TEST_CHECK(CheckWait(59, 60, 20, 160) == 0);
   OD_TEST_CHECK(CheckWait(60, 60, 19, 220) == 0);
   OD_TEST_CHECK(CheckWait(120, 60, 18, 280) == 0);
   bLauncherSession = bLauncherDeadlineSet = TRUE;
   OD_TEST_CHECK(CheckWait(75, 15, 18, 235) == 0);
   od_control.od_spawn_freeze_time = TRUE;
   OD_TEST_CHECK(CheckWait(120, 15, 20, 235) == 0);
   od_control.od_spawn_freeze_time = FALSE;
   bIsShell = TRUE;
   OD_TEST_CHECK(CheckWait(120, 15, 20, 235) == 0);
   bIsShell = bLauncherSession = bLauncherDeadlineSet = FALSE;
   od_exit(0, FALSE);
   return(0);
}
