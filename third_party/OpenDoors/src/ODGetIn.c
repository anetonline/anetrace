/* OpenDoors Online Software Programming Toolkit
 * (C) Copyright 1991 - 1999 by Brian Pirie.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 *
 *
 *        File: ODGetIn.c
 *
 * Description: Implements the od_get_input() function, which obtains the
 *              next input event of any type, optionally performing
 *              translation.
 *
 *   Revisions: Date          Ver   Who  Change
 *              ---------------------------------------------------------------
 *              Jan 04, 1996  6.00  BP   Created.
 *              Jan 30, 1996  6.00  BP   Tweaked TREAT_ESC_AS_ANSI_TIMEOUT.
 *              Jan 30, 1996  6.00  BP   Replaced od_yield() with od_sleep().
 *              Jan 30, 1996  6.00  BP   Add ODInQueueGetNextEvent() timeout.
 *              Jan 31, 1996  6.00  BP   Added timeout for od_get_input().
 *              Feb 13, 1996  6.00  BP   Added od_get_input() flags parameter.
 *              Feb 19, 1996  6.00  BP   Changed version number to 6.00.
 *              Feb 19, 1996  6.00  BP   Switched to table implementation.
 *              Feb 25, 1996  6.00  BP   Added new control sequences to table.
 *              Feb 27, 1996  6.00  BP   Added od_max_key_latency.
 *              Mar 03, 1996  6.10  BP   Begin version 6.10.
 *              Aug 10, 2003  6.23  SH   *nix support
 *              Apr 11, 2005  6.23  SH   Fix hang forver on ESC press and latency timeout.
 */

#define BUILDING_OPENDOORS

#include <stddef.h>
#include <string.h>

#include "OpenDoor.h"
#include "ODInQue.h"
#include "ODCP437.h"
#include "ODCore.h"
#include "ODKrnl.h"

/* Control sequence table definitions. */
typedef struct
{
   char *pszSequence;
   char chExtendedKey;
   BOOL bIsControlKey;
} tODKeySequence;

