#include <sys/socket.h>
#include <time.h>
#include <unistd.h>
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#include "acceptance/test_support.h"
#include "ODSync.h"

/* Only this statically linked test controls the clock. Advance both clocks
 * during decoding, with a real socket still readable at the deadline. */
static int sockets[2];
static unsigned milliseconds, received, expire_at;
static unsigned advance_ms = 10;
static unsigned polls, inject_at;
static BYTE wire[4096];
static size_t length;
static ssize_t written;

int clock_gettime(clockid_t id, struct timespec *value)
{
   (void)id;
   value->tv_sec = 100 + milliseconds / 1000;
   value->tv_nsec = (milliseconds % 1000) * 1000000L;
   return(0);
}

ssize_t recv(int fd, void *buffer, size_t size, int flags)
{
   ssize_t n = recvfrom(fd, buffer, size, flags, NULL, NULL);
   if(fd == sockets[0] && n > 0 && !(flags & MSG_PEEK))
   {
      ++received;
      if(received == expire_at) milliseconds += advance_ms;
   }
   return(n);
}

/* Count transport attempts independently of how a stream peer reads them. */
static int capture_output;
static unsigned send_calls, sends_before_callback;
static size_t drawing_length;
static char sent_bytes[64];
static size_t captured;
static unsigned sends_after_printf;
static INT callback_sent;
static tODSendResult callback_result;

ssize_t send(int fd, const void *buffer, size_t size, int flags)
{
   if(capture_output && fd == sockets[0])
   {
      if(++send_calls == 1) drawing_length = size;
      if(size <= sizeof(sent_bytes) - captured)
      {
         memcpy(sent_bytes + captured, buffer, size);
         captured += size;
      }
      return (ssize_t)size;
   }
   return sendto(fd, buffer, size, flags, NULL, 0);
}

static void ODCALLBACK SendFromCallback(void)
{
   od_control.od_ker_exec = NULL;
   sends_before_callback = send_calls;
   od_printf("hook");
   sends_after_printf = send_calls;
   callback_result = od_send("!", 1, &callback_sent, 0);
}

static int CheckDrawing(void)
{
   BYTE cells[80 * 20 * 2];
   char field[9] = "";
   unsigned i, level;
   for(i = 0; i < 80 * 20; ++i)
   {
      cells[2 * i] = 'A' + i % 26;
      cells[2 * i + 1] = i % 2 ? 3 : 7;
   }

   od_kernel();
   od_control.od_full_put = TRUE;
   capture_output = 1;
   OD_TEST_CHECK(od_puttext(1, 1, 80, 20, cells));
   capture_output = 0;
   OD_TEST_CHECK(drawing_length > 4096);
   OD_TEST_CHECK(send_calls == 1);

   /* A callback interrupts a compound display. Its own public calls must
    * complete independently while the surrounding API stays nested. */
   capture_output = 1;
   captured = send_calls = 0;
   ODSyncAPIEntry();
   od_putch('a');
   level = ODSyncAPIRelease();
   ODSyncAPIReacquire(level);
   od_disp_str("b");
   OD_TEST_CHECK(send_calls == 0);
   od_control.od_ker_exec = SendFromCallback;
   milliseconds += 300;
   od_disp_str("c");
   OD_TEST_CHECK(sends_before_callback == 1 && sends_after_printf == 2);
   OD_TEST_CHECK(callback_result == OD_SEND_OK && callback_sent == 1);
   OD_TEST_CHECK(send_calls == 3);
   od_putch('d');
   OD_TEST_CHECK(send_calls == 3);
   ODSyncAPIExit();
   OD_TEST_CHECK(send_calls == 4 && captured == 9);
   OD_TEST_CHECK(memcmp(sent_bytes, "abhook!cd", 9) == 0);

   /* A poll can leave a prompt buffered. A blocking read cannot. */
   ODSyncAPIEntry();
   od_putch('?');
   OD_TEST_CHECK(od_get_key(FALSE) == 0 && send_calls == 4);
   OD_TEST_CHECK(write(sockets[1], "y", 1) == 1);
   OD_TEST_CHECK(od_get_key(TRUE) == 'y' && send_calls == 5);
   ODSyncAPIExit();

   /* The editor batches its initial rendering and its final redraw. */
   captured = send_calls = 0;
   OD_TEST_CHECK(write(sockets[1], "\r\n", 2) == 2);
   OD_TEST_CHECK(od_edit_str(field, "********", 2, 2, L_WHITE,
      L_YELLOW, '_', EDIT_FLAG_NORMAL) == EDIT_RETURN_ACCEPT);
   OD_TEST_CHECK(send_calls == 2);
   capture_output = 0;
   return 0;
}

static void Inject(void)
{
   if(++polls == inject_at)
      written = write(sockets[1], wire, length);
}

