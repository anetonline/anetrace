/* Windows console presentation and keyboard support. */

#define BUILDING_OPENDOORS

#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "OpenDoor.h"
#include "ODConsole.h"
#include "ODCP437.h"
#ifdef OD_WINDOWS_LOCAL_DISPLAY
#include "ODDisplayConsole.h"
#endif

#ifdef ODPLAT_WIN32

static HANDLE hConsoleInput = INVALID_HANDLE_VALUE;
static HANDLE hConsoleOutput = INVALID_HANDLE_VALUE;
static DWORD dwSavedInputMode;
static DWORD dwSavedOutputMode;
static UINT nSavedInputCodePage;
static UINT nSavedOutputCodePage;
static CONSOLE_CURSOR_INFO SavedCursorInfo;
static COORD SavedBufferSize;
static SMALL_RECT SavedWindow;
static BOOL bConsoleActive;
static BOOL bLegacyConsole;
static BOOL bConsoleOwned;
static WORD wRepeatedKey;
static BYTE btRepeatedShiftStatus;
static WORD wRepeatCount;
static CHAR_INFO *pConsoleCells;
static size_t nConsoleCellCapacity;
#ifdef OD_WINDOWS_LOCAL_DISPLAY
static tODDisplayConsole *pWindowConsole;
static INT nWindowColumns;
static INT nWindowRows;
#endif

/* A screen cell is a glyph, including the IBM graphics in the control
 * range. An empty cell displays as a space. */
static const WCHAR awConsoleGlyphs[256] = {
   0x0020, 0x263A, 0x263B, 0x2665, 0x2666, 0x2663, 0x2660, 0x2022,
   0x25D8, 0x25CB, 0x25D9, 0x2642, 0x2640, 0x266A, 0x266B, 0x263C,
   0x25BA, 0x25C4, 0x2195, 0x203C, 0x00B6, 0x00A7, 0x25AC, 0x21A8,
   0x2191, 0x2193, 0x2192, 0x2190, 0x221F, 0x2194, 0x25B2, 0x25BC,
   0x0020, 0x0021, 0x0022, 0x0023, 0x0024, 0x0025, 0x0026, 0x0027,
   0x0028, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
   0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037,
   0x0038, 0x0039, 0x003A, 0x003B, 0x003C, 0x003D, 0x003E, 0x003F,
   0x0040, 0x0041, 0x0042, 0x0043, 0x0044, 0x0045, 0x0046, 0x0047,
   0x0048, 0x0049, 0x004A, 0x004B, 0x004C, 0x004D, 0x004E, 0x004F,
   0x0050, 0x0051, 0x0052, 0x0053, 0x0054, 0x0055, 0x0056, 0x0057,
   0x0058, 0x0059, 0x005A, 0x005B, 0x005C, 0x005D, 0x005E, 0x005F,
   0x0060, 0x0061, 0x0062, 0x0063, 0x0064, 0x0065, 0x0066, 0x0067,
   0x0068, 0x0069, 0x006A, 0x006B, 0x006C, 0x006D, 0x006E, 0x006F,
   0x0070, 0x0071, 0x0072, 0x0073, 0x0074, 0x0075, 0x0076, 0x0077,
   0x0078, 0x0079, 0x007A, 0x007B, 0x007C, 0x007D, 0x007E, 0x2302,
   OD_CP437_HIGH
};

static BYTE ODConsoleShiftStatus(DWORD dwControlState)
{
   BYTE btResult = 0;

   if(dwControlState & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED))
      btResult |= 0x04;
   if(dwControlState & (LEFT_ALT_PRESSED | RIGHT_ALT_PRESSED))
      btResult |= 0x08;
   if(dwControlState & SHIFT_PRESSED)
      btResult |= 0x02;
   if(dwControlState & SCROLLLOCK_ON)
      btResult |= 0x10;
   if(dwControlState & NUMLOCK_ON)
      btResult |= 0x20;
   if(dwControlState & CAPSLOCK_ON)
      btResult |= 0x40;
   return(btResult);
}