tODKeySequence aKeySequences[] =
{
   /* VT-52 control sequences. */
   {"\033A", OD_KEY_UP, FALSE},
   {"\033B", OD_KEY_DOWN, FALSE},
   {"\033C", OD_KEY_RIGHT, FALSE},
   {"\033D", OD_KEY_LEFT, FALSE},
   {"\033H", OD_KEY_HOME, FALSE},
   {"\033K", OD_KEY_END, FALSE},
   {"\033P", OD_KEY_F1, FALSE},
   {"\033Q", OD_KEY_F2, FALSE},
   {"\033?w", OD_KEY_F3, FALSE},
   {"\033?x", OD_KEY_F4, FALSE},
   {"\033?t", OD_KEY_F5, FALSE},
   {"\033?u", OD_KEY_F6, FALSE},
   {"\033?q", OD_KEY_F7, FALSE},
   {"\033?r", OD_KEY_F8, FALSE},
   {"\033?p", OD_KEY_F9, FALSE},

   /* Control sequences common to VT-100/VT-102/VT-220/VT-320/ANSI. */
   {"\033[A", OD_KEY_UP, FALSE},
   {"\033[B", OD_KEY_DOWN, FALSE},
   {"\033[C", OD_KEY_RIGHT, FALSE},
   {"\033[D", OD_KEY_LEFT, FALSE},
   {"\033[M", OD_KEY_PGUP, FALSE},
   {"\033[H\x1b[2J", OD_KEY_PGDN, FALSE},
   {"\033[H", OD_KEY_HOME, FALSE},
   {"\033[K", OD_KEY_END, FALSE},
   {"\033[F", OD_KEY_END, FALSE},
   {"\033OP", OD_KEY_F1, FALSE},
   {"\033OQ", OD_KEY_F2, FALSE},
   {"\033OR", OD_KEY_F3, FALSE},
   {"\033OS", OD_KEY_F4, FALSE},

   /* VT-220/VT-320 specific control sequences. */
   {"\033[1~",  OD_KEY_HOME, FALSE}, /* Windows XP telnet.exe.  Is actually FIND */
   {"\033[2~",  OD_KEY_INSERT, FALSE},
   {"\033[3~",  OD_KEY_DELETE, FALSE},
   {"\033[4~",  OD_KEY_END, FALSE},  /* Windows XP telnet.exe.  Is actually SELECT */
   {"\033[5~",  OD_KEY_PGUP, FALSE},
   {"\033[6~",  OD_KEY_PGDN, FALSE},
   {"\033[17~", OD_KEY_F6, FALSE},
   {"\033[18~", OD_KEY_F7, FALSE},
   {"\033[19~", OD_KEY_F8, FALSE},
   {"\033[20~", OD_KEY_F9, FALSE},
   {"\033[21~", OD_KEY_F10, FALSE},
   {"\033[23~", OD_KEY_F11, FALSE},
   {"\033[24~", OD_KEY_F12, FALSE},

   /* XTerm specific control sequences */
   {"\033[15~", OD_KEY_F5, FALSE},

   /* Old, deprecated XTerm specific control sequences */
   {"\033[11~", OD_KEY_F1, FALSE},
   {"\033[12~", OD_KEY_F2, FALSE},
   {"\033[13~", OD_KEY_F3, FALSE},
   {"\033[14~", OD_KEY_F4, FALSE},

   /* ANSI-specific control sequences. */
   {"\033[L", OD_KEY_HOME, FALSE},
   {"\033Ow", OD_KEY_F3, FALSE},
   {"\033Ox", OD_KEY_F4, FALSE},
   {"\033Ot", OD_KEY_F5, FALSE},
   {"\033Ou", OD_KEY_F6, FALSE},
   {"\033Oq", OD_KEY_F7, FALSE},
   {"\033Or", OD_KEY_F8, FALSE},
   {"\033Op", OD_KEY_F9, FALSE},

   /* ECMA-48-specific control sequences. */
   {"\033[V", OD_KEY_PGUP, FALSE},
   {"\033[U", OD_KEY_PGDN, FALSE},

   /* PROCOMM-specific control sequences (non-keypad alternatives). */
   {"\033OA", OD_KEY_UP, FALSE},
   {"\033OB", OD_KEY_DOWN, FALSE},
   {"\033OC", OD_KEY_RIGHT, FALSE},
   {"\033OD", OD_KEY_LEFT, FALSE},
   {"\033OH", OD_KEY_HOME, FALSE},
   {"\033OK", OD_KEY_END, FALSE},

   /* Other standard control sequences. */
   {"\x16\t", OD_KEY_INSERT, TRUE},

   /* OpenDoors-specific alternatives. */
   {"\x7f", OD_KEY_DELETE, FALSE},
   {"\x5", OD_KEY_UP, TRUE},
   {"\x18", OD_KEY_DOWN, TRUE},
   {"\x13", OD_KEY_LEFT, TRUE},
   {"\x4", OD_KEY_RIGHT, TRUE},
   {"\x7", OD_KEY_DELETE, TRUE},
   {"\x16", OD_KEY_INSERT, TRUE},
};

/* Constant that indicates no match has been found. */
#define NO_MATCH DIM(aKeySequences)

/* Configurable constants. */

/* The time, in milliseconds, to wait for a second character in a control */
/* sequence, before deciding that none is going to come.                  */
#define MAX_CHARACTER_LATENCY 250

/* Size of inbound sequence buffer. */
#define SEQUENCE_BUFFER_SIZE 10

/* Current control sequence received state. */
static char szCurrentSequence[SEQUENCE_BUFFER_SIZE] = "";
#if 0 /* Unused. */
static tODTimer SequenceFailTimer;
static BOOL bSequenceFromRemote;
static int nMatchedSequence = NO_MATCH;
static BOOL bTimerActive = FALSE;
#endif
static BOOL bDoorwaySequence = FALSE;
static enum
{
   kNoDoorwayPrefix,
   kLocalDoorwayPrefix,
   kRemoteDoorwayPrefix
} ePendingDoorwayPrefix = kNoDoorwayPrefix;

