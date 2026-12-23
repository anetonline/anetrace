#include <signal.h>
#include <unistd.h>
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

static volatile sig_atomic_t caught;
static unsigned exits;

static void handler(int signo) { caught = signo; }
static void ended(void) { ++exits; }

int main(int argc, char **argv)
{
   int in[2], out[2], status;
   INT sent = -1;
   FILE *drop;
   sigset_t set;
   struct sigaction action;
   int blocked, pending;
   char recovered[2];
   ssize_t length;
   void (*disposition)(int);
   static char buffer[1024];

   OD_TEST_CHECK(argc == 3);
   OD_TEST_CHECK(pipe(in) == 0 && pipe(out) == 0);
   OD_TEST_CHECK(dup2(in[0], STDIN_FILENO) == STDIN_FILENO);
   OD_TEST_CHECK(dup2(out[1], STDOUT_FILENO) == STDOUT_FILENO);
   OD_TEST_CHECK(setvbuf(stdout, buffer, _IOFBF, sizeof buffer) == 0);
   close(out[1]);
   drop = fopen("output.drp", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "1.0\nstdio\n\nCaller\nkey\n80\n25\nY\nN\n1.332\n\n"
      "IBM437\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n");
   OD_TEST_CHECK(fclose(drop) == 0);
   od_control.od_disable = DIS_NAME_PROMPT | DIS_TIMEOUT | DIS_BPS_SETTING
      | DIS_LOCAL_INPUT;
   od_control.od_silent_mode = TRUE;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_control.od_before_exit = ended;
   od_init();
   OD_TEST_CHECK(od_carrier());
   OD_TEST_CHECK(fflush(stdout) == 0);
   pending = strcmp(argv[2], "pending") == 0;
   blocked = pending || strcmp(argv[2], "blocked") == 0;
   disposition = strcmp(argv[2], "handler") == 0 ? handler : SIG_DFL;
   if(strcmp(argv[2], "ignored") == 0) disposition = SIG_IGN;
   OD_TEST_CHECK(signal(SIGPIPE, disposition) != SIG_ERR);
   sigemptyset(&set);
   sigaddset(&set, SIGPIPE);
   OD_TEST_CHECK(sigprocmask(blocked ? SIG_BLOCK : SIG_UNBLOCK, &set, NULL) == 0);
   if(pending) OD_TEST_CHECK(raise(SIGPIPE) == 0);
   close(out[0]);
   if(strcmp(argv[1], "flush") == 0)
      OD_TEST_CHECK(fputc('a', stdout) != EOF);
   status = od_send("abc", 3, &sent, 100);
   OD_TEST_CHECK(status == OD_SEND_ERROR && sent == 0);
   OD_TEST_CHECK(od_control.od_error == ERR_GENERALFAILURE);
   OD_TEST_CHECK(!caught);
   OD_TEST_CHECK(sigaction(SIGPIPE, NULL, &action) == 0);
   OD_TEST_CHECK(action.sa_handler == disposition);
   OD_TEST_CHECK(sigprocmask(SIG_BLOCK, NULL, &set) == 0);
   OD_TEST_CHECK(sigismember(&set, SIGPIPE) == blocked);
   OD_TEST_CHECK(sigpending(&set) == 0);
   OD_TEST_CHECK(sigismember(&set, SIGPIPE) == pending);
   od_exit(0, FALSE);
   OD_TEST_CHECK(exits == 1);
   close(in[1]);

   /* The host owns stdout after shutdown. Recover any byte libc retained
    * after a failed flush before process exit attempts another flush. */
   OD_TEST_CHECK(pipe(out) == 0);
   OD_TEST_CHECK(dup2(out[1], STDOUT_FILENO) == STDOUT_FILENO);
   close(out[1]);
   clearerr(stdout);
   OD_TEST_CHECK(fflush(stdout) == 0);
   close(STDOUT_FILENO);
   length = read(out[0], recovered, sizeof(recovered));
   close(out[0]);
   if(strcmp(argv[1], "flush") == 0)
   {
#ifdef __FreeBSD__
      OD_TEST_CHECK(length == 1 && recovered[0] == 'a');
#else
      /* Some C libraries discard the buffer on EPIPE. */
      OD_TEST_CHECK(length == 0 || (length == 1 && recovered[0] == 'a'));
#endif
   }
   else
      OD_TEST_CHECK(length == 0);
   return 0;
}
