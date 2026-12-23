#ifdef INCLUDE_SOCKET_COM
#define UT_CUSTOM_MOCK_getenv
#define UT_CUSTOM_MOCK_ODComParseTelnetBinary
#define UT_CUSTOM_MOCK_ODComFlushTelnet
static const char *ut_mode;
static int ut_parsed;
static unsigned ut_probes;
static int ut_fail_probe;
int utm_ODComParseTelnetBinary(const char *mode)
{
   UT_ASSERT_EQ_PTR(ut_mode, mode);
   return ut_parsed;
}
tODResult utm_ODComFlushTelnet(tPortInfo *port)
{
   UT_ASSERT_EQ_INT(3, port->nTelnetPending);
   UT_ASSERT_EQ_INT(255, port->pTelnetPending[0]);
   UT_ASSERT_EQ_INT(253, port->pTelnetPending[1]);
   UT_ASSERT_EQ_INT(5, port->pTelnetPending[2]);
   ++ut_probes;
   return ut_fail_probe ? kODRCGeneralFailure : kODRCSuccess;
}
static unsigned ut_env_calls;
int strcmp(const char *, const char *);
char *utm_getenv(const char *name)
{
   ++ut_env_calls;
   UT_ASSERT_EQ_INT(0, strcmp(name, "OPENDOORS_TELNET_BINARY"));
   return (char *)ut_mode;
}


#define UT_CUSTOM_MOCK_getsockopt
#define UT_CUSTOM_MOCK_setsockopt

static int ut_expected_socket;
static unsigned ut_get_option_calls;
static unsigned ut_set_option_calls;

#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_ioctlsocket
static unsigned ut_mode_calls;
static int ut_mode_result;

int PASCAL utm_ioctlsocket(SOCKET socket_handle, long command, u_long FAR *value)
{
   ++ut_mode_calls;
   UT_ASSERT_EQ_INT(42, socket_handle);
   UT_ASSERT((long)FIONBIO == command);
   UT_ASSERT_NOT_NULL(value);
   UT_ASSERT_EQ_UINT(1, *value);
   return(ut_mode_result);
}

int PASCAL utm_getsockopt(SOCKET socket_handle, int level, int option,
   char FAR *value, int FAR *length)
#else
#define UT_CUSTOM_MOCK_fcntl
static int ut_flags;
static int ut_set_result;
static unsigned ut_get_flags_calls, ut_set_flags_calls;
int utm_fcntl(int fd, int command, ...)
{
   va_list ap;
   UT_ASSERT_EQ_INT(ut_expected_socket, fd);
   if(command == F_GETFL)
   {
      ++ut_get_flags_calls;
      return ut_flags;
   }
   UT_ASSERT_EQ_INT(F_SETFL, command);
   ++ut_set_flags_calls;
   va_start(ap, command);
   UT_ASSERT_EQ_INT(ut_flags | O_NONBLOCK, va_arg(ap, int));
   va_end(ap);
   return ut_set_result;
}

int utm_getsockopt(int socket_handle, int level, int option, void *value,
   socklen_t *length)
#endif
{
#ifdef ODPLAT_NIX
   UT_ASSERT_EQ_UINT(1, ut_get_flags_calls);
   UT_ASSERT_EQ_UINT((ut_flags & O_NONBLOCK) ? 0 : 1, ut_set_flags_calls);
#endif
   ++ut_get_option_calls;
   UT_ASSERT_EQ_INT(ut_expected_socket, socket_handle);
   UT_ASSERT_EQ_INT(IPPROTO_TCP, level);
   UT_ASSERT_EQ_INT(TCP_NODELAY, option);
   UT_ASSERT_NOT_NULL(value);
   UT_ASSERT_NOT_NULL(length);
   UT_ASSERT_EQ_UINT(sizeof(int), *length);
   *(int *)value = 7;
   return(0);
}

#ifdef ODPLAT_WIN32
int PASCAL utm_setsockopt(SOCKET socket_handle, int level, int option,
   const char FAR *value, int length)
#else
int utm_setsockopt(int socket_handle, int level, int option,
   const void *value, socklen_t length)
