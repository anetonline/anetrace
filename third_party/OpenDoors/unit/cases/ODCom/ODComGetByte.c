#define UT_CUSTOM_MOCK_ODComInbound
#define UT_CUSTOM_MOCK_ODComCallIdleFunction
static tPortInfo ut_port;
static int ut_inbound_size;
tODResult utm_ODComInbound(tPortHandle port, int *waiting)
{
   UT_ASSERT_NOT_NULL(port); UT_ASSERT_NOT_NULL(waiting);
   *waiting = ut_inbound_size;
   return(kODRCSuccess);
}

void utm_ODComCallIdleFunction(tPortInfo *port)
{
   UT_ASSERT_NOT_NULL(port);
   if(port->pfIdleCallback != NULL) (*port->pfIdleCallback)();
}

#ifdef ODPLAT_NIX
static int ut_errno;
#define UT_ERRNO_STORAGE ut_errno
#include "../unix_errno_mock.h"
#endif

#if defined(__TURBOC__) || (defined(__WATCOMC__) && !defined(ODPLAT_DOS32))
static void ut_fossil_clear(void)
{
   ASM mov ah, 0x0a
   ASM int 0x14
}
static void ut_fossil_queue(BYTE value)
{
   ASM mov ah, 0x0b
   ASM mov al, value
   ASM int 0x14
}
#endif

#ifdef ODPLAT_DOS32
#define UT_CUSTOM_MOCK_OD32FossilGetByte
static BYTE ut_fossil_byte;
BYTE utm_OD32FossilGetByte(BYTE port)
{
   UT_ASSERT_EQ_INT(2, port);
   return(ut_fossil_byte);
}
#endif

#ifdef INCLUDE_UART_COM
#define UT_CUSTOM_MOCK_UTInp
#define UT_CUSTOM_MOCK_UTOutp
#define UT_CUSTOM_MOCK_UTDisable
#define UT_CUSTOM_MOCK_UTEnable
static BYTE ut_rx_queue[4];
static unsigned ut_disable_calls;
static unsigned ut_enable_calls;
static unsigned ut_port_writes;
static unsigned ut_idle_calls;
#ifdef __TURBOC__
int
#else
unsigned
#endif
utm_UTInp(unsigned port)
{
   UT_ASSERT_EQ_UINT((unsigned)nModemCtrlRegAddr, port);
   return(1);
}
#ifdef __TURBOC__
int
#else
unsigned
#endif
utm_UTOutp(unsigned port, unsigned value)
{
   UT_ASSERT_EQ_UINT((unsigned)nModemCtrlRegAddr, port);
   UT_ASSERT_EQ_UINT(1 | RTS, value);
   ++ut_port_writes;
   return(value);
}
void utm_UTDisable(void) { ++ut_disable_calls; }
void utm_UTEnable(void) { ++ut_enable_calls; }
static void ODCALL ut_supply_uart_byte(void)
{
   ++ut_idle_calls;
   nRXChars = 1;
}
#endif

#ifdef INCLUDE_WIN32_COM
#define UT_CUSTOM_MOCK_ODComWin32SetReadTimeouts
#define UT_CUSTOM_MOCK_ReadFile
#define UT_CUSTOM_MOCK_ClearCommError
static tReadTimeoutState ut_timeout_state;
static BOOL ut_read_succeeds;
static DWORD ut_bytes_read;
static unsigned ut_clear_calls;
tODResult utm_ODComWin32SetReadTimeouts(tPortInfo *port,
   tReadTimeoutState state)
{
   UT_ASSERT_EQ_PTR(&ut_port, port);
   ut_timeout_state = state;
   return(kODRCSuccess);
}
BOOL WINAPI utm_ReadFile(HANDLE device, LPVOID buffer, DWORD size,
   LPDWORD read_count, LPOVERLAPPED overlapped)
{
   UT_ASSERT_EQ_PTR((HANDLE)(DWORD_PTR)41, device);
   UT_ASSERT_EQ_UINT(1, size); UT_ASSERT_NULL(overlapped);
   *(BYTE *)buffer = 0x5a; *read_count = ut_bytes_read;
   return(ut_read_succeeds);
}
BOOL WINAPI utm_ClearCommError(HANDLE device, LPDWORD errors,
   LPCOMSTAT status)
{
   UT_ASSERT_EQ_PTR((HANDLE)(DWORD_PTR)41, device);
   UT_ASSERT_NOT_NULL(errors); UT_ASSERT_NULL(status);
   ++ut_clear_calls;
   return(TRUE);
}
#endif