static BOOL bInputUTF8;
static BYTE abUTF8[4];
static unsigned nUTF8;

ODAPIDEF void ODCALL od_set_input_utf8(BOOL enabled)
{
   bInputUTF8 = enabled;
}

BOOL ODGetInputBuffered(void)
{
   return szCurrentSequence[0] || bDoorwaySequence
      || ePendingDoorwayPrefix != kNoDoorwayPrefix;
}

#ifdef ODPLAT_NIX
/* A final byte may already be in the queue or the sequence parser. */
BOOL ODInputExhausted(void)
{
   return ODStdioEOF() && !ODInQueueWaiting(hODInputQueue)
      && !ODGetInputBuffered();
}
#endif

/* Local private function prototypes. */
static int ODGetCodeIfLongest(WORD wFlags);
static int ODHaveStartOfSequence(WORD wFlags);
static int ODLongestFullCode(WORD wFlags);
static void ODShiftSeq(int chars);
static tODResult ODGetInputWait(tODInputEvent *pEvent,
   tODMilliSec TimeToWait);
static tODMilliSec ODGetInputDeadlineSlice(
   const tODInputDeadline *pDeadline);
static tODResult ODGetInputWaitUntil(tODInputEvent *pEvent,
   const tODInputDeadline *pDeadline, tODMilliSec MaxWait);
static BOOL ODGetInputCore(tODInputEvent *pInputEvent,
   tODMilliSec TimeToWait, WORD wFlags,
   const tODInputDeadline *pDeadline, BOOL literal);

/* Drop lookahead that has already left the common input queue. */
void ODGetInputReset(void)
{
   nUTF8 = 0;
   szCurrentSequence[0] = '\0';
   bDoorwaySequence = FALSE;
   ePendingDoorwayPrefix = kNoDoorwayPrefix;
}

static tODResult ODGetInputWait(tODInputEvent *pEvent,
   tODMilliSec TimeToWait)
{
   tODTimer Timer;
   tODMilliSec Slice;
   tODResult Result;
#ifdef OD_THREAD_SUPPORT
   unsigned nSavedAPILevel;
#endif

   if(TimeToWait != OD_NO_TIMEOUT)
      ODTimerStart(&Timer, TimeToWait);

   for(;;)
   {
      if(TimeToWait == 0)
         Slice = 0;
      else if(TimeToWait == OD_NO_TIMEOUT)
         Slice = 50;
      else
      {
         Slice = ODTimerLeft(&Timer);
         if(Slice == 0) return(kODRCTimeout);
         if(Slice > 50) Slice = 50;
      }

#ifdef OD_THREAD_SUPPORT
      if(Slice != 0) nSavedAPILevel = ODSyncAPIRelease();
#endif
      Result = ODInQueueGetNextEvent(hODInputQueue, pEvent, Slice);
#ifdef OD_THREAD_SUPPORT
      if(Slice != 0) ODSyncAPIReacquire(nSavedAPILevel);
#endif
      if(Result == kODRCSuccess || Result == kODRCEndOfFile || TimeToWait == 0)
         return(Result);
      if(TimeToWait != OD_NO_TIMEOUT && ODTimerElapsed(&Timer))
         return(kODRCTimeout);
      if(!ODSyncAPICheckpoint())
         return(kODRCGeneralFailure);
   }
}

/* Return the next bounded wait slice, or zero once the deadline is reached. */
static tODMilliSec ODGetInputDeadlineSlice(
   const tODInputDeadline *pDeadline)
{
   DWORD dwSeconds;
   WORD wMilliseconds;
   DWORD dwSecondDifference;
   tODMilliSec Remaining;

   ODSessionTimeGet(&dwSeconds, &wMilliseconds);
   if(dwSeconds > pDeadline->dwSeconds
      || (dwSeconds == pDeadline->dwSeconds
         && wMilliseconds >= pDeadline->wMilliseconds))
   {
      return(0);
   }

   dwSecondDifference = pDeadline->dwSeconds - dwSeconds;
   if(dwSecondDifference > 1)
      return(50);
   Remaining = dwSecondDifference * 1000UL;
   if(pDeadline->wMilliseconds >= wMilliseconds)
      Remaining += pDeadline->wMilliseconds - wMilliseconds;
   else
      Remaining -= wMilliseconds - pDeadline->wMilliseconds;
   return(Remaining > 50 ? 50 : Remaining);
}