#endif
{
   ++ut_set_option_calls;
   UT_ASSERT_EQ_INT(ut_expected_socket, socket_handle);
   UT_ASSERT_EQ_INT(IPPROTO_TCP, level);
   UT_ASSERT_EQ_INT(TCP_NODELAY, option);
   UT_ASSERT_NOT_NULL(value);
   UT_ASSERT_EQ_UINT(sizeof(int), length);
   UT_ASSERT_EQ_UINT(1, ut_get_option_calls);
   UT_ASSERT_EQ_INT(TRUE, *(const int *)value);
   return(0);
}
#endif

static tPortInfo ut_port;

static void reset_existing_handle(void)
{
   memset(&ut_port, 0, sizeof(ut_port));
#ifdef INCLUDE_SOCKET_COM
   ut_expected_socket = 42;
   nODTelnetBinary = -1; ut_probes = 0; ut_fail_probe = 0;
   ut_mode = NULL; ut_env_calls = 0;
   ut_get_option_calls = 0;
   ut_set_option_calls = 0;
#ifdef ODPLAT_WIN32
   ut_mode_calls = 0;
   ut_mode_result = 0;
#else
   ut_flags = O_RDWR | O_APPEND;
   ut_set_result = 0;
   ut_get_flags_calls = ut_set_flags_calls = 0;
#endif
#endif
}

#ifdef INCLUDE_SOCKET_COM
static void reads_inherited_telnet_modes_only_on_telnet_sockets(void)
{
   static const char *modes[] = {NULL, "NONE", "RX", "TX", "BOTH", "invalid", "RX"};
   static const int values[] = {-1, 0, 1, 2, 3, -1, 1};
   unsigned i;
   for(i = 0; i < sizeof(modes) / sizeof(modes[0]); ++i)
   {
      reset_existing_handle();
      ut_port.Method = kComMethodSocket;
      ut_port.bTelnetSocket = TRUE;
      ut_mode = modes[i];
      ut_parsed = values[i];
      if(i == 6) nODTelnetBinary = 0;
      UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
         ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
      UT_ASSERT_EQ_UINT(i == 6 ? 0 : 1, ut_env_calls);
      UT_ASSERT_EQ_UINT(1, ut_set_option_calls);
      UT_ASSERT_EQ_UINT(1, ut_probes);
      UT_ASSERT_EQ_INT(i == 6 || values[i] < 0 ? 0 : values[i], ut_port.btTelnetBinary);
   }
   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_fail_probe = 1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT(!ut_port.bIsOpen);
}

static void adopts_a_socket_and_disables_nagle(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_port.TelnetInputState = kTelnetInputSubnegotiation;
   ut_port.bTelnetAfterCR = TRUE;
   ut_port.btTelnetBinary = 0xa5;
   ut_port.btTelnetSplit = 0xff;
   ut_port.bTelnetCompleted = TRUE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT_EQ_INT(42, ut_port.socket);
   UT_ASSERT_EQ_UINT(0, ut_env_calls);
   UT_ASSERT_EQ_UINT(0, ut_probes);
   UT_ASSERT_EQ_INT(7, ut_port.old_delay);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bIsOpen);
   UT_ASSERT_EQ_INT(kTelnetInputData, ut_port.TelnetInputState);
   UT_ASSERT_EQ_INT(FALSE, ut_port.bTelnetAfterCR);
   UT_ASSERT_EQ_INT(0, ut_port.btTelnetBinary);
   UT_ASSERT_EQ_INT(0, ut_port.btTelnetSplit);
   UT_ASSERT(!ut_port.bTelnetCompleted);
   UT_ASSERT_EQ_UINT(1, ut_get_option_calls);
   UT_ASSERT_EQ_UINT(1, ut_set_option_calls);
#ifdef ODPLAT_WIN32
   UT_ASSERT_EQ_UINT(1, ut_mode_calls);
#endif
}