#ifdef INCLUDE_DOOR32_COM
static DWORD ut_door_timeout;
#define UT_CUSTOM_MOCK_WaitForSingleObject
static DWORD ut_wait_result;
static HANDLE WINAPI ut_available_handle(void)
{
   return((HANDLE)(DWORD_PTR)43);
}
static DWORD WINAPI ut_door_read(BYTE *buffer, DWORD size)
{
   UT_ASSERT_EQ_UINT(1, size); buffer[0] = 0x5b; return(1);
}
DWORD WINAPI utm_WaitForSingleObject(HANDLE object, DWORD timeout)
{
   UT_ASSERT_EQ_PTR((HANDLE)(DWORD_PTR)43, object);
   ut_door_timeout = timeout;
   return(ut_wait_result);
}
#endif

#ifdef INCLUDE_SOCKET_COM
#define UT_CUSTOM_MOCK_recv
#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_select
#define UT_CUSTOM_MOCK_WSAGetLastError
#else
#define UT_CUSTOM_MOCK_poll
#endif
#define UT_WIRE_SIZE 1024
static long ut_wait_us[UT_WIRE_SIZE];
static unsigned ut_wait_calls;
static int ut_ready_result;
static short ut_ready_events;
static int ut_recv_results[UT_WIRE_SIZE];
static BYTE ut_recv_bytes[UT_WIRE_SIZE];
static unsigned ut_recv_calls;
static int ut_socket_error;
#ifdef ODPLAT_WIN32
int PASCAL utm_select(int count, fd_set FAR *read_set,
   fd_set FAR *write_set, fd_set FAR *error_set,
   const struct timeval FAR *timeout)
{
   UT_ASSERT_EQ_INT(46, count); UT_ASSERT_NOT_NULL(read_set);
   UT_ASSERT_NULL(write_set); UT_ASSERT_NULL(error_set);
   UT_ASSERT(ut_wait_calls < UT_WIRE_SIZE);
   UT_ASSERT(timeout == NULL || timeout->tv_sec == 0);
   ut_wait_us[ut_wait_calls++] = timeout == NULL ? -1 : timeout->tv_usec;
   return(ut_ready_result);
}
int PASCAL utm_WSAGetLastError(void) { return(ut_socket_error); }
int PASCAL utm_recv(SOCKET socket_handle, char FAR *buffer,
   int size, int flags)
#else
int utm_poll(struct pollfd *descriptors, nfds_t count, int timeout)
{
   UT_ASSERT_NOT_NULL(descriptors); UT_ASSERT_EQ_UINT(1, count);
   UT_ASSERT(ut_wait_calls < UT_WIRE_SIZE);
   ut_wait_us[ut_wait_calls++] = timeout == -1 ? -1 : timeout * 1000L;
   descriptors[0].revents = ut_ready_events;
   return(ut_ready_result);
}
ssize_t utm_recv(int socket_handle, void *buffer, size_t size, int flags)
#endif
{
   int result;
   UT_ASSERT_EQ_INT(45, socket_handle); UT_ASSERT_EQ_UINT(1, size);
   UT_ASSERT_EQ_INT(0, flags); UT_ASSERT(ut_recv_calls < UT_WIRE_SIZE);
   result = ut_recv_results[ut_recv_calls++];
   if(result == 1) *(BYTE *)buffer = ut_recv_bytes[ut_recv_calls - 1];
   return(result);
}
#endif

