/* Run the same Win32 executable under Wine's win95 and nt40 profiles. */
#include <stdio.h>
#include <string.h>

#include "OpenDoor.h"
#include "ODConsole.h"

#define CHECK(condition) do { if(!(condition)) { \
   fprintf(log, "line %d failed: %s (last error %lu)\n", __LINE__, \
      #condition, (unsigned long)GetLastError()); \
   return(1); \
} } while(0)

int main(int argc, char **argv)
{
   static const BYTE cells[] = {0x82, 7, 0xb3, 30, 1, 48, 0x7f, 3};
   static const WCHAR glyphs[] = {0x00e9, 0x2502, 0x263a, 0x2302};
   OSVERSIONINFOA version = {0};
   CHAR_INFO screen[4];
   COORD size = {4, 1}, origin = {0, 0};
   SMALL_RECT region = {0, 0, 3, 0};
   INPUT_RECORD record;
   HANDLE input, output;
   BOOL legacy;
   DWORD count;
   unsigned i;
   WORD key;
   BYTE shift;
   FILE *log = fopen("console.log", "w");

   if(!log)
      return(1);
   setbuf(log, NULL);
   CHECK(argc == 2);
   legacy = strcmp(argv[1], "win95") == 0;
   CHECK(legacy || strcmp(argv[1], "nt40") == 0);
   version.dwOSVersionInfoSize = sizeof(version);
   CHECK(GetVersionExA(&version));
   fprintf(log, "%s: platform %lu, version %lu.%lu\n", argv[1],
      version.dwPlatformId, version.dwMajorVersion, version.dwMinorVersion);
   CHECK(version.dwPlatformId == (legacy ? VER_PLATFORM_WIN32_WINDOWS
      : VER_PLATFORM_WIN32_NT));
   CHECK(version.dwMajorVersion == 4 && version.dwMinorVersion == 0);

   /* Own the console so the test never changes the invoking terminal. */
   FreeConsole();
   CHECK(AllocConsole());
   input = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   output = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   CHECK(input != INVALID_HANDLE_VALUE && output != INVALID_HANDLE_VALUE);
   CHECK(SetConsoleCP(850) && SetConsoleOutputCP(866));
   CHECK(ODConsoleInitialize(80, 25));
   fprintf(log, "Active code pages %u/%u\n", GetConsoleCP(), GetConsoleOutputCP());
   CHECK(GetConsoleCP() == (legacy ? 437 : 850));
   CHECK(GetConsoleOutputCP() == (legacy ? 437 : 866));

   CHECK(ODConsoleWrite(cells, 4, 1, 0, 0, FALSE));
   if(legacy)
      CHECK(ReadConsoleOutputA(output, screen, size, origin, &region));
   else
      CHECK(ReadConsoleOutputW(output, screen, size, origin, &region));
   CHECK(region.Right == 3 && region.Bottom == 0);
   for(i = 0; i < 4; ++i)
   {
      if(legacy)
         CHECK((BYTE)screen[i].Char.AsciiChar == cells[2 * i]);
      else
         CHECK(screen[i].Char.UnicodeChar == glyphs[i]);
      CHECK(screen[i].Attributes == cells[2 * i + 1]);
   }

   /* Greek alpha is CP437 byte E0 and cannot pass through CP850. */
   CHECK(FlushConsoleInputBuffer(input));
   memset(&record, 0, sizeof(record));
   record.EventType = KEY_EVENT;
   record.Event.KeyEvent.bKeyDown = TRUE;
   record.Event.KeyEvent.wRepeatCount = 1;
   record.Event.KeyEvent.wVirtualScanCode = 0x1e;
   record.Event.KeyEvent.wVirtualKeyCode = 'A';
   if(legacy)
   {
      record.Event.KeyEvent.uChar.AsciiChar = (CHAR)0xe0;
      CHECK(WriteConsoleInputA(input, &record, 1, &count));
   }
   else
   {
      record.Event.KeyEvent.uChar.UnicodeChar = 0x03b1;
      CHECK(WriteConsoleInputW(input, &record, 1, &count));
   }
   CHECK(count == 1);
   CHECK(ODConsoleReadKey(&key, &shift));
   CHECK(key == MAKEWORD(0xe0, 0x1e) && shift == 0);
   ODConsoleShutdown();
   CHECK(GetConsoleCP() == 850 && GetConsoleOutputCP() == 866);
   CloseHandle(input);
   CloseHandle(output);
   FreeConsole();
   fprintf(log, "PASS %s console I/O and code page restoration\n", argv[1]);
   return(fclose(log) != 0);
}