/* Wait for input without ever beginning a queue wait at or after Deadline. */
static tODResult ODGetInputWaitUntil(tODInputEvent *pEvent,
   const tODInputDeadline *pDeadline, tODMilliSec MaxWait)
{
   tODTimer Timer;
   tODMilliSec Slice;
   tODMilliSec RelativeLeft;
   tODResult Result;
#ifdef OD_THREAD_SUPPORT
   unsigned nSavedAPILevel;
#endif

   if(MaxWait != OD_NO_TIMEOUT)
      ODTimerStart(&Timer, MaxWait);

   for(;;)
   {
      Slice = ODGetInputDeadlineSlice(pDeadline);
      if(Slice == 0)
         return(kODRCTimeout);

      if(MaxWait != OD_NO_TIMEOUT)
      {
         RelativeLeft = ODTimerLeft(&Timer);
         if(RelativeLeft == 0)
            return(kODRCTimeout);
         if(Slice > RelativeLeft)
            Slice = RelativeLeft;
      }

#ifdef OD_THREAD_SUPPORT
      nSavedAPILevel = ODSyncAPIRelease();
#endif
      Result = ODInQueueGetNextEvent(hODInputQueue, pEvent, Slice);
#ifdef OD_THREAD_SUPPORT
      ODSyncAPIReacquire(nSavedAPILevel);
#endif
      if(Result == kODRCSuccess || Result == kODRCEndOfFile)
         return(Result);
      if(ODGetInputDeadlineSlice(pDeadline) == 0)
         return(kODRCTimeout);
      if(!ODSyncAPICheckpoint())
         return(kODRCGeneralFailure);
   }
}