#ifdef INCLUDE_STDIO_COM
#define UT_CUSTOM_MOCK_isatty
#define UT_CUSTOM_MOCK_od_sleep
static int ut_terminal;
static unsigned ut_sleep_ms;
int utm_isatty(int descriptor)
{
   UT_ASSERT_EQ_INT(STDIN_FILENO, descriptor);
   return ut_terminal;
}
void ODCALL utm_od_sleep(tODMilliSec ms)
{
   ut_sleep_ms += ms;
}
#define UT_CUSTOM_MOCK_select
#define UT_CUSTOM_MOCK_read
static int ut_stdio_select[3];
static unsigned ut_stdio_select_calls;
static int ut_stdio_read_result;
static int ut_stdio_descriptor;
int utm_select(int count, fd_set *read_set, fd_set *write_set,
   fd_set *error_set, struct timeval *timeout)
{
   UT_ASSERT_EQ_INT(ut_stdio_descriptor + 1, count); UT_ASSERT_NOT_NULL(read_set);
   UT_ASSERT_NULL(write_set); UT_ASSERT_NULL(error_set);
   UT_ASSERT(ut_wait_calls < 16);
   ut_wait_us[ut_wait_calls++] = timeout == NULL ? -1 : timeout->tv_usec;
   return(ut_stdio_select[ut_stdio_select_calls++]);
}
ssize_t utm_read(int descriptor, void *buffer, size_t size)
{
   UT_ASSERT_EQ_INT(ut_stdio_descriptor, descriptor); UT_ASSERT_EQ_UINT(1, size);
   if(ut_stdio_read_result == 1) *(BYTE *)buffer = 0x5d;
   return(ut_stdio_read_result);
}
#endif

static void reset_get(void)
{
   unsigned index;
   memset(&ut_port, 0, sizeof(ut_port));
   ut_port.bIsOpen = TRUE; ut_port.btPort = 2; ut_inbound_size = 1;
#ifdef ODPLAT_DOS32
   ut_fossil_byte = 0x59;
#endif
#ifdef INCLUDE_UART_COM
   pbtRXQueue = ut_rx_queue; nRXQueueSize = 4; nRXOutIndex = 3;
   nRXChars = 1; nRXLowWaterMark = 0; btFlowControl = 0;
   nModemCtrlRegAddr = 0x3fc; ut_rx_queue[3] = 0x58;
   ut_disable_calls = ut_enable_calls = ut_port_writes = ut_idle_calls = 0;
   ut_port.pfIdleCallback = ut_supply_uart_byte;
#endif
#ifdef INCLUDE_WIN32_COM
   ut_port.hCommDev = (HANDLE)(DWORD_PTR)41; ut_timeout_state = kNotSet;
   ut_read_succeeds = TRUE; ut_bytes_read = 1; ut_clear_calls = 0;
#endif
#ifdef INCLUDE_DOOR32_COM
   ut_port.pfDoorGetAvailableEventHandle = ut_available_handle;
   ut_port.pfDoorRead = ut_door_read; ut_wait_result = WAIT_OBJECT_0;
#endif
#ifdef INCLUDE_SOCKET_COM
   ut_wait_calls = 0; ODMaxMSToWait = 0;
   ut_port.socket = 45; ut_ready_result = 1; ut_ready_events = POLLIN;
   ut_recv_calls = 0; ut_socket_error = 0;
   errno = 0;
   for(index = 0; index < UT_WIRE_SIZE; ++index) {
      ut_recv_results[index] = 1; ut_recv_bytes[index] = 0x5c;
   }
#endif
#ifdef INCLUDE_STDIO_COM
   ut_stdio_select_calls = 0; ut_stdio_read_result = 1;
   ut_sleep_ms = ut_terminal = 0;
   ut_stdio_descriptor = STDIN_FILENO;
   for(index = 0; index < 3; ++index) ut_stdio_select[index] = 1;
#endif
}

#ifdef INCLUDE_FOSSIL_COM
static void gets_fossil_bytes_and_reports_an_empty_nonblocking_queue(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodFOSSIL; ut_inbound_size = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
#if defined(__TURBOC__) || (defined(__WATCOMC__) && !defined(ODPLAT_DOS32))
   ut_fossil_clear(); ut_fossil_queue(0x59);
#endif
   reset_get(); ut_port.Method = kComMethodFOSSIL;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
#if defined(__TURBOC__) || (defined(__WATCOMC__) && !defined(ODPLAT_DOS32))
   ut_fossil_queue(0x59);
#endif
   reset_get(); ut_port.Method = kComMethodFOSSIL;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0x59, (BYTE)value);
}
#endif

