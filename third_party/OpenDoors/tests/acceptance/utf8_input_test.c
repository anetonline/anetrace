#include <sys/socket.h>
#include <unistd.h>

#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "test_support.h"

#define SEND(s) OD_TEST_CHECK(write(fd[1], s, sizeof(s) - 1) == sizeof(s) - 1)
#define RAW(b) OD_TEST_CHECK(od_get_input(&event, 500, GETIN_RAW) && \
   event.bFromRemote && (BYTE)event.chKeyPress == (b) && event.dwCodePoint == 0)

int main(void)
{
   int fd[2];
   FILE *drop;
   tODInputEvent event;
   DWORD seconds;
   WORD ms;

   OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, fd) == 0);
   drop = fopen("utf8.drp", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "1.0\nsocket\n%d\nCaller\nkey\n80\n25\nY\nN\n1.332\n\n"
      "UTF-8\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n", fd[0]);
   OD_TEST_CHECK(fclose(drop) == 0);
   od_control.od_disable = DIS_NAME_PROMPT | DIS_CARRIERDETECT |
      DIS_TIMEOUT | DIS_BPS_SETTING | DIS_LOCAL_INPUT;
   od_control.od_in_buf_size = 2;
   od_control.od_silent_mode = TRUE;
   od_control.od_nocopyright = TRUE;
   od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == BBSDEVDRP);
   SEND("\xc3\xa9\xf0\x9f\x98\x80\xe2\x95\xac");
   OD_TEST_CHECK((BYTE)od_get_key(TRUE) == 0x82);
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_NORMAL));
   OD_TEST_CHECK((BYTE)event.chKeyPress == 0xce && event.dwCodePoint == 0x256c);
   SEND("\xc3\xa9\033[A");
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UTF8));
   OD_TEST_CHECK((BYTE)event.chKeyPress == 0xc3 && event.dwCodePoint == 0);
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UTF8 | GETIN_RAWCTRL));
   OD_TEST_CHECK((BYTE)event.chKeyPress == 0xa9);
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UTF8));
   OD_TEST_CHECK(event.EventType == EVENT_EXTENDED_KEY && event.chKeyPress == OD_KEY_UP);
   SEND("\xf0\x9f");
   OD_TEST_CHECK(!od_get_input(&event, 50, GETIN_NORMAL));
   RAW(0xf0);
   RAW(0x9f);
   SEND("\x98\x80X");
   OD_TEST_CHECK(od_get_key(TRUE) == 'X');
   SEND("\xc3\xa9Y");
   RAW(0xc3);
   OD_TEST_CHECK(od_get_key(TRUE) == 'Y');
   SEND("\xf0\x9f");
   OD_TEST_CHECK(!od_get_input(&event, 0, GETIN_UNICODE));
   SEND("\x98\x80");
   od_get_time(&seconds, &ms);
   OD_TEST_CHECK(od_get_input_until(&event, seconds+1, ms, GETIN_UNICODE));
   OD_TEST_CHECK(event.bFromRemote && event.EventType == EVENT_CHARACTER);
   OD_TEST_CHECK(event.dwCodePoint == 0x1f600UL && event.chKeyPress == 0);
   SEND("\xef\xbf\xbd");
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UNICODE));
   OD_TEST_CHECK(event.dwCodePoint == 0xfffdUL && event.btFlags == 0);
   SEND("\xe2\x80\033[A");
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UNICODE));
   OD_TEST_CHECK(event.dwCodePoint == 0xfffdUL && event.btFlags == OD_INPUT_MALFORMED);
   OD_TEST_CHECK(od_key_pending());
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UNICODE));
   OD_TEST_CHECK(event.EventType == EVENT_EXTENDED_KEY && event.dwCodePoint == OD_KEY_UP);
   SEND("\xc3\0\xff");
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UNICODE));
   OD_TEST_CHECK(event.dwCodePoint == 0xfffdUL && event.btFlags == OD_INPUT_MALFORMED);
   RAW(0);
   RAW(0xff);
   SEND("\xc3");
   OD_TEST_CHECK(!od_get_input(&event, 50, GETIN_UNICODE));
   od_clear_keybuffer();
   SEND("Q");
   RAW('Q');
   od_set_input_utf8(FALSE);
   SEND("\x82");
   OD_TEST_CHECK(od_get_input(&event, 500, GETIN_UNICODE));
   OD_TEST_CHECK(event.dwCodePoint == 0xe9);
   OD_TEST_CHECK(od_control.od_cp437_to_utf8_out);
   od_exit(0, FALSE);
   close(fd[1]);
   remove("utf8.drp");
   return 0;
}