BOOL ODConsoleInitialize(INT nWidth, INT nHeight)
{
   CONSOLE_SCREEN_BUFFER_INFO Info;
#ifndef _WIN64
   OSVERSIONINFOA Version = {0};
#endif
   BOOL bReplaceAttachedConsole = FALSE;

#ifndef OD_WINDOWS_LOCAL_DISPLAY
   (void)nWidth;
   (void)nHeight;
#endif

   if(bConsoleActive)
      return(TRUE);
#ifdef OD_WINDOWS_LOCAL_DISPLAY
   {
      const char *mode = getenv("OPENDOORS_LOCAL_DISPLAY");

      if(pWindowConsole != NULL)
         return(TRUE);
      if(mode != NULL && strcmp(mode, "window") == 0)
      {
         pWindowConsole = ODDisplayConsoleOpen(kODDisplayGDI, 1, nWidth, nHeight);
         if(pWindowConsole != NULL)
         {
            nWindowColumns = nWidth;
            nWindowRows = nHeight;
            return(TRUE);
         }
      }
   }
#endif

open_console:
   hConsoleInput = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   if(hConsoleInput == INVALID_HANDLE_VALUE)
   {
      if(!AllocConsole())
      {
         /* Console-subsystem programs can inherit a pseudo-console for which
          * CONIN$ cannot be opened, while AllocConsole() reports that a
          * console is already attached.  Detach it and request the real
          * screen buffer local mode requires. */
         FreeConsole();
         if(!AllocConsole())
            return(FALSE);
      }
      bConsoleOwned = TRUE;
      hConsoleInput = CreateFileA("CONIN$", GENERIC_READ | GENERIC_WRITE,
         FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
      if(hConsoleInput == INVALID_HANDLE_VALUE)
      {
         ODConsoleShutdown();
         return(FALSE);
      }
   }
   hConsoleOutput = CreateFileA("CONOUT$", GENERIC_READ | GENERIC_WRITE,
      FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
   if(hConsoleOutput == INVALID_HANDLE_VALUE)
      goto unusable_console;
   if(!GetConsoleMode(hConsoleInput, &dwSavedInputMode)
      || !GetConsoleMode(hConsoleOutput, &dwSavedOutputMode)
      || !GetConsoleCursorInfo(hConsoleOutput, &SavedCursorInfo)
      || !GetConsoleScreenBufferInfo(hConsoleOutput, &Info))
   {
unusable_console:
      bReplaceAttachedConsole = !bConsoleOwned
         && !bReplaceAttachedConsole;
      ODConsoleShutdown();
      if(bReplaceAttachedConsole)
      {
         /* A pseudo-console can provide CONIN$/CONOUT$ handles without
          * behaving as an attached screen buffer.  FreeConsole() may report
          * that there was no real console in that state, so allocation is
          * the operation that determines whether recovery succeeded. */
         FreeConsole();
         if(!AllocConsole())
            return(FALSE);
         bConsoleOwned = TRUE;
         goto open_console;
      }
      return(FALSE);
   }

   SavedBufferSize = Info.dwSize;
   SavedWindow = Info.srWindow;
#ifndef _WIN64
   /* Win9x exports stubs for wide APIs. Only the platform family matters,
    * so version virtualization on newer NT releases is harmless. */
   Version.dwOSVersionInfoSize = sizeof(Version);
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#elif defined(_MSC_VER)
#pragma warning(suppress: 4996)
#endif
   bLegacyConsole = GetVersionExA(&Version)
      && Version.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS;
#ifdef __clang__
#pragma clang diagnostic pop
#endif
   if(bLegacyConsole)
   {
      /* Best effort, just as on DOS. Local glyphs must not block a call. */
      nSavedInputCodePage = GetConsoleCP();
      nSavedOutputCodePage = GetConsoleOutputCP();
      SetConsoleCP(437);
      SetConsoleOutputCP(437);
   }
#endif
   SetConsoleMode(hConsoleInput,
      (dwSavedInputMode | ENABLE_EXTENDED_FLAGS | ENABLE_WINDOW_INPUT)
      & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT
         | ENABLE_QUICK_EDIT_MODE));
   wRepeatCount = 0;
   bConsoleActive = TRUE;
   return(TRUE);
}

void ODConsoleShutdown(void)
{
#ifdef OD_WINDOWS_LOCAL_DISPLAY
   if(pWindowConsole != NULL)
   {
      ODDisplayConsoleClose(pWindowConsole, 0);
      pWindowConsole = NULL;
   }
#endif
   if(bConsoleActive)
   {
      SMALL_RECT SmallWindow;

      SetConsoleMode(hConsoleInput, dwSavedInputMode);
      SetConsoleMode(hConsoleOutput, dwSavedOutputMode);
      if(bLegacyConsole)
      {
         SetConsoleCP(nSavedInputCodePage);
         SetConsoleOutputCP(nSavedOutputCodePage);
      }
      SetConsoleCursorInfo(hConsoleOutput, &SavedCursorInfo);

      SmallWindow.Left = 0;
      SmallWindow.Top = 0;
      SmallWindow.Right = 0;
      SmallWindow.Bottom = 0;
      SetConsoleWindowInfo(hConsoleOutput, TRUE, &SmallWindow);
      SetConsoleScreenBufferSize(hConsoleOutput, SavedBufferSize);
      SetConsoleWindowInfo(hConsoleOutput, TRUE, &SavedWindow);
   }
   if(hConsoleInput != INVALID_HANDLE_VALUE)
      CloseHandle(hConsoleInput);
   if(hConsoleOutput != INVALID_HANDLE_VALUE)
      CloseHandle(hConsoleOutput);
   hConsoleInput = INVALID_HANDLE_VALUE;
   hConsoleOutput = INVALID_HANDLE_VALUE;
   bConsoleActive = FALSE;
   if(bConsoleOwned)
      FreeConsole();
   bConsoleOwned = FALSE;
   wRepeatCount = 0;
   free(pConsoleCells);
   pConsoleCells = NULL;
   nConsoleCellCapacity = 0;
}

BOOL ODConsoleAvailable(void)
{
#ifdef OD_WINDOWS_LOCAL_DISPLAY
   if(pWindowConsole != NULL)
      return(TRUE);
#endif
   return(bConsoleActive);
}

void ODConsoleSetSize(INT nWidth, INT nHeight, INT *pnActualWidth,
   INT *pnActualHeight)
{
   COORD Largest;
   COORD Size;
   COORD ExpandedSize;
   CONSOLE_SCREEN_BUFFER_INFO Info;
   SMALL_RECT Window;
   BOOL bResizeSucceeded;
   INT nWindowWidth;
   INT nWindowHeight;

   if(nWidth < 1) nWidth = 1;
   if(nHeight < 1) nHeight = 1;
   if(!bConsoleActive)
   {
      *pnActualWidth = nWidth;
      *pnActualHeight = nHeight;
      return;
   }

   if(nWidth > SHRT_MAX) nWidth = SHRT_MAX;
   if(nHeight > SHRT_MAX) nHeight = SHRT_MAX;
   Size.X = (SHORT)nWidth;
   Size.Y = (SHORT)nHeight;
   Largest = GetLargestConsoleWindowSize(hConsoleOutput);
   nWindowWidth = nWidth;
   nWindowHeight = nHeight;
   if(Largest.X > 0 && nWindowWidth > Largest.X)
      nWindowWidth = Largest.X;
   if(Largest.Y > 0 && nWindowHeight > Largest.Y)
      nWindowHeight = Largest.Y;
   Window.Left = 0;
   Window.Top = 0;
   Window.Right = (SHORT)(nWindowWidth - 1);
   Window.Bottom = (SHORT)(nWindowHeight - 1);

   bResizeSucceeded = TRUE;
   if(GetConsoleScreenBufferInfo(hConsoleOutput, &Info))
   {
      /* A mixed resize can shrink one dimension while growing the other.
       * First make a buffer large enough for both the old and new windows,
       * then resize the window, and only then trim the buffer. */
      ExpandedSize.X = Info.dwSize.X > Size.X ? Info.dwSize.X : Size.X;
      ExpandedSize.Y = Info.dwSize.Y > Size.Y ? Info.dwSize.Y : Size.Y;
      if(ExpandedSize.X != Info.dwSize.X
         || ExpandedSize.Y != Info.dwSize.Y)
      {
         bResizeSucceeded = SetConsoleScreenBufferSize(hConsoleOutput,
            ExpandedSize);
      }
      if(bResizeSucceeded)
         bResizeSucceeded = SetConsoleWindowInfo(hConsoleOutput, TRUE,
            &Window);
      if(bResizeSucceeded
         && (ExpandedSize.X != Size.X || ExpandedSize.Y != Size.Y))
      {
         bResizeSucceeded = SetConsoleScreenBufferSize(hConsoleOutput, Size);
      }
   }
   else
   {
      bResizeSucceeded = SetConsoleScreenBufferSize(hConsoleOutput, Size);
      if(bResizeSucceeded)
         bResizeSucceeded = SetConsoleWindowInfo(hConsoleOutput, TRUE,
            &Window);
   }
   if(!bResizeSucceeded)
   {
      if(GetConsoleScreenBufferInfo(hConsoleOutput, &Info))
      {
         nWidth = Info.dwSize.X;
         nHeight = Info.dwSize.Y;
      }
   }
   *pnActualWidth = nWidth;
   *pnActualHeight = nHeight;
}

BOOL ODConsoleWrite(const BYTE *pCells, INT nWidth, INT nHeight,
   INT nCursorColumn, INT nCursorRow, BOOL bCursorOn)
{
   size_t nCells;
   size_t nIndex;
   BOOL bWritten;
   COORD BufferSize;
   COORD BufferOrigin;
   SMALL_RECT Region;
   CONSOLE_CURSOR_INFO CursorInfo;
   COORD CursorPosition;

#ifdef OD_WINDOWS_LOCAL_DISPLAY
   if(pWindowConsole != NULL)
   {
      if(pCells == NULL || nWidth != nWindowColumns || nHeight != nWindowRows)
         return(FALSE);
      return(ODDisplayConsoleRender(pWindowConsole, pCells,
         (unsigned)nCursorColumn, (unsigned)nCursorRow, bCursorOn) == 0);
   }
#endif
   if(!bConsoleActive || pCells == NULL || nWidth < 1 || nHeight < 1)
      return(FALSE);
   nCells = (size_t)nWidth * (size_t)nHeight;
   if(nCells > nConsoleCellCapacity)
   {
      CHAR_INFO *pNewCells = (CHAR_INFO *)realloc(pConsoleCells,
         nCells * sizeof(*pConsoleCells));
      if(pNewCells == NULL)
         return(FALSE);
      pConsoleCells = pNewCells;
      nConsoleCellCapacity = nCells;
   }
   for(nIndex = 0; nIndex < nCells; ++nIndex)
   {
      BYTE btChar = pCells[nIndex * 2];
      if(bLegacyConsole)
         pConsoleCells[nIndex].Char.AsciiChar = (CHAR)btChar;
      else
         pConsoleCells[nIndex].Char.UnicodeChar = awConsoleGlyphs[btChar];
      pConsoleCells[nIndex].Attributes = pCells[nIndex * 2 + 1];
   }
   BufferSize.X = (SHORT)nWidth;
   BufferSize.Y = (SHORT)nHeight;
   BufferOrigin.X = 0;
   BufferOrigin.Y = 0;
   Region.Left = 0;
   Region.Top = 0;
   Region.Right = (SHORT)(nWidth - 1);
   Region.Bottom = (SHORT)(nHeight - 1);
   if(bLegacyConsole)
      bWritten = WriteConsoleOutputA(hConsoleOutput, pConsoleCells, BufferSize,
         BufferOrigin, &Region);
   else
      bWritten = WriteConsoleOutputW(hConsoleOutput, pConsoleCells, BufferSize,
         BufferOrigin, &Region);
   if(!bWritten)
   {
      return(FALSE);
   }

   CursorInfo.dwSize = SavedCursorInfo.dwSize;
   CursorInfo.bVisible = bCursorOn;
   SetConsoleCursorInfo(hConsoleOutput, &CursorInfo);
   if(nCursorColumn >= 0 && nCursorColumn < nWidth
      && nCursorRow >= 0 && nCursorRow < nHeight)
   {
      CursorPosition.X = (SHORT)nCursorColumn;
      CursorPosition.Y = (SHORT)nCursorRow;
      SetConsoleCursorPosition(hConsoleOutput, CursorPosition);
   }
   return(TRUE);
}

int ODConsoleReadKey(WORD *pwKey, BYTE *pbtShiftStatus)
{
   INPUT_RECORD Record;
   DWORD dwRead;
   KEY_EVENT_RECORD *pKey;
   WORD wVirtualKey;
   BYTE btChar;
   BOOL bResult;
   BOOL bSuppressKeys = (od_control.od_disable & DIS_SYSOP_KEYS)
      || od_control.od_silent_mode;

   if(pwKey == NULL || pbtShiftStatus == NULL)
      return(0);
#ifdef OD_WINDOWS_LOCAL_DISPLAY
   if(pWindowConsole != NULL)
   {
      int result;

      /* A close event shares the window's queue with keyboard input. */
      result = ODDisplayConsoleReadKey(pWindowConsole, pwKey, pbtShiftStatus);
      return(bSuppressKeys && result > 0 ? 0 : result);
   }
#endif
   if(!bConsoleActive || bSuppressKeys)
      return(0);
   if(wRepeatCount != 0)
   {
      --wRepeatCount;
      *pwKey = wRepeatedKey;
      *pbtShiftStatus = btRepeatedShiftStatus;
      return(TRUE);
   }

   for(;;)
   {
      if(bLegacyConsole)
         bResult = PeekConsoleInputA(hConsoleInput, &Record, 1, &dwRead);
      else
         bResult = PeekConsoleInputW(hConsoleInput, &Record, 1, &dwRead);
      if(!bResult || dwRead == 0)
         return(FALSE);
      if(bLegacyConsole)
         bResult = ReadConsoleInputA(hConsoleInput, &Record, 1, &dwRead);
      else
         bResult = ReadConsoleInputW(hConsoleInput, &Record, 1, &dwRead);
      if(!bResult || dwRead == 0)
         return(FALSE);
      if(Record.EventType != KEY_EVENT || !Record.Event.KeyEvent.bKeyDown)
         continue;
      pKey = &Record.Event.KeyEvent;
      wVirtualKey = pKey->wVirtualKeyCode;
      if(wVirtualKey == VK_SHIFT || wVirtualKey == VK_CONTROL
         || wVirtualKey == VK_MENU || wVirtualKey == VK_CAPITAL
         || wVirtualKey == VK_NUMLOCK || wVirtualKey == VK_SCROLL)
      {
         continue;
      }
      if(bLegacyConsole)
         btChar = (BYTE)pKey->uChar.AsciiChar;
      else if(pKey->uChar.UnicodeChar < 128)
         btChar = (BYTE)pKey->uChar.UnicodeChar; /* Includes controls and scan keys. */
      else
      {
         WCHAR ch = pKey->uChar.UnicodeChar;
         unsigned i;

         /* A surrogate pair produces one replacement at its high half. */
         if(ch >= 0xdc00 && ch <= 0xdfff)
            continue;
         btChar = '?';
         for(i = 1; i < 256; ++i)
         {
            if(awConsoleGlyphs[i] == ch)
            {
               btChar = (BYTE)i;
               break;
            }
         }
      }
      wRepeatedKey = MAKEWORD(btChar, (BYTE)pKey->wVirtualScanCode);
      btRepeatedShiftStatus = ODConsoleShiftStatus(pKey->dwControlKeyState);
      wRepeatCount = pKey->wRepeatCount > 0 ? pKey->wRepeatCount - 1 : 0;
      *pwKey = wRepeatedKey;
      *pbtShiftStatus = btRepeatedShiftStatus;
      return(TRUE);
   }
}

#endif /* ODPLAT_WIN32 */
