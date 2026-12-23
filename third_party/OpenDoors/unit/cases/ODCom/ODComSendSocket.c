static tPortInfo port;
static BYTE wire[32];
static int result, error_code, calls, length;
#define UT_CUSTOM_MOCK_send
#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_select
#define UT_CUSTOM_MOCK_WSAGetLastError
static int ready;
int PASCAL utm_select(int count, fd_set FAR *r, fd_set FAR *w, fd_set FAR *e,
   const struct timeval FAR *tv)
{
   UT_ASSERT_NOT_NULL(w); UT_ASSERT_EQ_INT(0, tv->tv_sec);
   UT_ASSERT_EQ_INT(0, tv->tv_usec); return ready;
}
int PASCAL utm_WSAGetLastError(void) { return error_code; }
int PASCAL utm_send(SOCKET fd, const char FAR *buf, int size, int flags)
#else
#define UT_ERRNO_STORAGE error_code
#include "../unix_errno_mock.h"
ssize_t utm_send(int fd, const void *buf, size_t size, int flags)
#endif
{
   UT_ASSERT_EQ_INT(42, fd);
#ifdef ODPLAT_NIX
   UT_ASSERT(flags & MSG_DONTWAIT);
#ifdef MSG_NOSIGNAL
   UT_ASSERT(flags & MSG_NOSIGNAL);
#endif
#else
   UT_ASSERT_EQ_INT(0, flags);
#endif
   ++calls; length = (int)size;
   UT_ASSERT(size > 0);
   if((size_t)size <= sizeof(wire)) memcpy(wire, buf, size);
   return result;
}
static void reset_socket(void)
{
   memset(&port, 0, sizeof(port));
   port.socket = 42; calls = error_code = 0;
#ifdef ODPLAT_WIN32
   ready = 1;
#endif
}
static void raw_and_failures(void)
{
   BYTE data[2] = {0xff, 0};
   INT n;
   reset_socket(); result = 1;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(2, length);
   UT_ASSERT_EQ_INT(0xff, wire[0]); UT_ASSERT_EQ_INT(0, wire[1]);
   result = 0;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComSendSocket(&port, data, 2, &n));
   result = -1; error_code = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComSendSocket(&port, data, 2, &n));
   error_code = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
   UT_ASSERT_EQ_INT(0, n);
#ifdef ODPLAT_WIN32
   /* Writability can change between select() and send(). */
   UT_ASSERT_EQ_INT(4, calls);
   error_code = WSAEINTR;
   ready = -1;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
   ready = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
   UT_ASSERT_EQ_INT(0, n);
   UT_ASSERT_EQ_INT(4, calls);
   ready = 1;
#else
   error_code = EINTR;
#endif
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
}
static void resumes_inside_a_telnet_escape_after_backpressure(void)
{
   BYTE data[6] = {'B', 0xff, 'A', '\r', '\n', '\r'};
   static const BYTE expected[8] = {'B', 0xff, 0xff, 'A', '\r', '\n', '\r', 0};
   INT n;
   reset_socket(); port.bTelnetSocket = TRUE; result = 2;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 6, &n));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(8, length);
   UT_ASSERT(memcmp(wire, expected, 8) == 0);
   result = -1; error_code = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data + 1, 5, &n));
   UT_ASSERT_EQ_INT(0, n);
   UT_ASSERT_EQ_INT(kODRCInvalidCall, utt_ODComSendSocket(&port, data, 6, &n));
   result = 5;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data + 1, 5, &n));
   UT_ASSERT_EQ_INT(4, n); UT_ASSERT_EQ_INT(6, length);
   UT_ASSERT(memcmp(wire, expected + 2, 6) == 0);
   result = 1;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data + 5, 1, &n));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(1, length);
   UT_ASSERT_EQ_INT(0, wire[0]); UT_ASSERT_EQ_INT(0, port.btTelnetSplit);
   port.btTelnetSplit = '\r'; port.bTelnetCompleted = TRUE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data + 5, 1, &n));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(0, port.btTelnetSplit);
   UT_ASSERT(!port.bTelnetCompleted); UT_ASSERT_EQ_INT(4, calls);
}
#define UT_CUSTOM_MOCK_ODComFlushTelnet
tODResult utm_ODComFlushTelnet(tPortInfo *p)
{
   UT_ASSERT_EQ_PTR(&port, p);
   return result ? kODRCGeneralFailure : kODRCNothingWaiting;
}
static void keeps_commands_ahead_of_new_data(void)
{
   BYTE data[] = {255};
   INT n;
   reset_socket(); port.bTelnetSocket = TRUE; port.nTelnetPending = 2;
   result = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 1, &n));
   UT_ASSERT_EQ_INT(0, n);
   result = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComSendSocket(&port, data, 1, &n));
   UT_ASSERT_EQ_INT(0, calls);
   port.btTelnetSplit = 255;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 1, &n));
   UT_ASSERT_EQ_INT(1, n); UT_ASSERT_EQ_INT(1, calls);
}
static void binary_send_preserves_cr_and_still_doubles_iac(void)
{
   BYTE data[] = {13, 0, 255, 13};
   static const BYTE expected[] = {13, 0, 255, 255, 13};
   INT n;
   reset_socket(); port.bTelnetSocket = TRUE; port.btTelnetBinary = 2; result = 5;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 4, &n));
   UT_ASSERT_EQ_INT(4, n); UT_ASSERT_EQ_INT(5, length);
   UT_ASSERT(memcmp(wire, expected, 5) == 0);
}
static void bounds_the_frame(void)
{
   static BYTE data[8192];
   INT n;
   reset_socket(); result = 1;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, sizeof(data), &n));
   UT_ASSERT(length <= 4096); UT_ASSERT_EQ_INT(1, n);
   port.bTelnetSocket = TRUE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, sizeof(data), &n));
   UT_ASSERT(length < (int)sizeof(data)); UT_ASSERT_EQ_INT(1, n);
   data[0] = '\r'; data[1] = 'x';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComSendSocket(&port, data, 2, &n));
   UT_ASSERT_EQ_INT(0, n); UT_ASSERT_EQ_INT(0, wire[1]);
}
static const UTTestCase ut_cases[] = {
   {"raw and failures", raw_and_failures},
   {"Telnet resume", resumes_inside_a_telnet_escape_after_backpressure},
   {"pending command", keeps_commands_ahead_of_new_data},
   {"Telnet binary", binary_send_preserves_cr_and_still_doubles_iac},
   {"bounded frames", bounds_the_frame}
};
