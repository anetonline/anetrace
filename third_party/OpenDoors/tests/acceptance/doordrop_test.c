/* SPDX-License-Identifier: LGPL-2.0-or-later */
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

static char path[4096];

static void cleanup(void)
{
   remove(path);
}

int main(int argc, char **argv)
{
   int sockets[2], saved, file_utf8, wire_utf8, telnet;
   char input[1024], after[1024], bytes[3];
   const char suffix[] = "/an explicit launcher path longer than fifty nine bytes-XXXXXX.ini";
   int fd;
   FILE *file;
   char *args[3];
   OD_TEST_CHECK(getcwd(path, sizeof(path) - sizeof(suffix)) != NULL);
   strcat(path, suffix);
   fd = mkstemps(path, 4);
   OD_TEST_CHECK(fd >= 0);
   OD_TEST_CHECK(atexit(cleanup) == 0);
   file = fdopen(fd, "wb");
   OD_TEST_CHECK(file != NULL);
   OD_TEST_CHECK(unsetenv("BBSDEV_DRP") == 0);
   OD_TEST_CHECK(setenv("DOORDROP_INI", path, 1) == 0);
   od_control.od_disable = DIS_CARRIERDETECT | DIS_TIMEOUT | DIS_LOCAL_INPUT;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;

   if(argc == 1 || strcmp(argv[1], "local") == 0)
   {
      fputs("FILE_TIME=2026-10-31T12:00:00-04:00\nSYS_SOFTWARE=Fixture\n"
         "SYS_NODE_NUM=1\nSYS_NAME=Test\nSYS_OP=Operator\nCOMM_TYPE=local\n", file);
      if(argc == 1) fputs("X_SBBS_LEVEL=100\n", file);
      OD_TEST_CHECK(fclose(file) == 0);
      od_init();
      OD_TEST_CHECK(argc == 2 && od_control.od_info_type == DOORDROPINI);
      OD_TEST_CHECK(od_control.od_force_local && od_control.user_security == 0);
      OD_TEST_CHECK(strcmp(od_control.user_name, "Operator") == 0);
      OD_TEST_CHECK(!*od_get_user_id());
      od_exit(0, FALSE);
      return 0;
   }
   wire_utf8 = argv[1][1] == 'u';
   /* Verify the reader accepts any nonzero Boolean as true. */
   file_utf8 = argv[1][0] == 'u' ? (wire_utf8 ? 1 : 2) : 0;
   telnet = argv[1][2] == 't';
   OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) == 0);
   saved = dup(sockets[0]);
   OD_TEST_CHECK(saved >= 0);
   sprintf(input,
      "[file]\r\nFILE_TIME=2026-10-31T12:00:00-04:00\r\nFILE_UTF8=%d\r\n"
      "[system]\r\nSYS_SOFTWARE=Fixture\r\nSYS_NODE_NUM=7\r\nSYS_OP=Operator\r\nSYS_NAME=Caf%s\r\n"
      "[comm]\r\nCOMM_TYPE=%s\r\nCOMM_HANDLE=%d\r\nCOMM_CHARSET=%s\r\n"
      "[user]\r\nUSER_ALIAS=Alias=1;#\r\nUSER_REALNAME=Ren%se\r\n"
      "USER_NUMBER=42\r\nUSER_KEY=Mixed.ID-42\r\nUSER_ROLE=sysop\r\nUSER_PROTOCOL=telnet\r\n"
      "[terminal]\r\nTERM_TYPE=ansi\r\nTERM_ROWS=30\r\nTERM_COLS=100\r\nTERM_RIP=unknown\r\n"
      "[session]\r\nTIME_LEFT=119\r\nIDLE_LIMIT=88\r\nLOCAL_DISPLAY=0\r\n"
      "[preferences]\r\nPREF_PAUSE=0\r\nPREF_EXPERT=1\r\n"
      "[x-sbbs]\r\nX_SBBS_LEVEL=75\r\nX_SBBS_LEVEL=99\r\n",
      file_utf8, file_utf8 ? "\303\251" : "\202", telnet ? "telnet" : "socket",
      sockets[0], wire_utf8 ? "UTF-8" : "CP437", file_utf8 ? "\303\251" : "\202");
   OD_TEST_CHECK(fwrite(input, 1, strlen(input), file) == strlen(input));
   OD_TEST_CHECK(fclose(file) == 0);
   if(file_utf8)
   {
      /* The command-line spelling must win even if the environment is stale. */
      args[0] = "door";
      args[1] = "-D";
      args[2] = path;
      od_parse_cmd_line(3, args);
      OD_TEST_CHECK(setenv("DOORDROP_INI", "invalid", 1) == 0);
   }
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == DOORDROPINI);
   OD_TEST_CHECK(od_control.od_com_method == COM_SOCKET);
   OD_TEST_CHECK(od_control.od_silent_mode && od_get_user_8bit());
   OD_TEST_CHECK(od_control.user_timelimit == 2 && od_control.od_inactivity == 88);
   OD_TEST_CHECK(!(od_control.od_disable & DIS_TIMEOUT));
   OD_TEST_CHECK(od_control.user_ansi && od_control.user_rip);
   OD_TEST_CHECK(od_control.user_screen_length == 30 && od_control.user_screenwidth == 100);
   OD_TEST_CHECK(!od_control.od_page_pausing && od_control.user_expert);
   OD_TEST_CHECK(od_control.od_node == 7 && od_control.user_num == 42);
   OD_TEST_CHECK(od_control.user_security == 75);
   OD_TEST_CHECK(strcmp(od_control.user_name, "Ren\303\251e") == 0);
   OD_TEST_CHECK(strcmp(od_control.user_handle, "Alias=1;#") == 0);
   OD_TEST_CHECK(strcmp(od_control.system_name, "Caf\303\251") == 0);
   OD_TEST_CHECK(strcmp(od_get_user_id(), "Mixed.ID-42") == 0);
   OD_TEST_CHECK(!!od_control.od_cp437_to_utf8_out == wire_utf8);
   if(telnet)
   {
      OD_TEST_CHECK(read(sockets[1], bytes, 3) == 3);
      OD_TEST_CHECK(memcmp(bytes, "\377\375\005", 3) == 0);
   }
   if(wire_utf8)
   {
      OD_TEST_CHECK(write(sockets[1], "\303\251", 2) == 2);
      OD_TEST_CHECK((BYTE)od_get_key(TRUE) == 0x82);
   }
   else
   {
      OD_TEST_CHECK(write(sockets[1], "\377\377Z", 3) == 3);
      OD_TEST_CHECK((BYTE)od_get_key(TRUE) == 255);
      if(!telnet) OD_TEST_CHECK((BYTE)od_get_key(TRUE) == 255);
      OD_TEST_CHECK(od_get_key(TRUE) == 'Z');
   }
   od_exit(0, FALSE);
   OD_TEST_CHECK(write(saved, "X", 1) == 1);
   close(saved);
   close(sockets[1]);
   file = fopen(path, "rb");
   OD_TEST_CHECK(file && fread(after, 1, sizeof(after), file) == strlen(input));
   OD_TEST_CHECK(memcmp(input, after, strlen(input)) == 0);
   fclose(file);
   return 0;
}
