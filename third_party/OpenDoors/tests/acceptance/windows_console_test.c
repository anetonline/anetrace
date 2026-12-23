#include <winsock2.h>
#include <windows.h>
#include <wchar.h>

#include "test_support.h"

static unsigned personalityCalls;
static unsigned mpsCalls;
static unsigned kernelExecCalls;
static BYTE personalityOperation;
static BOOL writerResult;
static char promptTitle[40];
static char expectedName[40];

/* Read screen cells independently of the host console code page. The
 * ASCII markers share rows with CP437 box drawing and shading glyphs. */
static BOOL ODTestScreenContains(HANDLE output, const char *marker)
{
   CONSOLE_SCREEN_BUFFER_INFO info;
   COORD origin = {0, 0};
   WCHAR cells[8192], wideMarker[40];
   DWORD count, cellsRead;

   if(!GetConsoleScreenBufferInfo(output, &info)
      || !MultiByteToWideChar(CP_ACP, 0, marker, -1, wideMarker, 40))
      return(FALSE);
   count = (DWORD)info.dwSize.X * (DWORD)info.dwSize.Y;
   if(count >= 8192) count = 8191;
   if(!ReadConsoleOutputCharacterW(output, cells, count, origin, &cellsRead))
      return(FALSE);
   cells[cellsRead] = 0;
   return(wcsstr(cells, wideMarker) != NULL);
}