/* Common input translation for relative and absolute public waits. */
static BOOL ODGetInputCore(tODInputEvent *pInputEvent,
   tODMilliSec TimeToWait, WORD wFlags,
   const tODInputDeadline *pDeadline, BOOL literal)
{
   tODInputEvent LastInputEvent;
   int nSequence;
   int nSequenceLen;

   /* Check for parameter validity. */
   if(pInputEvent == NULL)
   {
      od_control.od_error = ERR_PARAMETER;
      return(FALSE);
   }

   /* The initial kernel poll can spend time decoding protocol traffic.
    * Charge it to finite waits without converting expiry to a zero poll. */
   if(TimeToWait != 0 && TimeToWait != OD_NO_TIMEOUT)
   {
      tODTimer Timer;
      ODTimerStart(&Timer, TimeToWait);
      CALL_KERNEL_IF_NEEDED();
      TimeToWait = ODTimerLeft(&Timer);
      if(TimeToWait == 0) return(FALSE);
   }
   else
      CALL_KERNEL_IF_NEEDED();

   /* If you don't know better, it's a remote char */
   /* Local chars are always correctly received (no ANSI sequences) */
   LastInputEvent.bFromRemote = TRUE;

   if(!bDoorwaySequence && ePendingDoorwayPrefix != kNoDoorwayPrefix
         && !szCurrentSequence[0]) {
      /* A translated read may have buffered a remote NUL before a raw read. */
      if(literal || (ePendingDoorwayPrefix == kRemoteDoorwayPrefix
            && (wFlags & GETIN_RAW))) {
         pInputEvent->bFromRemote = ePendingDoorwayPrefix == kRemoteDoorwayPrefix;
         ePendingDoorwayPrefix = kNoDoorwayPrefix;
         pInputEvent->EventType = EVENT_CHARACTER;
         pInputEvent->chKeyPress = '\0';
         return(TRUE);
      }
      ePendingDoorwayPrefix = kNoDoorwayPrefix;
      bDoorwaySequence=TRUE;
   }

   /* If no pending input string, wait for the first keystroke */
   if((!szCurrentSequence[0]) && (!bDoorwaySequence)) {
      if((pDeadline == NULL
            ? ODGetInputWait(&LastInputEvent, TimeToWait)
            : ODGetInputWaitUntil(&LastInputEvent, pDeadline, TimeToWait))
            != kODRCSuccess) {
         return(FALSE);
      }

      /* Return raw remote bytes and ordinary local keys immediately. */
      if(literal || (LastInputEvent.bFromRemote ? (wFlags & GETIN_RAW)
            : (LastInputEvent.chKeyPress != '\0'))) {
         memcpy(pInputEvent, &LastInputEvent, sizeof(tODInputEvent));
         return(TRUE);
      }

      /* IF the received char is a NULL, this is the start of a doorway char */
      if(!LastInputEvent.chKeyPress)
         bDoorwaySequence = TRUE;
      else {
         szCurrentSequence[0]=LastInputEvent.chKeyPress;
         szCurrentSequence[1]=0;
      }
   }

   nSequenceLen=strlen(szCurrentSequence);

   CALL_KERNEL_IF_NEEDED();

   /* If you don't have the start of a sequence, and it's not doorway mode, you have
    * a char.  It's that simple.
    */
   if((!bDoorwaySequence) && (!ODHaveStartOfSequence(wFlags))) {
      pInputEvent->chKeyPress = szCurrentSequence[0];
      pInputEvent->EventType = EVENT_CHARACTER;
      pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
      /* Shift the sequence buffer over one */
      ODShiftSeq(1);
      return(TRUE);
   }

   /* Now... if the current sequence IS the longest valid one, return it
    * immediately.  If it's sequence leftovers, it HAS to be a remote key
    * since local chars are #1 always doorway mode and #2 have no delay
    * betwixt them.
    */
   if((nSequence = ODGetCodeIfLongest(wFlags)) != NO_MATCH) {
      pInputEvent->chKeyPress = aKeySequences[nSequence].chExtendedKey;
      pInputEvent->EventType = EVENT_EXTENDED_KEY;
      pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
      /* Shift the sequence buffer... being sure to copy the terminator */
      ODShiftSeq(strlen(aKeySequences[nSequence].pszSequence));
      return(TRUE);
   }

   /* Now, continue adding chars, waiting at MOST MAX_CHARACTER_LATENCY between them */
   CALL_KERNEL_IF_NEEDED();
   while((ePendingDoorwayPrefix == kNoDoorwayPrefix)
            && ((pDeadline == NULL
               ? ODGetInputWait(&LastInputEvent, MAX_CHARACTER_LATENCY)
               : ODGetInputWaitUntil(&LastInputEvent, pDeadline,
                  MAX_CHARACTER_LATENCY))
            == kODRCSuccess)) {
      /* If you are looking for a doorway sequence, any char completes it (honest!) */
      /* Further, thanks to some lack of planning, it's EXACTLY THE SAME as the char,
       * only it's extended.
       */
      if(bDoorwaySequence) {
         memcpy(pInputEvent, &LastInputEvent, sizeof(tODInputEvent));
         pInputEvent->EventType = EVENT_EXTENDED_KEY;
         bDoorwaySequence=FALSE;
         return(TRUE);
      }

      /* If we get a 0, we *WILL BE* looking for a doorway sequence.  But NOT
       * until the current sequence buffer is drained!
       */
      if(LastInputEvent.chKeyPress == 0) {
         ePendingDoorwayPrefix = LastInputEvent.bFromRemote
            ? kRemoteDoorwayPrefix : kLocalDoorwayPrefix;
         break;
      }

      /* If you have a *local* char, send it immediately */
      if(!LastInputEvent.bFromRemote
#if 0
            && (LastInputEvent.EventType == EVENT_EXTENDED_KEY)) {
#else
            ) {
#endif
         memcpy(pInputEvent, &LastInputEvent, sizeof(tODInputEvent));
         return(TRUE);
      }

      /* Put this char into the sequence buffer */
      szCurrentSequence[nSequenceLen++]=LastInputEvent.chKeyPress;
      szCurrentSequence[nSequenceLen]=0;

      /* When you have the longest possible sequence, you ARE done */
      if((nSequence = ODGetCodeIfLongest(wFlags)) != NO_MATCH) {
         pInputEvent->chKeyPress = aKeySequences[nSequence].chExtendedKey;
         pInputEvent->EventType = EVENT_EXTENDED_KEY;
         pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
         /* Shift the sequence buffer... being sure to copy the terminator */
         ODShiftSeq(strlen(aKeySequences[nSequence].pszSequence));
         return(TRUE);
      }
      CALL_KERNEL_IF_NEEDED();
   }

   /* If we were looking for a doorway sequence, tough, we didn't get it. */
   if(bDoorwaySequence) {
      pInputEvent->chKeyPress = 0;
      pInputEvent->EventType = EVENT_CHARACTER;
      pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
      bDoorwaySequence=FALSE;
      return(TRUE);
   }

   /* Now, if we have any kind of sequence, we'll settle for it. */
   if((nSequence = ODLongestFullCode(wFlags)) != NO_MATCH) {
      pInputEvent->chKeyPress = aKeySequences[nSequence].chExtendedKey;
      pInputEvent->EventType = EVENT_EXTENDED_KEY;
      pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
      /* Shift the sequence buffer... being sure to copy the terminator */
      ODShiftSeq(strlen(aKeySequences[nSequence].pszSequence));
      return(TRUE);
   }

   /* If we don't have a complete sequence, send a single char */
   pInputEvent->chKeyPress = szCurrentSequence[0];
   pInputEvent->EventType = EVENT_CHARACTER;
   pInputEvent->bFromRemote = LastInputEvent.bFromRemote;
   /* Shift the sequence buffer over one */
   ODShiftSeq(1);
   /* Return false if something broke */
   return(pInputEvent->chKeyPress);
}

