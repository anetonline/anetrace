#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

static sigset_t hangup;
static unsigned exits;
static int notified;

static void count_exit(void) { ++exits; }

static void report_hangup(int signo)
{
   (void)signo;
   od_notify_hangup();
}

static void *deliver(void *arg)
{
   if(pthread_sigmask(SIG_UNBLOCK, &hangup, NULL) != 0 || raise(SIGHUP) != 0)
      return arg;
   return NULL;
}

/* Run the handler on another thread while the session is inside od_kernel. */
static void during_poll(void)
{
   pthread_t thread;
   void *result;
   if(notified) return;
   notified = -1;
   if(pthread_create(&thread, NULL, deliver, &notified) == 0
      && pthread_join(thread, &result) == 0 && result == NULL)
      notified = 1;
}

int main(int argc, char **argv)
{
   int fd[2];
   FILE *drop;
   BOOL manual, early;
   sigset_t mask;
   struct sigaction action = {0};

   action.sa_handler = report_hangup;
   sigemptyset(&action.sa_mask);
   OD_TEST_CHECK(sigaction(SIGHUP, &action, NULL) == 0);
   sigemptyset(&hangup);
   sigaddset(&hangup, SIGHUP);
   OD_TEST_CHECK(pthread_sigmask(SIG_UNBLOCK, &hangup, NULL) == 0);
   OD_TEST_CHECK(argc == 2);
   early = strcmp(argv[1], "early") == 0;
   manual = early || strcmp(argv[1], "manual") == 0;
   OD_TEST_CHECK(pipe(fd) == 0);
   OD_TEST_CHECK(dup2(fd[0], STDIN_FILENO) == STDIN_FILENO);
   if(fd[0] != STDIN_FILENO) close(fd[0]);
   drop = fopen("notify.drp", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "1.0\nstdio\n\nCaller\nkey\n80\n25\nY\nN\n1.332\n\n"
      "IBM437\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n");
   OD_TEST_CHECK(fclose(drop) == 0);
   od_control.od_disable = DIS_NAME_PROMPT | DIS_TIMEOUT | DIS_BPS_SETTING
      | DIS_LOCAL_INPUT | DIS_SIGHUP;
   if(manual) od_control.od_disable |= DIS_CARRIERDETECT;
   od_control.od_silent_mode = TRUE;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_control.od_before_exit = count_exit;
   if(early) OD_TEST_CHECK(raise(SIGHUP) == 0);
   od_init();
   OD_TEST_CHECK(od_control.od_com_method == COM_STDIO);
   OD_TEST_CHECK(pthread_sigmask(SIG_BLOCK, &hangup, &mask) == 0);
   OD_TEST_CHECK(sigismember(&mask, SIGHUP) == 0);
   /* Leave a thread-directed SIGHUP pending on the session thread. */
   OD_TEST_CHECK(raise(SIGHUP) == 0);
   /* Changing the startup bit must not hand signal ownership back. */
   od_control.od_disable &= ~DIS_SIGHUP;
   if(!early)
   {
      OD_TEST_CHECK(od_carrier());
      od_control.od_ker_exec = during_poll;
      od_kernel();
      OD_TEST_CHECK(notified == 1);
   }
   if(manual)
   {
      OD_TEST_CHECK(!od_carrier() && exits == 0);
      od_exit(0, FALSE);
   }
   OD_TEST_CHECK(exits == 1);
   OD_TEST_CHECK(pthread_sigmask(SIG_BLOCK, NULL, &mask) == 0);
   OD_TEST_CHECK(sigismember(&mask, SIGHUP) == 1);
   OD_TEST_CHECK(sigpending(&mask) == 0 && sigismember(&mask, SIGHUP) == 1);
   close(fd[1]);
   return 0;
}