static int CheckExpiry(BOOL absolute, unsigned poll, size_t size)
{
   tODInputEvent event;
   DWORD seconds;
   WORD ms;
   BOOL result;
   memset(wire, 'x', size);
   wire[0] = 255;
   wire[1] = 250;
   wire[size - 3] = 255;
   wire[size - 2] = 240;
   wire[size - 1] = 'K';
   length = size;
   written = 0;
   polls = received = 0;
   inject_at = poll;
   expire_at = 8;
   od_get_time(&seconds, &ms);
   od_control.od_ker_exec = Inject;
   result = absolute ? od_get_input_until(&event, seconds, ms + 10, GETIN_RAW)
                     : od_get_input(&event, 10, GETIN_RAW);
   od_control.od_ker_exec = NULL;
   OD_TEST_CHECK(written == (ssize_t)length);
   OD_TEST_CHECK(!result);
   if(size == sizeof(wire)) OD_TEST_CHECK(received < size);
   OD_TEST_CHECK(od_get_input(&event, OD_NO_TIMEOUT, GETIN_RAW));
   OD_TEST_CHECK(event.chKeyPress == 'K' && event.bFromRemote);
   OD_TEST_CHECK(!od_get_input(&event, 0, GETIN_RAW));
   return(0);
}

static int CheckClear(void)
{
   tODInputEvent event;
   /* One usable ring entry leaves B in the socket. */
   OD_TEST_CHECK(write(sockets[1], "AB", 2) == 2);
   od_clear_keybuffer();
   OD_TEST_CHECK(write(sockets[1], "C", 1) == 1);
   OD_TEST_CHECK(od_get_input(&event, 0, GETIN_RAW) && event.chKeyPress == 'C');

   /* The translator stores the NUL separately while returning Escape. */
   OD_TEST_CHECK(write(sockets[1], "\033\0", 2) == 2);
   OD_TEST_CHECK(od_get_input(&event, 0, GETIN_NORMAL) && event.chKeyPress == 27);
   od_clear_keybuffer();
   OD_TEST_CHECK(!od_get_input(&event, 0, GETIN_RAW));

   /* Drain past multiple decoder yields and leave a split command intact. */
   memset(wire, 'x', sizeof(wire));
   wire[0] = 255;
   wire[1] = 250;
   memcpy(wire + sizeof(wire) - 5, "\377\360D\377\373", 5);
   OD_TEST_CHECK(write(sockets[1], wire, sizeof(wire)) == sizeof(wire));
   od_clear_keybuffer();
   OD_TEST_CHECK(write(sockets[1], "\001E", 2) == 2);
   OD_TEST_CHECK(od_get_input(&event, 0, GETIN_RAW) && event.chKeyPress == 'E');
   OD_TEST_CHECK(!od_get_input(&event, 0, GETIN_RAW));

   /* Stop on elapsed time with the socket still readable. The same clear
    * with a stationary clock must then consume the entire remainder. */
   memset(wire, 'x', sizeof(wire));
   received = 0;
   expire_at = 128;
   advance_ms = 250;
   OD_TEST_CHECK(write(sockets[1], wire, sizeof(wire)) == sizeof(wire));
   od_clear_keybuffer();
   OD_TEST_CHECK(received == expire_at);
   od_clear_keybuffer();
   OD_TEST_CHECK(received == sizeof(wire));
   return(0);
}

int main(void)
{
   tODInputEvent event;
   FILE *drop;
   OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) == 0);
   drop = fopen("door32.sys", "w");
   OD_TEST_CHECK(drop != NULL);
   fprintf(drop, "2\n%d\n38400\nAcceptance\n17\nFixture Caller\nAlias\n42\n60\n1\n3\n",
      sockets[0]);
   OD_TEST_CHECK(fclose(drop) == 0);
   strcpy(od_control.info_path, "door32.sys");
   od_control.od_in_buf_size = 2;
   od_control.od_disable = DIS_NAME_PROMPT | DIS_CARRIERDETECT |
      DIS_TIMEOUT | DIS_BPS_SETTING | DIS_LOCAL_INPUT;
   od_control.od_silent_mode = od_control.od_nocopyright = od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == DOOR32SYS);
   OD_TEST_CHECK(CheckExpiry(TRUE, 2, sizeof(wire)) == 0);
   OD_TEST_CHECK(CheckExpiry(FALSE, 1, sizeof(wire)) == 0);
   OD_TEST_CHECK(CheckExpiry(TRUE, 2, 12) == 0);
   OD_TEST_CHECK(CheckExpiry(FALSE, 2, 12) == 0);
   OD_TEST_CHECK(write(sockets[1], "\377\373", 2) == 2);
   OD_TEST_CHECK(!od_get_input(&event, 0, GETIN_RAW));
   OD_TEST_CHECK(write(sockets[1], "\001A", 2) == 2);
   OD_TEST_CHECK(od_get_input(&event, 0, GETIN_RAW) && event.chKeyPress == 'A');
   OD_TEST_CHECK(CheckClear() == 0);
   OD_TEST_CHECK(CheckDrawing() == 0);
   od_exit(0, FALSE);
   close(sockets[1]);
   remove("door32.sys");
   return(0);
}