#ifdef INCLUDE_UART_COM
static void gets_uart_bytes_with_queue_flow_and_wait_variants(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodUART; nRXChars = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodUART;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodUART; nRXChars = 0;
   nRXLowWaterMark = 1; btFlowControl = FLOW_RTSCTS;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0x58, (BYTE)value); UT_ASSERT_EQ_UINT(0, nRXOutIndex);
   UT_ASSERT_EQ_UINT(1, ut_idle_calls); UT_ASSERT_EQ_UINT(1, ut_port_writes);
   reset_get(); ut_port.Method = kComMethodUART; nRXOutIndex = 1;
   nRXLowWaterMark = 0; nRXChars = 2;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_UINT(2, nRXOutIndex); UT_ASSERT_EQ_UINT(0, ut_port_writes);
   reset_get(); ut_port.Method = kComMethodUART; nRXLowWaterMark = 1;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_UINT(0, ut_port_writes);
}
#endif

#ifdef INCLUDE_WIN32_COM
static void reports_win32_read_outcomes(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodWin32;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(kBlocking, ut_timeout_state);
   reset_get(); ut_port.Method = kComMethodWin32; ut_read_succeeds = FALSE;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(1, ut_clear_calls);
   reset_get(); ut_port.Method = kComMethodWin32; ut_bytes_read = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(kNonBlocking, ut_timeout_state);
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
}
#endif

#ifdef INCLUDE_DOOR32_COM
static void reports_door32_event_outcomes(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodDoor32;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0x5b, (BYTE)value);
   UT_ASSERT_EQ_UINT(INFINITE, ut_door_timeout);
   reset_get(); ut_port.Method = kComMethodDoor32; ut_wait_result = WAIT_TIMEOUT;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(0, ut_door_timeout);
   ODMaxMSToWait = 25;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(25, ut_door_timeout);
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
}
#endif

#ifdef INCLUDE_SOCKET_COM
static void reports_socket_readiness_receive_and_retry_outcomes(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodSocket; ut_ready_result = 0;
   ODMaxMSToWait = 250;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(200000, ut_wait_us[0]);
   reset_get(); ut_port.Method = kComMethodSocket; ut_ready_result = -1;
   ODMaxMSToWait = 100;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
#ifdef ODPLAT_WIN32
   reset_get(); ut_port.Method = kComMethodSocket; ut_ready_result = -1;
   ut_port.bTelnetSocket = TRUE;
   ut_port.TelnetInputState = kTelnetInputIAC;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(kTelnetInputData, ut_port.TelnetInputState);
   UT_ASSERT_EQ_INT(FALSE, ut_port.bTelnetAfterCR);
#endif
#ifndef ODPLAT_WIN32
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_ready_events = POLLHUP;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodSocket; ut_ready_events = 0;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
#endif
   reset_get(); ut_port.Method = kComMethodSocket;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0x5c, (BYTE)value);
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_recv_results[0] = SOCKET_ERROR; ut_recv_results[1] = 1;
   ut_socket_error = WSAEWOULDBLOCK; errno = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_UINT(2, ut_wait_calls);
   UT_ASSERT_EQ_INT(-1, ut_wait_us[0]);
   UT_ASSERT_EQ_INT(-1, ut_wait_us[1]);
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_recv_results[0] = SOCKET_ERROR;
   ut_socket_error = WSAEWOULDBLOCK; errno = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(1, ut_wait_calls);
   reset_get(); ut_port.Method = kComMethodSocket; ut_recv_results[0] = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_recv_results[0] = SOCKET_ERROR; ut_socket_error = 1; errno = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
}

