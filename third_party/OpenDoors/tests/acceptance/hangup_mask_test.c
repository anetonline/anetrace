#include <signal.h>
#include <unistd.h>
#include "test_support.h"

static volatile sig_atomic_t delivered;

static void record_hangup(int signo)
{
   delivered = signo;
}

static int blocked(int signo)
{
   sigset_t mask;
   if(sigprocmask(SIG_BLOCK, NULL, &mask) != 0) return -1;
   return sigismember(&mask, signo);
}

int main(int argc, char **argv)
{
   const char *child[] = {argv[0], "child", NULL};
   int fd[2];
   FILE *drop;
   sigset_t signals;
   int initially_blocked, local, observed, child_mask = 0;

   OD_TEST_CHECK(argc == 2);
   if(strcmp(argv[1], "child") == 0) return blocked(SIGHUP);
   initially_blocked = strcmp(argv[1], "blocked") == 0;
   local = strcmp(argv[1], "host") == 0;
   observed = strcmp(argv[1], "unobserved") != 0 && !local;
   OD_TEST_CHECK(signal(SIGHUP, record_hangup) != SIG_ERR);
   sigemptyset(&signals);
   sigaddset(&signals, SIGHUP);
   OD_TEST_CHECK(sigprocmask(initially_blocked ? SIG_BLOCK : SIG_UNBLOCK,
      &signals, NULL) == 0);
   if(local)
      ODTestConfigureLocal();
   else
   {
      OD_TEST_CHECK(pipe(fd) == 0);
      OD_TEST_CHECK(dup2(fd[0], STDIN_FILENO) == STDIN_FILENO);
      if(fd[0] != STDIN_FILENO) close(fd[0]);
      drop = fopen("hangup.drp", "w");
      OD_TEST_CHECK(drop != NULL);
      fprintf(drop, "1.0\nstdio\n\nCaller\nkey\n80\n25\nY\nN\n1.332\n\n"
         "IBM437\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n");
      OD_TEST_CHECK(fclose(drop) == 0);
      od_control.od_disable = DIS_NAME_PROMPT | DIS_CARRIERDETECT
         | DIS_TIMEOUT | DIS_BPS_SETTING | DIS_LOCAL_INPUT;
      od_control.od_silent_mode = TRUE;
      od_control.od_nocopyright = TRUE;
      od_control.od_noexit = TRUE;
      od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   }
   od_init();
   OD_TEST_CHECK(blocked(SIGHUP) == 1);
   if(local || initially_blocked)
   {
      child_mask = od_spawnvpe(P_WAIT, argv[0], child, NULL);
      OD_TEST_CHECK(blocked(SIGHUP) == 1);
   }
   sigemptyset(&signals);
   sigaddset(&signals, SIGUSR1);
   OD_TEST_CHECK(sigprocmask(SIG_BLOCK, &signals, NULL) == 0);
   OD_TEST_CHECK(raise(SIGHUP) == 0);
   if(observed)
   {
      OD_TEST_CHECK(!od_carrier());
      if(strcmp(argv[1], "repeated") == 0)
         OD_TEST_CHECK(raise(SIGHUP) == 0);
      OD_TEST_CHECK(!od_carrier());
   }
   OD_TEST_CHECK(!delivered);
   od_exit(0, FALSE);
   if(!local) close(fd[1]);
   OD_TEST_CHECK(blocked(SIGUSR1) == 1);
   OD_TEST_CHECK(child_mask == initially_blocked);
   OD_TEST_CHECK(blocked(SIGHUP) == initially_blocked);
   OD_TEST_CHECK(sigpending(&signals) == 0);
   OD_TEST_CHECK(sigismember(&signals, SIGHUP) == initially_blocked);
   OD_TEST_CHECK(delivered ==
      (observed && strcmp(argv[1], "repeated") != 0 ? 0 : SIGHUP));
   return 0;
}
