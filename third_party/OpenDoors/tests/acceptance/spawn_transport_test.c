#include <stdlib.h>
#ifdef _WIN32
#include <winsock2.h>
#include "windows_socket_pair.h"
typedef SOCKET TestSocket;
#else
#include <errno.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int TestSocket;
#define OD_ACCEPTANCE_NO_LOCAL_CONFIG
#endif
#include "test_support.h"

static int RoundTrip(TestSocket peer, char key)
{
   INT sent;
   char buffer[128];
   int count;
   tODInputEvent event;

   OD_TEST_CHECK(od_send(&key, 1, &sent, 1000) == OD_SEND_OK && sent == 1);
   /* The initial Telnet offer can precede the data byte. */
   do
   {
      count = (int)recv(peer, buffer, sizeof(buffer), 0);
      OD_TEST_CHECK(count > 0);
   } while(buffer[count - 1] != key);
   OD_TEST_CHECK(send(peer, &key, 1, 0) == 1);
   OD_TEST_CHECK(od_get_input(&event, 1000, GETIN_RAW));
   OD_TEST_CHECK(event.bFromRemote && event.chKeyPress == key);
   return(0);
}

#ifdef ODPLAT_WIN32
int main(int argc, char **argv)
{
   SOCKET door, peer;
   DWORD flags;
   char descriptor[32];
   const char *args[] = {argv[0], descriptor, NULL};

   if(argc == 2)
   {
      WSADATA data;
      int type, size = sizeof(type);
      OD_TEST_CHECK(WSAStartup(MAKEWORD(2, 2), &data) == 0);
      door = (SOCKET)_strtoui64(argv[1], NULL, 10);
      OD_TEST_CHECK(getsockopt(door, SOL_SOCKET, SO_TYPE, (char *)&type, &size)
         == SOCKET_ERROR);
      WSACleanup();
      return(0);
   }

   ODTestConfigureLocal();
   OD_TEST_CHECK(ODTestCreateSocketPair(&door, &peer));
   OD_TEST_CHECK(SetHandleInformation((HANDLE)door, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT));
   OD_TEST_CHECK(SetHandleInformation((HANDLE)peer, HANDLE_FLAG_INHERIT, 0));
   sprintf(descriptor, "%llu", (unsigned long long)door);
   od_control.baud = od_control.od_connect_speed = 38400;
   od_control.od_use_socket = TRUE;
   od_control.od_open_handle = (DWORD_PTR)door;
   od_init();
   OD_TEST_CHECK(RoundTrip(peer, 'A') == 0);
   OD_TEST_CHECK(od_spawnvpe(P_WAIT, argv[0], args, NULL) == 0);
   OD_TEST_CHECK(GetHandleInformation((HANDLE)door, &flags) && (flags & HANDLE_FLAG_INHERIT));
   OD_TEST_CHECK(RoundTrip(peer, 'B') == 0);
   OD_TEST_CHECK(od_spawnvpe(P_WAIT, "missing-spawn-program.exe", args, NULL) == -1);
   OD_TEST_CHECK(GetHandleInformation((HANDLE)door, &flags) && (flags & HANDLE_FLAG_INHERIT));
   OD_TEST_CHECK(RoundTrip(peer, 'C') == 0);
   od_exit(0, FALSE);
   closesocket(peer);
   WSACleanup();
   return(0);
}
#else
int main(int argc, char **argv)
{
   int fd[2], flags, telnet, result;
   char descriptor[32];
   const char *args[] = {argv[0], "child", descriptor, NULL};
   FILE *drop;
   const char *path;
   tODInputEvent event;
   static const BYTE prefix[] = {255, 251};
   static const BYTE suffix[] = {5, 'X'};

   if(argc == 3 && strcmp(argv[1], "child") == 0)
      return(fcntl(atoi(argv[2]), F_GETFD) == -1 && errno == EBADF ? 0 : 1);
   OD_TEST_CHECK(argc == 2);
   telnet = strcmp(argv[1], "telnet") == 0;
   OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, fd) == 0);
   if(strcmp(argv[1], "serial") == 0)
   {
      OD_TEST_CHECK(dup2(fd[0], 0) == 0);
      if(fd[0] != 0) close(fd[0]);
      fd[0] = 0;
   }
   OD_TEST_CHECK(fcntl(fd[1], F_SETFD, FD_CLOEXEC) == 0);
   flags = fcntl(fd[0], F_GETFD);
   OD_TEST_CHECK(flags >= 0);
   sprintf(descriptor, "%d", fd[0]);
   path = telnet ? "door32.sys" : "spawn.drp";
   drop = fopen(path, "w");
   OD_TEST_CHECK(drop != NULL);
   if(telnet)
      fprintf(drop, "2\n%d\n38400\nAcceptance\n17\nFixture Caller\nAlias\n42\n60\n1\n3\n", fd[0]);
   else
   {
      fprintf(drop, "1.0\n%s\n%d\nFixture Caller\nfixture-user\n80\n25\nY\nN\n"
         "1.332\n\nIBM437\nen-US\nFixture BBS\nTest Board\nTest Sysop\n90\n1\nN\n", argv[1], fd[0]);
   }
   OD_TEST_CHECK(fclose(drop) == 0);
   strcpy(od_control.info_path, path);
   od_control.od_disable = DIS_NAME_PROMPT | DIS_CARRIERDETECT |
      DIS_TIMEOUT | DIS_BPS_SETTING | DIS_LOCAL_INPUT;
   od_control.od_silent_mode = od_control.od_nocopyright = od_control.od_noexit = TRUE;
   od_control.od_errorlevel[ERRORLEVEL_CRITICAL] = 97;
   od_init();
   OD_TEST_CHECK(od_control.od_info_type == (telnet ? DOOR32SYS : BBSDEVDRP));
   OD_TEST_CHECK(RoundTrip(fd[1], 'A') == 0);
   if(telnet)
   {
      OD_TEST_CHECK(write(fd[1], prefix, sizeof(prefix)) == sizeof(prefix));
      OD_TEST_CHECK(!od_get_input(&event, 30, GETIN_RAW));
   }
   result = od_spawnvpe(P_WAIT, argv[0], args, NULL);
   OD_TEST_CHECK(result == 0);
   OD_TEST_CHECK(fcntl(fd[0], F_GETFD) == flags);
   if(telnet)
   {
      OD_TEST_CHECK(write(fd[1], suffix, sizeof(suffix)) == sizeof(suffix));
      OD_TEST_CHECK(od_get_input(&event, 1000, GETIN_RAW) && event.chKeyPress == 'X');
   }
   OD_TEST_CHECK(RoundTrip(fd[1], 'B') == 0);
   OD_TEST_CHECK(od_spawnvpe(P_WAIT, "./missing-spawn-program", args, NULL) == -1);
   OD_TEST_CHECK(fcntl(fd[0], F_GETFD) == flags);
   OD_TEST_CHECK(RoundTrip(fd[1], 'C') == 0);
   od_exit(0, FALSE);
   close(fd[1]);
   remove(path);
   return(0);
}
#endif
