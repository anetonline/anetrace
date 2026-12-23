/* Windows console presentation and keyboard support. */

#ifndef _INC_ODCONSOLE
#define _INC_ODCONSOLE

#include "ODTypes.h"

#ifdef ODPLAT_WIN32
BOOL ODConsoleInitialize(INT nWidth, INT nHeight);
void ODConsoleShutdown(void);
BOOL ODConsoleAvailable(void);
void ODConsoleSetSize(INT nWidth, INT nHeight, INT *pnActualWidth,
   INT *pnActualHeight);
BOOL ODConsoleWrite(const BYTE *pCells, INT nWidth, INT nHeight,
   INT nCursorColumn, INT nCursorRow, BOOL bCursorOn);
/* Return 1 for a key, 0 for no input, or -1 for a text window close. */
int ODConsoleReadKey(WORD *pwKey, BYTE *pbtShiftStatus);
#endif

#endif
