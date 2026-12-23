#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include "OpenDoor.h"
#include "ODCore.h"

#define CHECK(expr) do { if(!(expr)) { fprintf(stderr, "%d: %s\n", __LINE__, #expr); return 1; } } while(0)

enum reply { silent, refused, reported };

static int session(const char *env, const char *option, int rx, int tx,
   enum reply response)
{
   int fd[2], count, inherited, flags;
   INT sent;
   char *args[] = {"door", "-TELNETBINARY", (char *)option};
   tPortHandle port;
   BYTE wire[32];
   BYTE frame[] = {0x18, 13, 0, 255};
   static const BYTE encoded[] = {0x18, 13, 0, 0, 255, 255};
   static const BYTE binary[] = {0x18, 13, 0, 255, 255};
   static const BYTE offer[] = {255, 251, 5};
   BYTE status[20] = {255, 250, 5, 0, 251, 5};
   int length = 6;
   static const BYTE request[] = {255, 250, 5, 1, 255, 240};
   static const BYTE decline[] = {255, 252, 5};
   const BYTE *input = rx ? binary : encoded;
   const BYTE *output = tx ? binary : encoded;
   int in_size = rx ? sizeof(binary) : sizeof(encoded);
   int out_size = tx ? sizeof(binary) : sizeof(encoded);

   CHECK(setenv("OPENDOORS_TELNET_BINARY", env, 1) == 0);
   if(option) od_parse_cmd_line(3, args);
   CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, fd) == 0);
   inherited = dup(fd[0]);
   CHECK(inherited >= 0);
   flags = fcntl(inherited, F_GETFL);
   CHECK(flags >= 0 && !(flags & O_NONBLOCK));
   CHECK(ODComAlloc(&port) == kODRCSuccess);
   CHECK(ODComSetPreferredMethod(port, kComMethodTelnetSocket) == kODRCSuccess);
   CHECK(ODComOpenFromExistingHandle(port, fd[0]) == kODRCSuccess);
   CHECK(fcntl(inherited, F_GETFL) == (flags | O_NONBLOCK));
   CHECK(recv(fd[1], wire, 3, MSG_DONTWAIT) == 3);
   CHECK(wire[0] == 255 && wire[1] == 253 && wire[2] == 5);
   if(response == reported)
   {
      CHECK(write(fd[1], offer, sizeof(offer)) == sizeof(offer));
      CHECK(ODComGetBuffer(port, wire, sizeof(wire), &count) == kODRCSuccess);
      CHECK(count == 0);
      CHECK(recv(fd[1], wire, 6, MSG_DONTWAIT) == 6);
      CHECK(memcmp(wire, request, 6) == 0);
      /* The peer reports its own send and receive directions, then
       * acknowledges DONT STATUS. Fragment the subnegotiation. */
      if(rx) { status[length++] = 251; status[length++] = 0; }
      if(tx) { status[length++] = 253; status[length++] = 0; }
      status[length++] = 255; status[length++] = 240;
      CHECK(write(fd[1], status, 5) == 5);
      CHECK(ODComGetBuffer(port, wire, sizeof(wire), &count) == kODRCSuccess);
      CHECK(count == 0);
      CHECK(write(fd[1], status + 5, length - 5) == length - 5);
   }
   if(response != silent)
      CHECK(write(fd[1], decline, sizeof(decline)) == sizeof(decline));
   CHECK(write(fd[1], input, in_size) == in_size);
   CHECK(ODComGetBuffer(port, wire, sizeof(wire), &count) == kODRCSuccess);
   CHECK(count == sizeof(frame) && memcmp(wire, frame, sizeof(frame)) == 0);
   if(response == reported)
   {
      CHECK(recv(fd[1], wire, 3, MSG_DONTWAIT) == 3);
      CHECK(wire[0] == 255 && wire[1] == 254 && wire[2] == 5);
   }
   CHECK(ODComSendBuffer(port, frame, sizeof(frame), OD_NO_TIMEOUT) == kODRCSuccess);
   CHECK(recv(fd[1], wire, sizeof(wire), MSG_DONTWAIT) == out_size);
   CHECK(memcmp(wire, output, out_size) == 0);
   CHECK(ODComSendSome(port, frame, sizeof(frame), &sent) == kODRCSuccess);
   CHECK(sent == sizeof(frame));
   CHECK(recv(fd[1], wire, sizeof(wire), MSG_DONTWAIT) == out_size);
   CHECK(memcmp(wire, output, out_size) == 0);
   /* The client can wait for a reply immediately after pressing Enter. */
   CHECK(write(fd[1], "\r", 1) == 1);
   CHECK(ODComGetBuffer(port, wire, sizeof(wire), &count) == kODRCSuccess);
   CHECK(count == 1 && wire[0] == 13);
   CHECK(ODComClose(port) == kODRCSuccess);
   CHECK(ODComFree(port) == kODRCSuccess);
   CHECK(fcntl(inherited, F_GETFL) == (flags | O_NONBLOCK));
   close(inherited);
   close(fd[1]);
   return 0;
}

int main(void)
{
   int failures = session("invalid", NULL, 0, 0, silent);
   failures += session("RX", NULL, 1, 0, refused);
   failures += session("NONE", "tx", 0, 1, silent);
   failures += session("RX", "NONE", 0, 0, refused);
   failures += session("TX", "BOTH", 1, 1, refused);
   failures += session("NONE", "TX", 1, 0, reported);
   failures += session("NONE", "RX", 0, 1, reported);
   failures += session("RX", "BOTH", 0, 0, reported);
   failures += session("TX", "NONE", 1, 1, reported);
   return failures;
}