static void waits_only_for_the_first_byte_of_a_burst(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_ready_result = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(0, ut_wait_us[0]);

   reset_get(); ut_port.Method = kComMethodSocket;
   ODMaxMSToWait = 25;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff; ut_recv_bytes[1] = 0xfb;
   ut_recv_bytes[2] = 1; ut_recv_bytes[3] = 'A';
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT('A', value);
   UT_ASSERT_EQ_UINT(4, ut_wait_calls);
   UT_ASSERT_EQ_INT(25000, ut_wait_us[0]);
   UT_ASSERT_EQ_INT(0, ut_wait_us[1]);
   UT_ASSERT_EQ_INT(0, ut_wait_us[2]);
   UT_ASSERT_EQ_INT(0, ut_wait_us[3]);
}

static void yields_during_a_continuously_readable_subnegotiation(void)
{
   char value = 0;
   tODResult result;
   unsigned calls = 0;
   reset_get();
   ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 255;
   ut_recv_bytes[1] = 250;
   ut_recv_bytes[UT_WIRE_SIZE - 3] = 255;
   ut_recv_bytes[UT_WIRE_SIZE - 2] = 240;
   ut_recv_bytes[UT_WIRE_SIZE - 1] = 'K';
   do
   {
      result = utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE);
      ++calls;
      if(result == kODRCNothingWaiting)
         UT_ASSERT_EQ_INT(kTelnetInputSubnegotiation, ut_port.TelnetInputState);
   } while(result == kODRCNothingWaiting && calls < UT_WIRE_SIZE);
   UT_ASSERT(calls > 1);
   UT_ASSERT_EQ_INT(kODRCSuccess, result);
   UT_ASSERT_EQ_INT('K', value);
   UT_ASSERT_EQ_UINT(UT_WIRE_SIZE, ut_recv_calls);

   ut_wait_calls = ut_recv_calls = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('K', value);
}

static void filters_telnet_negotiation_before_returning_data(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ODMaxMSToWait = OD_NO_TIMEOUT;
   ut_recv_bytes[0] = 0xff;
   ut_recv_bytes[1] = 0xfb;
   ut_recv_bytes[2] = 1;
   ut_recv_bytes[3] = 'A';
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('A', (BYTE)value);
   UT_ASSERT_EQ_UINT(4, ut_recv_calls);
   UT_ASSERT_EQ_INT(-1, ut_wait_us[3]);
}

#define UT_CUSTOM_MOCK_ODComFlushTelnet
#define UT_CUSTOM_MOCK_ODComTelnetStatus
static int ut_flush_failure, ut_report, ut_reports;
tODResult utm_ODComFlushTelnet(tPortInfo *port)
{
   static const BYTE query[] = {255,250,5,1,255,240,255,254,5};
   if(ut_flush_failure) return kODRCGeneralFailure;
   UT_ASSERT_EQ_INT(9, port->nTelnetPending);
   UT_ASSERT(memcmp(query, port->pTelnetPending, sizeof(query)) == 0);
   port->nTelnetPending = 0;
   return kODRCSuccess;
}
int utm_ODComTelnetStatus(const BYTE *data, unsigned length)
{
   UT_ASSERT_EQ_UINT(4, length);
   UT_ASSERT_EQ_INT(5, data[0]); UT_ASSERT_EQ_INT(0, data[1]);
   UT_ASSERT_EQ_INT(251, data[2]); UT_ASSERT_EQ_INT(0, data[3]);
   ++ut_reports;
   return ut_report;
}