/* Decode only character events at the point of consumption. A partial
 * character belongs to the session, so even a two-slot queue can make
 * progress and a later byte read can still recover the original input. */
BOOL ODReadInput(tODInputEvent *event,
   tODMilliSec timeout, WORD flags, const tODInputDeadline *deadline,
   BOOL literal)
{
   tODInputEvent input;
   tODTimer timer;
   tODMilliSec wait = timeout;
   BOOL timed = timeout != 0 && timeout != OD_NO_TIMEOUT;
   BOOL bytes = !literal && (flags & (GETIN_RAW | GETIN_UTF8));
   BOOL unicode = (flags & GETIN_UNICODE) != 0;
   DWORD value;
   BYTE eventFlags = 0;
   int decoded, byte;
   unsigned i, polls = 0;

   if(!event)
   {
      od_control.od_error = ERR_PARAMETER;
      return FALSE;
   }
   if(timed) ODTimerStart(&timer, timeout);
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
   /* Keep polling cheap. A blocking reader must first show its prompt. */
   if(timeout != 0)
   {
      ODCoreFlushOutput(timeout);
      if(timed)
      {
         wait = ODTimerLeft(&timer);
         if(!wait) return FALSE;
      }
   }
#endif
   for(;;)
   {
      if(deadline && !ODGetInputDeadlineSlice(deadline)) return FALSE;
      if(nUTF8 && (bytes || !bInputUTF8 || abUTF8[0] < 0xc2))
      {
         input.EventType = EVENT_CHARACTER;
         input.bFromRemote = TRUE;
         input.chKeyPress = (char)abUTF8[0];
         --nUTF8;
         for(i = 0; i < nUTF8; ++i) abUTF8[i] = abUTF8[i+1];
         if(bytes || !bInputUTF8)
         {
            value = bytes ? 0 : od_cp437_to_unicode((BYTE)input.chKeyPress);
            break;
         }
         /* A previous raw read took the lead byte. */
         if(unicode)
         {
            input.chKeyPress = 0;
            value = 0xfffdUL;
            eventFlags = OD_INPUT_MALFORMED;
            break;
         }
      }
      else
      {
         if(!ODGetInputCore(&input, wait, nUTF8 ? GETIN_RAW : flags,
               deadline, literal)) return FALSE;
         byte = (BYTE)input.chKeyPress;
         if(input.EventType == EVENT_EXTENDED_KEY)
         {
            value = (DWORD)byte;
            break;
         }
         if(bytes || !bInputUTF8 || !input.bFromRemote)
         {
            value = bytes ? 0 : od_cp437_to_unicode((BYTE)byte);
            break;
         }
         abUTF8[nUTF8++] = (BYTE)byte;
         decoded = ODDecodeUTF8(abUTF8, nUTF8, &value);
         if(decoded)
         {
            if(decoded < 0)
            {
               /* Return the first unrelated byte to the sequence parser.
                * A byte read from its lookahead just freed this slot. */
               if((unsigned)-decoded < nUTF8)
               {
                  if(!byte) ePendingDoorwayPrefix = kRemoteDoorwayPrefix;
                  else
                  {
                     i = 0;
                     while(szCurrentSequence[i]) ++i;
                     do { szCurrentSequence[i+1] = szCurrentSequence[i]; }
                     while(i--);
                     szCurrentSequence[0] = (char)byte;
                  }
               }
               value = 0xfffdUL;
               if(unicode) eventFlags = OD_INPUT_MALFORMED;
            }
            nUTF8 = 0;
            byte = od_unicode_to_cp437(value);
            if(byte >= 0 || unicode)
            {
               input.chKeyPress = byte < 0 ? 0 : (char)byte;
               break;
            }
         }
      }
      /* Discarding unmapped input must not restart a timeout or turn an
       * immediate poll into an unbounded drain of a live connection. */
      if(timed)
      {
         wait = ODTimerLeft(&timer);
         if(!wait) return FALSE;
      }
      if(!timeout && ++polls == 64) return FALSE;
   }
   input.btFlags = eventFlags;
   input.dwCodePoint = value;
   *event = input;
   return TRUE;
}