static DWORD WINAPI ODTestWriteConsoleName(LPVOID unused)
{
   HANDLE input;
   HANDLE output;
   INPUT_RECORD records[80];
   DWORD written;
   DWORD firstWriteCount;
   DWORD remainingWritten;
   DWORD recordCount;
   DWORD index;
   unsigned attempt;
   BOOL foundPrompt;

   (void)unused;
   /* od_init() may replace an inherited pseudo-console. Look for the
    * prompt on the current buffer before opening its input handle. */
   for(attempt = 0; attempt < 500; ++attempt)
   {
      output = CreateFileA("CONOUT$", GENERIC_READ,
         FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
      if(output != INVALID_HANDLE_VALUE)
      {
         BOOL visible = ODTestScreenContains(output, promptTitle);
         CloseHandle(output);
         if(visible)
            break;
      }
      Sleep(10);
   }
   foundPrompt = attempt != 500;
   if(!foundPrompt)
   {
      fprintf(stderr, "console helper did not find prompt marker %s\n",
         promptTitle);
      fflush(stderr);
   }
   input = CreateFileA("CONIN$", GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   if(input == INVALID_HANDLE_VALUE)
   {
      fputs("console helper could not open CONIN$\n", stderr);
      fflush(stderr);
      return(3);
   }
   FlushConsoleInputBuffer(input);
   recordCount = 35 + (DWORD)strlen(expectedName) + 1;
   memset(records, 0, sizeof(records));
   for(index = 0; index < 35; ++index)
   {
      records[index].EventType = KEY_EVENT;
      records[index].Event.KeyEvent.bKeyDown = TRUE;
      records[index].Event.KeyEvent.wRepeatCount = 1;
      records[index].Event.KeyEvent.wVirtualKeyCode = VK_BACK;
      records[index].Event.KeyEvent.uChar.UnicodeChar = '\b';
   }
   for(; index + 1 < recordCount; ++index)
   {
      DWORD nameIndex = index - 35;
      records[index].EventType = KEY_EVENT;
      records[index].Event.KeyEvent.bKeyDown = TRUE;
      records[index].Event.KeyEvent.wRepeatCount = 1;
      records[index].Event.KeyEvent.wVirtualKeyCode =
         (WORD)(BYTE)expectedName[nameIndex];
      records[index].Event.KeyEvent.uChar.UnicodeChar = (BYTE)expectedName[nameIndex];
   }
   records[index].EventType = KEY_EVENT;
   records[index].Event.KeyEvent.bKeyDown = TRUE;
   records[index].Event.KeyEvent.wRepeatCount = 1;
   records[index].Event.KeyEvent.wVirtualKeyCode = VK_RETURN;
   records[index].Event.KeyEvent.uChar.UnicodeChar = '\r';
   /* Leave a normal human-sized gap after the first typed character. During
    * od_init(), an empty cooperative wait must remain pending rather than
    * reusing that character while the lifecycle state is Initializing. */
   firstWriteCount = 36;
   writerResult = foundPrompt
      && WriteConsoleInputW(input, records, firstWriteCount, &written)
      && written == firstWriteCount;
   Sleep(100);
   writerResult = writerResult
      && WriteConsoleInputW(input, records + firstWriteCount,
         recordCount - firstWriteCount, &remainingWritten)
      && remainingWritten == recordCount - firstWriteCount;
   if(!writerResult)
   {
      fprintf(stderr, "console name injection failed (error %lu)\n",
         (unsigned long)GetLastError());
      fflush(stderr);
      (void)WriteConsoleInputW(input, records, recordCount, &written);
   }
   CloseHandle(input);
   return(writerResult ? 0 : 1);
}

static void ODTestPersonality(BYTE operation)
{
   ++personalityCalls;
   personalityOperation = operation;
}

static void ODTestMPSComponent(void)
{
   ++mpsCalls;
   ODMPSEnable();
}

static void ODTestKernelExec(void)
{
   ++kernelExecCalls;
}

static unsigned windowExitCalls;

static void ODTestWindowExit(void)
{
   ++windowExitCalls;
}

static int ODTestExpandedConsole(BOOL window)
{
   HANDLE output;
   CONSOLE_SCREEN_BUFFER_INFO info;
   COORD origin;
   DWORD count;
   char marker[5];
   INT row, column;

   ODTestConfigureLocal();
   od_control.od_silent_mode = FALSE;
   od_control.user_ansi = TRUE;
   od_control.user_screenwidth = 100;
   od_control.user_screen_length = 30;
   if(window)
      od_control.od_before_exit = ODTestWindowExit;
   od_init();
   od_set_cursor(30, 95);
   od_disp_str("WIDER");
   od_get_cursor(&row, &column);
   OD_TEST_CHECK(row == 30 && column == 100);
   if(window)
   {
      unsigned attempt;
      HWND display = NULL;
      tODInputEvent event;

      for(attempt = 0; attempt < 100 && display == NULL; ++attempt)
      {
         DWORD owner = 0;
         while((display = FindWindowExA(NULL, display, "STConsoleGDI", NULL)) != NULL)
         {
            GetWindowThreadProcessId(display, &owner);
            if(owner == GetCurrentProcessId()) break;
         }
         if(display == NULL) Sleep(10);
      }
      OD_TEST_CHECK(display != NULL);
      OD_TEST_CHECK(PostMessageA(display, WM_CLOSE, 0, 0));
      OD_TEST_CHECK(!od_get_input(&event, 4000, GETIN_NORMAL));
      OD_TEST_CHECK(windowExitCalls == 1);
      OD_TEST_CHECK(od_control_get() == NULL);
   }
   else
   {
      output = CreateFileA("CONOUT$", GENERIC_READ, FILE_SHARE_READ |
         FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
      OD_TEST_CHECK(output != INVALID_HANDLE_VALUE);
      OD_TEST_CHECK(GetConsoleScreenBufferInfo(output, &info));
      OD_TEST_CHECK(info.dwSize.X >= 100 && info.dwSize.Y >= 30);
      origin.X = (SHORT)(94 + (info.dwSize.X - 100) / 2);
      origin.Y = 29;
      OD_TEST_CHECK(ReadConsoleOutputCharacterA(output, marker,
         sizeof(marker), origin, &count));
      OD_TEST_CHECK(count == sizeof(marker) && memcmp(marker, "WIDER", 5) == 0);
      OD_TEST_CHECK(info.dwCursorPosition.X == origin.X + 5);
      OD_TEST_CHECK(info.dwCursorPosition.Y == origin.Y);
      CloseHandle(output);
      od_exit(0, FALSE);
   }
   fputs("OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK\n", stderr);
   return(0);
}

static unsigned beforeShellCalls, afterShellCalls;

static void BeforeShell(void) { ++beforeShellCalls; }
static void AfterShell(void) { ++afterShellCalls; }

static int ODTestConsoleShell(void)
{
   HANDLE input;
   INPUT_RECORD record;
   DWORD written;
   unsigned attempt;

   ODTestConfigureLocal();
   od_control.od_silent_mode = FALSE;
   od_control.od_disable &= ~DIS_LOCAL_INPUT;
   od_init();
   od_control.key_dosshell = 0x3f00;
   od_control.od_cbefore_shell = BeforeShell;
   od_control.od_cafter_shell = AfterShell;
   input = CreateFileA("CONIN$", GENERIC_WRITE, FILE_SHARE_READ |
      FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   OD_TEST_CHECK(input != INVALID_HANDLE_VALUE);
   memset(&record, 0, sizeof(record));
   record.EventType = KEY_EVENT;
   record.Event.KeyEvent.bKeyDown = TRUE;
   record.Event.KeyEvent.wRepeatCount = 1;
   record.Event.KeyEvent.wVirtualKeyCode = VK_F5;
   record.Event.KeyEvent.wVirtualScanCode = 0x3f;
   OD_TEST_CHECK(_putenv("COMSPEC=.\\OD Test Shell.exe") == 0);
   remove("ODEMPTY.OK");
   for(attempt = 0; attempt < 3; ++attempt)
   {
      if(attempt == 1)
         OD_TEST_CHECK(od_enable_unsolicited_output(FALSE));
      if(attempt == 2)
         OD_TEST_CHECK(_putenv("COMSPEC=.\\missing shell.exe") == 0);
      OD_TEST_CHECK(WriteConsoleInputA(input, &record, 1, &written));
      OD_TEST_CHECK(written == 1);
      od_kernel();
      if(attempt == 1)
      {
         OD_TEST_CHECK(beforeShellCalls == 1 && afterShellCalls == 1);
         OD_TEST_CHECK(GetFileAttributesA("ODEMPTY.OK") == INVALID_FILE_ATTRIBUTES);
         OD_TEST_CHECK(!od_enable_unsolicited_output(TRUE));
      }
      OD_TEST_CHECK(beforeShellCalls == attempt + 1);
      OD_TEST_CHECK(afterShellCalls == attempt + 1);
      if(attempt < 2)
         OD_TEST_CHECK(remove("ODEMPTY.OK") == 0);
      else
         OD_TEST_CHECK(GetFileAttributesA("ODEMPTY.OK") == INVALID_FILE_ATTRIBUTES);
   }
   CloseHandle(input);
   od_exit(0, FALSE);
   fputs("OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK\n", stderr);
   return(0);
}

int main(int argc, char **argv)
{
   HANDLE output;
   HANDLE writer;
   CONSOLE_SCREEN_BUFFER_INFO info;
   FILETIME marker;
   COORD origin;
   char screenMarker[40];
   WCHAR statusRow[80];
   WCHAR extraRow[80];
   DWORD statusRead;
   DWORD extraRead;
   DWORD index;
   BOOL statusNonblank;
   BOOL extraBlank;

   if(argc == 2 && strcmp(argv[1], "shell") == 0)
      return(ODTestConsoleShell());
   if(argc == 2 && strcmp(argv[1], "wide") == 0)
      return(ODTestExpandedConsole(FALSE));
   if(argc == 2 && strcmp(argv[1], "wide-window") == 0)
      return(ODTestExpandedConsole(TRUE));

   od_parse_cmd_line(argc, argv);
   ODTestConfigureLocal();
   od_control.od_silent_mode = FALSE;
   od_control.od_disable &= ~(DIS_NAME_PROMPT | DIS_LOCAL_INPUT);
   GetSystemTimeAsFileTime(&marker);
   sprintf(promptTitle, "OD-%08lx%08lx", (unsigned long)marker.dwHighDateTime,
      (unsigned long)marker.dwLowDateTime);
   sprintf(expectedName, "P%08lx%08lx",
      (unsigned long)marker.dwHighDateTime,
      (unsigned long)marker.dwLowDateTime);
   strcpy(od_control.od_prog_name, promptTitle);
   mpsCalls = 0;
   kernelExecCalls = 0;
   od_control.od_mps = (OD_COMPONENT *)ODTestMPSComponent;
   od_control.od_ker_exec = ODTestKernelExec;
   writerResult = FALSE;
   writer = CreateThread(NULL, 0, ODTestWriteConsoleName, NULL, 0, NULL);
   OD_TEST_CHECK(writer != NULL);
   od_init();
   OD_TEST_CHECK(WaitForSingleObject(writer, 5000) == WAIT_OBJECT_0);
   CloseHandle(writer);
   OD_TEST_CHECK(writerResult);
   OD_TEST_CHECK(strcmp(od_control.user_name, expectedName) == 0);
   OD_TEST_CHECK(mpsCalls == 1);
   OD_TEST_CHECK(kernelExecCalls == 0);
   od_kernel();
   OD_TEST_CHECK(kernelExecCalls == 1);

   OD_TEST_CHECK(FindWindowA("ODFrame", NULL) == NULL);
   output = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   OD_TEST_CHECK(!od_control.od_silent_mode);
   OD_TEST_CHECK(output != INVALID_HANDLE_VALUE);
   OD_TEST_CHECK(GetConsoleScreenBufferInfo(output, &info));
   if(info.dwSize.X < 80 || info.dwSize.Y < 25)
   {
      fprintf(stderr,
         "console canvas %dx%d, window (%d,%d)-(%d,%d), expected at least 80x25\n",
         (int)info.dwSize.X, (int)info.dwSize.Y,
         (int)info.srWindow.Left, (int)info.srWindow.Top,
         (int)info.srWindow.Right, (int)info.srWindow.Bottom);
      fflush(stderr);
   }
   /* Windows may enforce a larger buffer than the 80x25 local screen. */
   OD_TEST_CHECK(info.dwSize.X >= 80);
   OD_TEST_CHECK(info.dwSize.Y >= 25);
   origin.X = (SHORT)((info.dwSize.X - 80) / 2);
   origin.Y = 24;
   OD_TEST_CHECK(ReadConsoleOutputCharacterW(output, statusRow,
      80, origin, &statusRead));
   OD_TEST_CHECK(statusRead == 80);
   statusNonblank = FALSE;
   for(index = 0; index < 80; ++index)
   {
      if(statusRow[index] != ' ')
         statusNonblank = TRUE;
   }
   OD_TEST_CHECK(statusNonblank);
   if(info.dwSize.Y > 25)
   {
      origin.Y = info.dwSize.Y - 1;
      OD_TEST_CHECK(ReadConsoleOutputCharacterW(output, extraRow,
         80, origin, &extraRead));
      OD_TEST_CHECK(extraRead == 80);
      extraBlank = TRUE;
      for(index = 0; index < 80; ++index)
      {
         if(extraRow[index] != ' ')
            extraBlank = FALSE;
      }
      OD_TEST_CHECK(extraBlank);
   }

   OD_TEST_CHECK(od_set_personality("OD_ONEROW"));
   OD_TEST_CHECK(od_control.key_status[6] == 0x4200);
   OD_TEST_CHECK(od_control.key_status[7] == 0x4300);
   OD_TEST_CHECK(od_control.key_status[8] == 0x4400);
   origin.X = info.dwSize.X > 80
      ? (SHORT)((info.dwSize.X - 80) / 2) : 0;
   origin.Y = 24;
   OD_TEST_CHECK(ReadConsoleOutputCharacterW(output, statusRow,
      80, origin, &statusRead));
   OD_TEST_CHECK(statusRead == 80);
   OD_TEST_CHECK(wmemcmp(statusRow + 75, L"F8/9", 4) == 0);

   OD_TEST_CHECK(od_add_personality("TEST", 1, 23, ODTestPersonality));
   OD_TEST_CHECK(od_set_personality("TEST"));
   OD_TEST_CHECK(personalityCalls == 2);
   OD_TEST_CHECK(personalityOperation == STATUS_NORMAL);
   GetSystemTimeAsFileTime(&marker);
   sprintf(screenMarker, "SCREEN-%08lx%08lx",
      (unsigned long)marker.dwHighDateTime,
      (unsigned long)marker.dwLowDateTime);
   od_disp_str(screenMarker);
   OD_TEST_CHECK(GetConsoleScreenBufferInfo(output, &info));
   OD_TEST_CHECK(ODTestScreenContains(output, screenMarker));

   od_exit(0, FALSE);
   if(output != INVALID_HANDLE_VALUE) CloseHandle(output);
   fputs("OPENDOORS_WINDOWS_CONSOLE_ACCEPTANCE_OK\n", stderr);
   fflush(stderr);
   return(0);
}