static void accepts_only_a_complete_negotiated_status(void)
{
   static const BYTE report[] = {255,251,5,255,250,5,0,251,0,255,240,13};
   static const BYTE refuse[] = {255,253,5,255,252,5,'A'};
   static const BYTE malformed[] = {255,250,5,0,255,249,255,240,'A'};
   char value;
   tPortHandle h = ODPTR2HANDLE(&ut_port, tPortInfo);
   int i;
   ut_reports = 0;
   for(i = -1; i <= 1; ++i)
   {
      reset_get(); ut_port.Method = kComMethodSocket;
      ut_port.bTelnetSocket = TRUE;
      ut_port.btTelnetBinary = 2;
      ut_port.TelnetStatus = kStatusAwaitWill;
      ut_report = i;
      memcpy(ut_recv_bytes, report, sizeof(report));
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
      UT_ASSERT_EQ_INT(13, value);
      UT_ASSERT_EQ_INT(i < 0 ? 2 : i, ut_port.btTelnetBinary);
      UT_ASSERT_EQ_INT(i < 0 ? kStatusAwaitIs : kStatusReported, ut_port.TelnetStatus);
   }
   /* DONT STATUS releases the option. WONT must keep the last good snapshot. */
   memcpy(ut_recv_bytes, refuse, sizeof(refuse));
   ut_wait_calls = ut_recv_calls = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT(kStatusReported, ut_port.TelnetStatus);
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.btTelnetBinary = 3;
   ut_port.TelnetStatus = kStatusAwaitWill;
   memcpy(ut_recv_bytes, refuse, sizeof(refuse));
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT('A', value);
   UT_ASSERT_EQ_INT(kStatusOff, ut_port.TelnetStatus);
   UT_ASSERT_EQ_INT(3, ut_port.btTelnetBinary);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.TelnetStatus = kStatusAwaitIs;
   memcpy(ut_recv_bytes, malformed, sizeof(malformed));
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT('A', value);
   UT_ASSERT_EQ_INT(3, ut_reports);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.TelnetStatus = kStatusAwaitWill;
   ut_port.nTelnetPending = 1;
   ut_port.btTelnetSplit = 255;
   memcpy(ut_recv_bytes, report, sizeof(report));
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT(3, ut_reports);
   ut_port.btTelnetSplit = 0;
   ut_flush_failure = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComGetByte(h, &value, FALSE));
   ut_flush_failure = 0;
}

static void binary_status_supersedes_pending_nvt_padding(void)
{
   static const BYTE stream[] = {13,255,250,5,0,251,0,255,240,0,'A'};
   tPortHandle h = ODPTR2HANDLE(&ut_port, tPortInfo);
   char value;
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.TelnetStatus = kStatusAwaitIs;
   ut_report = 1;
   memcpy(ut_recv_bytes, stream, sizeof(stream));
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT(13, value);
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(h, &value, FALSE));
   UT_ASSERT_EQ_INT(0, value);
}

static void preserves_binary_payload_and_decodes_iac(void)
{
   static const BYTE input[] = {24,13,0,13,10,255,255};
   static const BYTE expected[] = {24,13,0,13,10,255};
   unsigned i;
   char value;
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.btTelnetBinary = 1;
   memcpy(ut_recv_bytes, input, sizeof(input));
   for(i = 0; i < sizeof(expected); ++i)
   {
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
         ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
      UT_ASSERT_EQ_INT(expected[i], (BYTE)value);
   }
}

static void delivers_cr_before_the_peer_sends_more_data(void)
{
   static const BYTE suffixes[] = {0, '\n'};
   static const BYTE stream[] = {'\r','\r',255,241,'\n','X','\r',255,255,0};
   static const BYTE expected[] = {'\r','\r','X','\r',255,0};
   unsigned i;
   char value;
   tPortHandle handle = ODPTR2HANDLE(&ut_port, tPortInfo);

   for(i = 0; i < sizeof(suffixes); ++i)
   {
      reset_get(); ut_port.Method = kComMethodSocket;
      ut_port.bTelnetSocket = TRUE;
      ut_recv_bytes[0] = '\r';
      ut_recv_results[1] = SOCKET_ERROR;
      ut_socket_error = WSAEWOULDBLOCK; errno = WSAEWOULDBLOCK;
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(handle, &value, FALSE));
      UT_ASSERT_EQ_INT('\r', value);
      UT_ASSERT_EQ_UINT(1, ut_recv_calls);
      UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComGetByte(handle, &value, FALSE));
      ut_recv_bytes[2] = suffixes[i]; ut_recv_bytes[3] = suffixes[i];
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(handle, &value, FALSE));
      UT_ASSERT_EQ_INT(suffixes[i], value);
      UT_ASSERT_EQ_UINT(4, ut_recv_calls);
   }

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   memcpy(ut_recv_bytes, stream, sizeof(stream));
   for(i = 0; i < sizeof(expected); ++i)
   {
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(handle, &value, TRUE));
      UT_ASSERT_EQ_INT(expected[i], (BYTE)value);
   }
}

