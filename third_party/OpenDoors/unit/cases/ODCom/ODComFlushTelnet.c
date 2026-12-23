#define UT_CUSTOM_MOCK_send
static tPortInfo port;
static const BYTE request[] = {255,253,5};
static int result, error;
#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_WSAGetLastError
int PASCAL utm_WSAGetLastError(void) { return error; }
int PASCAL utm_send(SOCKET fd, const char FAR *buf, int size, int flags)
#else
#define UT_ERRNO_STORAGE error
#include "../unix_errno_mock.h"
ssize_t utm_send(int fd, const void *buf, size_t size, int flags)
#endif
{
   UT_ASSERT_EQ_INT(42, fd);
   UT_ASSERT_EQ_PTR(port.pTelnetPending, buf);
   UT_ASSERT_EQ_UINT(port.nTelnetPending, size);
#ifdef ODPLAT_NIX
   UT_ASSERT(flags & MSG_DONTWAIT);
#else
   UT_ASSERT_EQ_INT(0, flags);
#endif
   return result;
}
static void continues_a_partial_command(void)
{
   port.socket = 42;
   port.pTelnetPending = request; port.nTelnetPending = 3;
   result = 1;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComFlushTelnet(&port));
   UT_ASSERT_EQ_PTR(request+1, port.pTelnetPending);
   UT_ASSERT_EQ_INT(2, port.nTelnetPending);
   result = -1; error = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComFlushTelnet(&port));
#ifdef ODPLAT_WIN32
   error = WSAEINTR;
#else
   error = EINTR;
#endif
   UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComFlushTelnet(&port));
   error = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComFlushTelnet(&port));
   result = 0;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComFlushTelnet(&port));
   result = 2;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComFlushTelnet(&port));
   UT_ASSERT_EQ_INT(0, port.nTelnetPending);
}
static const UTTestCase ut_cases[] = {
   {"short writes", continues_a_partial_command}
};
