#include <sys/socket.h>
#include <unistd.h>

#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

int main(void)
{
   char *args[] = {"door", "-TELNETBINARY", "TX"};
   int fd[2];
   FILE *drop;
   BOOL rx, tx, reported;
   tODInputEvent event;
   static const BYTE offer[] = {255, 251, 5, 'A'};
   /* STATUS IS DO BINARY, followed by WONT STATUS and a data byte. */
   static const BYTE reply[] = {
      255, 250, 5, 0, 253, 0, 255, 240, 255, 252, 5, 'B'
   };

   OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, fd) == 0);
   drop = fopen("door32.sys", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "2\n%d\n38400\nAcceptance\n17\nFixture Caller\nAlias\n42\n60\n1\n3\n",
      fd[0]);
   OD_TEST_CHECK(fclose(drop) == 0);
   strcpy(od_control.info_path, "door32.sys");
   od_control.od_disable = DIS_NAME_PROMPT | DIS_CARRIERDETECT |
      DIS_TIMEOUT | DIS_BPS_SETTING | DIS_LOCAL_INPUT;
   od_control.od_silent_mode = TRUE;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;

   OD_TEST_CHECK(!od_get_telnet_binary(&rx, &tx, &reported));
   OD_TEST_CHECK(od_control.od_error == ERR_GENERALFAILURE);
   od_parse_cmd_line(3, args);
   OD_TEST_CHECK(od_set_telnet_binary_fallback(TRUE, FALSE));
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == DOOR32SYS);
   OD_TEST_CHECK(od_get_telnet_binary(&rx, &tx, &reported));
   OD_TEST_CHECK(rx && !tx && !reported);

   OD_TEST_CHECK(write(fd[1], offer, sizeof(offer)) == sizeof(offer));
   OD_TEST_CHECK(od_get_input(&event, 1000, GETIN_RAW) && event.chKeyPress == 'A');
   OD_TEST_CHECK(od_get_telnet_binary(&rx, &tx, &reported));
   OD_TEST_CHECK(rx && !tx && !reported);

   OD_TEST_CHECK(write(fd[1], reply, sizeof(reply)) == sizeof(reply));
   OD_TEST_CHECK(od_get_input(&event, 1000, GETIN_RAW) && event.chKeyPress == 'B');
   OD_TEST_CHECK(od_get_telnet_binary(&rx, &tx, &reported));
   OD_TEST_CHECK(!rx && tx && reported);
   od_exit(0, FALSE);
   OD_TEST_CHECK(!od_get_telnet_binary(&rx, &tx, &reported));
   OD_TEST_CHECK(od_control.od_error == ERR_GENERALFAILURE);
   close(fd[1]);
   remove("door32.sys");
   return(0);
}