/* ----------------------------------------------------------------------------
 * od_get_input()
 *
 * Obtains the next input event with an optional relative timeout.
 */
ODAPIDEF BOOL ODCALL od_get_input(tODInputEvent *pInputEvent,
   tODMilliSec TimeToWait, WORD wFlags)
{
   BOOL bResult;

   TRACE(TRACE_API, "od_get_input()");
   if(!bODInitialized) od_init();
   OD_RETURN_IF_SESSION_ENDED(FALSE);
   OD_API_ENTRY();
   bResult = ODReadInput(pInputEvent, TimeToWait, wFlags, NULL, FALSE);
   OD_API_EXIT();
   return(bResult);
}

/* ----------------------------------------------------------------------------
 * od_get_input_until()
 *
 * Obtains the next input event before an absolute session-time deadline.
 */
ODAPIDEF BOOL ODCALL od_get_input_until(tODInputEvent *pInputEvent,
   DWORD dwSeconds, WORD wMilliseconds, WORD wFlags)
{
   tODInputDeadline Deadline;
   BOOL bResult;

   TRACE(TRACE_API, "od_get_input_until()");
   if(!bODInitialized) od_init();
   OD_RETURN_IF_SESSION_ENDED(FALSE);
   OD_API_ENTRY();

   if(pInputEvent == NULL || wMilliseconds >= 1000U)
   {
      od_control.od_error = ERR_PARAMETER;
      OD_API_EXIT();
      return(FALSE);
   }

   Deadline.dwSeconds = dwSeconds;
   Deadline.wMilliseconds = wMilliseconds;
   if(ODGetInputDeadlineSlice(&Deadline) == 0)
   {
      OD_API_EXIT();
      return(FALSE);
   }
   bResult = ODReadInput(pInputEvent, OD_NO_TIMEOUT, wFlags, &Deadline, FALSE);
   OD_API_EXIT();
   return(bResult);
}

