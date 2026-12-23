#include <unistd.h>
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

static unsigned long polls;
static unsigned exits;

static void count_poll(void) { ++polls; }
static void count_exit(void) { ++exits; }

int main(int argc, char **argv)
{
   int fd[2];
   FILE *drop;
   tODInputEvent event;
   DWORD seconds;
   WORD ms;
   BOOL manual;

   OD_TEST_CHECK(argc == 2);
   manual = strcmp(argv[1], "manual") == 0;
   OD_TEST_CHECK(pipe(fd) == 0);
   OD_TEST_CHECK(dup2(fd[0], STDIN_FILENO) == STDIN_FILENO);
   if(fd[0] != STDIN_FILENO) close(fd[0]);
   drop = fopen("pipe.drp", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "1.0\nstdio\n\nCaller\nkey\n80\n25\nY\nN\n1.332\n\n"
      "IBM437\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n");
   OD_TEST_CHECK(fclose(drop) == 0);
   od_control.od_disable = DIS_NAME_PROMPT | DIS_TIMEOUT | DIS_BPS_SETTING
      | DIS_LOCAL_INPUT;
   if(manual) od_control.od_disable |= DIS_CARRIERDETECT;
   od_control.od_silent_mode = TRUE;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_control.od_ker_exec = count_poll;
   od_control.od_before_exit = count_exit;
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == BBSDEVDRP && od_control.od_com_method == COM_STDIO);
   OD_TEST_CHECK(od_carrier());
   OD_TEST_CHECK(write(fd[1], "\0yX", 3) == 3);
   close(fd[1]);
   OD_TEST_CHECK(od_get_answer("YN") == 'Y');
   OD_TEST_CHECK(od_get_input(&event, 200, GETIN_NORMAL));
   OD_TEST_CHECK(event.bFromRemote && event.chKeyPress == 'X');
   OD_TEST_CHECK(exits == 0);
   polls = 0;
   OD_TEST_CHECK(!od_get_input(&event, 100, GETIN_RAW));
   OD_TEST_CHECK(polls < 10);
   if(manual)
   {
      OD_TEST_CHECK(!od_carrier() && exits == 0);
      od_get_time(&seconds, &ms);
      polls = 0;
      OD_TEST_CHECK(!od_get_input_until(&event, seconds + 1, ms, GETIN_NORMAL));
      OD_TEST_CHECK(polls < 10);
      OD_TEST_CHECK(od_get_key(TRUE) == 0);
      OD_TEST_CHECK(od_get_answer("YN") == 0);
      OD_TEST_CHECK(exits == 0);
      od_exit(0, FALSE);
   }
   OD_TEST_CHECK(exits == 1);
   return 0;
}