static void decodes_telnet_data_and_preserves_stream_state(void)
{
   char value = 0;
   unsigned index;
   static const BYTE negotiation_commands[4] = {251, 252, 253, 254};

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE; ut_recv_bytes[0] = 'A';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('A', (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff; ut_recv_bytes[1] = 0xff;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0xff, (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = '\r'; ut_recv_bytes[1] = '\n';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('\r', (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = '\r'; ut_recv_bytes[1] = 0;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('\r', (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = '\r'; ut_recv_bytes[1] = 'B';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('\r', (BYTE)value);
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT('B', (BYTE)value);
   UT_ASSERT_EQ_UINT(2, ut_recv_calls);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff; ut_recv_bytes[1] = 241;
   ut_recv_bytes[2] = 'C';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('C', (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff; ut_recv_bytes[1] = 250;
   ut_recv_bytes[2] = 1; ut_recv_bytes[3] = 'x';
   ut_recv_bytes[4] = 0xff; ut_recv_bytes[5] = 0xff;
   ut_recv_bytes[6] = 'y'; ut_recv_bytes[7] = 0xff;
   ut_recv_bytes[8] = 240; ut_recv_bytes[9] = 'D';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('D', (BYTE)value);
   UT_ASSERT_EQ_UINT(10, ut_recv_calls);

   for(index = 0; index < 4; ++index)
   {
      reset_get(); ut_port.Method = kComMethodSocket;
      ut_port.bTelnetSocket = TRUE;
      ut_recv_bytes[0] = 0xff;
      ut_recv_bytes[1] = negotiation_commands[index];
      ut_recv_bytes[2] = 1; ut_recv_bytes[3] = 'E';
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
         ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
      UT_ASSERT_EQ_INT('E', (BYTE)value);
   }

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_port.TelnetInputState = (tTelnetInputState)99;
   ut_recv_bytes[0] = 'x'; ut_recv_bytes[1] = 'F';
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('F', (BYTE)value);
}

static void retains_or_discards_incomplete_telnet_sequences(void)
{
   char value = 0;

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff;
   ut_recv_results[1] = SOCKET_ERROR;
   ut_socket_error = WSAEWOULDBLOCK; errno = WSAEWOULDBLOCK;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(kTelnetInputIAC, ut_port.TelnetInputState);
   ut_recv_results[2] = 1; ut_recv_bytes[2] = 0xff;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(0xff, (BYTE)value);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = 0xff; ut_recv_results[1] = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(kTelnetInputData, ut_port.TelnetInputState);
   UT_ASSERT_EQ_INT(FALSE, ut_port.bTelnetAfterCR);

   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_recv_bytes[0] = '\r'; ut_recv_results[1] = SOCKET_ERROR;
   ut_socket_error = 1; errno = 1;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT('\r', value);
   UT_ASSERT_EQ_UINT(1, ut_recv_calls);
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(kTelnetInputData, ut_port.TelnetInputState);

#ifndef ODPLAT_WIN32
   reset_get(); ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE; ut_ready_result = -1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComGetByte(
      ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(kTelnetInputData, ut_port.TelnetInputState);
#endif
}
#endif

#ifdef INCLUDE_STDIO_COM
static void reports_stdio_select_and_read_outcomes(void)
{
   char value = 0;
   reset_get(); ut_port.Method = kComMethodStdIO;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   reset_get(); ut_port.Method = kComMethodStdIO;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(0, ut_wait_us[0]);
   reset_get(); ut_port.Method = kComMethodStdIO; ODMaxMSToWait = 250;
   ut_stdio_select[0] = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(200000, ut_wait_us[0]);
   reset_get(); ut_port.Method = kComMethodStdIO; ODMaxMSToWait = 100;
   ut_stdio_select[0] = -1; errno = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodStdIO;
   ODMaxMSToWait = OD_NO_TIMEOUT;
   ut_stdio_select[0] = -1; ut_stdio_select[1] = 1; errno = EINTR;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_INT(200000, ut_wait_us[0]);
   UT_ASSERT_EQ_INT(0, ut_wait_us[1]);
   reset_get(); ut_port.Method = kComMethodStdIO;
   ODMaxMSToWait = 20; errno = EINTR;
   ut_stdio_select[0] = ut_stdio_select[1] = -1;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(2, ut_stdio_select_calls);
   UT_ASSERT(ut_sleep_ms > 0 && ut_sleep_ms <= 10);
   reset_get(); ut_port.Method = kComMethodStdIO;
   ODMaxMSToWait = 10; ut_stdio_select[0] = -1; errno = EINTR;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   reset_get(); ut_port.Method = kComMethodStdIO;
   ut_stdio_select[0] = -1; errno = EAGAIN;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodStdIO; ut_stdio_read_result = 0;
   UT_ASSERT_EQ_INT(kODRCEndOfFile,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(kODRCEndOfFile,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(1, ut_stdio_select_calls);
   reset_get(); ut_port.Method = kComMethodStdIO; ut_stdio_read_result = 0;
   ut_terminal = 1; ODMaxMSToWait = 2;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT(ut_sleep_ms > 0 && ut_sleep_ms <= 2);
   ut_ready_result = 0;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   ut_ready_result = 1;
   ut_ready_events = POLLHUP;
   UT_ASSERT_EQ_INT(kODRCEndOfFile,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodStdIO; ut_stdio_read_result = -1;
   errno = EAGAIN;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT_EQ_UINT(0, ut_sleep_ms);
   errno = EINTR; ODMaxMSToWait = 50;
   UT_ASSERT_EQ_INT(kODRCNothingWaiting,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   UT_ASSERT(ut_sleep_ms > 0 && ut_sleep_ms <= 10);
   errno = EBADF;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
   reset_get(); ut_port.Method = kComMethodStdIO;
   ut_port.bUsingClientsHandle = TRUE; ut_stdio_descriptor = ut_port.socket = 45;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, TRUE));
   UT_ASSERT_EQ_INT(0x5d, (BYTE)value);
}
#endif

static void accepts_an_unknown_method(void)
{
   char value = 0;
   reset_get(); ut_port.Method = (tComMethod)99;
   UT_ASSERT_EQ_INT(kODRCSuccess,
      utt_ODComGetByte(ODPTR2HANDLE(&ut_port, tPortInfo), &value, FALSE));
}

static const UTTestCase ut_cases[] = {
#ifdef INCLUDE_FOSSIL_COM
   {"FOSSIL", gets_fossil_bytes_and_reports_an_empty_nonblocking_queue},
#endif
#ifdef INCLUDE_UART_COM
   {"UART", gets_uart_bytes_with_queue_flow_and_wait_variants},
#endif
#ifdef INCLUDE_WIN32_COM
   {"Win32", reports_win32_read_outcomes},
#endif
#ifdef INCLUDE_DOOR32_COM
   {"Door32", reports_door32_event_outcomes},
#endif
#ifdef INCLUDE_SOCKET_COM
   {"socket readiness", waits_only_for_the_first_byte_of_a_burst},
   {"socket", reports_socket_readiness_receive_and_retry_outcomes},
   {"Telnet work limit", yields_during_a_continuously_readable_subnegotiation},
   {"Telnet negotiation", filters_telnet_negotiation_before_returning_data},
   {"Telnet immediate CR", delivers_cr_before_the_peer_sends_more_data},
   {"Telnet STATUS", accepts_only_a_complete_negotiated_status},
   {"Telnet STATUS after CR", binary_status_supersedes_pending_nvt_padding},
   {"Telnet binary receive", preserves_binary_payload_and_decodes_iac},
   {"Telnet data", decodes_telnet_data_and_preserves_stream_state},
   {"Telnet incomplete", retains_or_discards_incomplete_telnet_sequences},
#endif
#ifdef INCLUDE_STDIO_COM
   {"stdio", reports_stdio_select_and_read_outcomes},
#endif
   {"unknown", accepts_an_unknown_method}
};