/* ----------------------------------------------------------------------------
 * ODLongestFullCode()                                 *** PRIVATE FUNCTION ***
 *
 * Return the index of the longest full code that matches the start of the
 * sequence buffer
 *
 * Parameters: wFlags from od_get_input()
 *
 *     Return: void
 */
static int ODLongestFullCode(WORD wFlags)
{
   int CurrLen=0;
   int seqlen;
   size_t i;
   int retval=NO_MATCH;;

   if(wFlags & GETIN_RAW)
      return(NO_MATCH);
   for(i = 0; i < DIM(aKeySequences); ++i) {
      if((wFlags & GETIN_RAWCTRL) && aKeySequences[i].bIsControlKey) {
         continue;
      }
      seqlen=strlen(aKeySequences[i].pszSequence);
      if(seqlen>CurrLen) {
         if(strncmp(aKeySequences[i].pszSequence, szCurrentSequence, seqlen)==0) {
            retval=(int)i;
            CurrLen=seqlen;
         }
      }
   }

   return(retval);
}

/* ----------------------------------------------------------------------------
 * ODHaveStartOfSequence()                             *** PRIVATE FUNCTION ***
 *
 * If the current sequence buffer is the start of a valid sequence, return TRUE
 *
 * Parameters: wFlags from od_get_input()
 *
 *     Return: void
 */
static int ODHaveStartOfSequence(WORD wFlags)
{
   int seqlen1;
   int seqlen2;
   size_t i;

   if(wFlags & GETIN_RAW)
      return(FALSE);
   seqlen1=strlen(szCurrentSequence);
   for(i = 0; i < DIM(aKeySequences); ++i) {
      if((wFlags & GETIN_RAWCTRL) && aKeySequences[i].bIsControlKey) {
         continue;
      }
      seqlen2=strlen(aKeySequences[i].pszSequence);
      if(seqlen1<seqlen2)
         seqlen2=seqlen1;
      if(strncmp(aKeySequences[i].pszSequence, szCurrentSequence, seqlen2)==0) {
         return(TRUE);
      }
   }

   return(FALSE);
}

/* ----------------------------------------------------------------------------
 * ODGetCodeIfLongest()                                *** PRIVATE FUNCTION ***
 *
 * Returns the index of the entry in the sequence buffer only if there
 * are no longer sequences that could start the same way.
 *
 * Parameters: wFlags from od_get_input()
 *
 *     Return: void
 */
static int ODGetCodeIfLongest(WORD wFlags)
{
   int CurrLen=0;
   int seqlen1;
   int seqlen2;
   size_t i;
   int retval=NO_MATCH;;

   if(wFlags & GETIN_RAW)
      return(NO_MATCH);
   seqlen1=strlen(szCurrentSequence);
   for(i = 0; i < DIM(aKeySequences); ++i) {
      if((wFlags & GETIN_RAWCTRL) && aKeySequences[i].bIsControlKey) {
         continue;
      }
      seqlen2=strlen(aKeySequences[i].pszSequence);
      if(seqlen2>CurrLen) {
         if(seqlen2<=seqlen1) {	/* The sequence would be completed in buffer */
            if(strncmp(aKeySequences[i].pszSequence, szCurrentSequence, seqlen2)==0) {
               retval=(int)i;
               CurrLen=seqlen2;
            }
         }
         else {		/* Possible partial sequence */
            if(strncmp(aKeySequences[i].pszSequence, szCurrentSequence, seqlen1)==0) {
               return(NO_MATCH);
            }
         }
      }
   }

   return(retval);
}

/* ----------------------------------------------------------------------------
 * ODShiftSeq()                                        *** PRIVATE FUNCTION ***
 *
 * Shifts szCurrentSequence left the specified number of chars
 *
 * Parameters: int chars to shift
 *
 *     Return: void
 */
static void ODShiftSeq(int chars)
{
   char *in;
   char *out;

   if(!chars)
      return;
   out=szCurrentSequence;
   in=out+chars;

   if(in>strchr(szCurrentSequence,0))
      return;
   while(*in) {
      *(out++)=*(in++);
   }
   *out=*in;
}