#ifdef ODPLAT_WIN32
static void rejects_socket_if_nonblocking_setup_fails(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_mode_result = SOCKET_ERROR;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT_EQ_UINT(1, ut_mode_calls);
   UT_ASSERT(!ut_port.bIsOpen);
   UT_ASSERT_EQ_UINT(0, ut_set_option_calls);
}
#else
static void checks_socket_flags_before_adoption(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_flags = -1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT_EQ_UINT(0, ut_set_flags_calls);
   UT_ASSERT_EQ_UINT(0, ut_get_option_calls);
   UT_ASSERT(!ut_port.bIsOpen);

   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_port.bTelnetSocket = TRUE;
   ut_set_result = -1;
   UT_ASSERT_EQ_INT(kODRCGeneralFailure, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT_EQ_UINT(1, ut_set_flags_calls);
   UT_ASSERT_EQ_UINT(0, ut_get_option_calls);
   UT_ASSERT_EQ_UINT(0, ut_probes);
   UT_ASSERT(!ut_port.bIsOpen);

   reset_existing_handle();
   ut_port.Method = kComMethodSocket;
   ut_flags |= O_NONBLOCK;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)42));
   UT_ASSERT_EQ_UINT(0, ut_set_flags_calls);
}
#endif
#endif

static void handles_a_non_socket_native_handle(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodWin32;
#ifdef INCLUDE_WIN32_COM
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)43));
   UT_ASSERT_EQ_PTR((HANDLE)(DWORD_PTR)43, ut_port.hCommDev);
   UT_ASSERT_EQ_INT(kNotSet, ut_port.ReadTimeoutState);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bUsingClientsHandle);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bIsOpen);
#else
   UT_ASSERT_EQ_INT(kODRCInvalidCall, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)43));
   UT_ASSERT_EQ_INT(FALSE, ut_port.bUsingClientsHandle);
   UT_ASSERT_EQ_INT(FALSE, ut_port.bIsOpen);
#endif
}

#ifdef ODPLAT_NIX
static void adopts_a_posix_descriptor(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodStdIO;
   ut_port.bStdioEOF = TRUE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)44));
   UT_ASSERT(!ut_port.bStdioEOF);
   UT_ASSERT_EQ_INT(44, ut_port.socket);
   UT_ASSERT_EQ_UINT(0, ut_get_flags_calls);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bUsingClientsHandle);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bIsOpen);
}
#endif

#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
static void resolves_the_default_method_for_a_supplied_handle(void)
{
   reset_existing_handle();
   ut_port.Method = kComMethodUnspecified;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)46));
   UT_ASSERT_EQ_INT(TRUE, ut_port.bUsingClientsHandle);
   UT_ASSERT_EQ_INT(TRUE, ut_port.bIsOpen);
#ifdef ODPLAT_NIX
   UT_ASSERT_EQ_INT(kComMethodStdIO, ut_port.Method);
   UT_ASSERT_EQ_INT(46, ut_port.socket);
   reset_existing_handle();
   ut_port.Method = kComMethodStdIO;
   UT_ASSERT_EQ_INT(kODRCInvalidCall, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)FD_SETSIZE));
   UT_ASSERT(!ut_port.bIsOpen);
   ut_port.Method = kComMethodSocket;
   UT_ASSERT_EQ_INT(kODRCInvalidCall, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)INT_MAX + 1));
   UT_ASSERT(!ut_port.bIsOpen);
   ut_expected_socket = FD_SETSIZE;
   UT_ASSERT_EQ_INT(kODRCSuccess, utt_ODComOpenFromExistingHandle(
      ODPTR2HANDLE(&ut_port, tPortInfo), (DWORD_PTR)FD_SETSIZE));
   UT_ASSERT_EQ_INT(FD_SETSIZE, ut_port.socket);
   UT_ASSERT(ut_port.bIsOpen);
#else
   UT_ASSERT_EQ_INT(kComMethodWin32, ut_port.Method);
   UT_ASSERT_EQ_PTR((HANDLE)(DWORD_PTR)46, ut_port.hCommDev);
#endif
}
#endif

static const UTTestCase ut_cases[] = {
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
   {"default handle method", resolves_the_default_method_for_a_supplied_handle},
#endif
#ifdef INCLUDE_SOCKET_COM
   {"Telnet modes", reads_inherited_telnet_modes_only_on_telnet_sockets},
   {"socket", adopts_a_socket_and_disables_nagle},
#ifdef ODPLAT_WIN32
   {"socket mode failure", rejects_socket_if_nonblocking_setup_fails},
#else
   {"socket flags", checks_socket_flags_before_adoption},
#endif
#endif
   {"native handle", handles_a_non_socket_native_handle},
#ifdef ODPLAT_NIX
   {"POSIX descriptor", adopts_a_posix_descriptor}
#endif
};
