/* SPDX-License-Identifier: LGPL-2.0-or-later
 * Read-only DOORDROP.INI 1.0 launcher records. */
#define BUILDING_OPENDOORS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include "OpenDoor.h"
#include "ODGen.h"
#include "ODCom.h"
#include "ODInEx.h"
#include "ODUtil.h"
#include "ODCP437.h"

BOOL bDoorDropMute;
BOOL bDoorDropMono;
WORD wDoorDropIdle;
static DWORD dwTimeLeft;

/* Names are unique across sections. Keep the required groups contiguous. */
enum {
   FileTime, Software, SystemName, Sysop, Node, Comm,
   Charset, Alias, Number, UserKey, Terminal, Columns, Rows,
   FileUTF8, RealName, Location, Role, Level, Rip, Mono, Pause, Expert,
   Sound, Display, TimeLeft, Idle, Handle, Port, Base, Irq, Rate, KeyCount
};
static const char * const keys[KeyCount] = {
   "FILE_TIME", "SYS_SOFTWARE", "SYS_NAME", "SYS_OP", "SYS_NODE_NUM", "COMM_TYPE",
   "COMM_CHARSET", "USER_ALIAS", "USER_NUMBER", "USER_KEY", "TERM_TYPE",
   "TERM_COLS", "TERM_ROWS", "FILE_UTF8", "USER_REALNAME", "USER_LOCATION",
   "USER_ROLE", "X_SBBS_LEVEL", "TERM_RIP", "TERM_MONO", "PREF_PAUSE",
   "PREF_EXPERT", "PREF_SOUND", "LOCAL_DISPLAY", "TIME_LEFT", "IDLE_LIMIT",
   "COMM_HANDLE", "COMM_PORT", "UART_BASE", "UART_IRQ", "COMM_RATE"
};

/* Bounded heap storage, independent of the size of unknown sections. */
typedef struct {
   /* A 255-byte line includes a key and '='. Avoid a 256-byte stride,
    * which Turbo C 2.01 miscompiles when indexing through a far pointer. */
   char value[KeyCount][255];
   DWORD number[KeyCount];
   BYTE seen[KeyCount];
   char line[257];
   DWORD_PTR handle;
   tComMethod method;
} tDoorDrop;

DWORD ODDropRemaining(void)
{
   DWORD elapsed;
   ODSessionTimeGet(&elapsed, NULL);
   return elapsed < dwTimeLeft ? dwTimeLeft - elapsed : 0;
}

static BOOL ODDropRead(FILE *file, tDoorDrop *record)
{
   int ch;
   unsigned length = 0;
   unsigned i;
   char *line = record->line;
   char *equals;

   for(;;)
   {
      ch = fgetc(file);
      if(ch == 0) return FALSE;
      if(ch != '\n' && ch != EOF && ch != 26)
      {
         if(length == 256) return FALSE;
         line[length++] = (char)ch;
         continue;
      }
      if(length && line[length - 1] == '\r') --length;
      if(length > 255) return FALSE;
      line[length] = 0;
      equals = strchr(line, '=');
      if(equals != NULL)
      {
         *equals++ = 0;
         for(i = 0; i < KeyCount; ++i)
         {
            if(strcmp(line, keys[i]) != 0) continue;
            if(!record->seen[i])
            {
               strcpy(record->value[i], equals);
               record->seen[i] = TRUE;
            }
            break;
         }
      }
      if(ch != '\n') break;
      length = 0;
   }
   return !ferror(file);
}

/* Use long arithmetic on 16-bit compilers. */
static BOOL ODDropNumber(const char *text, DWORD *result)
{
   DWORD n = 0;
   unsigned digit;
   if(!*text) return FALSE;
   if(*text == '0' && text[1]) return FALSE;
   while(*text)
   {
      digit = (unsigned)(*text++ - '0');
      if(digit > 9) return FALSE;
      if(n > (2147483647UL - digit) / 10) return FALSE;
      n = n * 10 + digit;
   }
   *result = n;
   return TRUE;
}

static BOOL ODDropText(const char *text, BOOL utf8)
{
   unsigned left = (unsigned)strlen(text);
   DWORD c;
   int size;
   if(!left) return FALSE;
   if(text[0] == ' ' || text[left - 1] == ' ') return FALSE;
   while(left)
   {
      if(utf8)
      {
         size = ODDecodeUTF8((const BYTE *)text, left, &c);
         if(size <= 0) return FALSE;
         if(c >= 128 && c <= 160) return FALSE;
         if(c >= 0x2028 && c <= 0x202e) return FALSE;
         if(c >= 0x2066 && c <= 0x2069) return FALSE;
      }
      else
      {
         c = (BYTE)*text;
         if(c == 255) return FALSE;
         size = 1;
      }
      if(c < 32 || c == 127) return FALSE;
      text += size;
      left -= size;
   }
   return TRUE;
}

static BOOL ODDropKey(const char *text)
{
#define KEY_ALNUM "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
   size_t n = strlen(text);
   if(n == 0 || n > 64) return FALSE;
   if(!strchr(KEY_ALNUM, *text)) return FALSE;
   return strspn(text, KEY_ALNUM "._-") == n;
#undef KEY_ALNUM
}

/* Resolve exactly the requested transport. Zero can be a valid descriptor. */
static BOOL ODDropConnection(tDoorDrop *r)
{
   const char *type = r->value[Comm];
   if(strcmp(type, "local") == 0)
   {
#ifdef ODPLAT_NIX
      r->method = kComMethodStdIO;
#endif
      return TRUE;
   }
   if(strcmp(r->value[Charset], "CP437") != 0
      && strcmp(r->value[Charset], "UTF-8") != 0)
      return FALSE;
#ifdef ODPLAT_NIX
   if(strcmp(type, "stdio") == 0)
   {
      r->method = kComMethodStdIO;
      return TRUE;
   }
#endif
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
   if(strcmp(type, "socket") == 0)
      r->method = kComMethodSocket;
   else if(strcmp(type, "telnet") == 0)
      r->method = kComMethodTelnetSocket;
   else if(strcmp(type, "serial") == 0)
   {
#ifdef ODPLAT_NIX
      r->method = kComMethodStdIO;
#else
      r->method = kComMethodWin32;
#endif
   }
   else return FALSE;
   if(r->value[Handle][0] == '+') return FALSE;
   if(r->value[Handle][0] == '0' && r->value[Handle][1]) return FALSE;
   if(!ODParseOpenHandle(r->value[Handle], &r->handle)) return FALSE;
#ifdef ODPLAT_NIX
   if(r->handle > (DWORD_PTR)INT_MAX) return FALSE;
#else
   if(r->handle == (DWORD_PTR)-1) return FALSE;
#endif
#else
   if(!r->number[Port] || r->number[Port] > 255) return FALSE;
   if(strcmp(type, "fossil") == 0)
      r->method = kComMethodFOSSIL;
   else if(strcmp(type, "uart") == 0)
   {
      if(!r->number[Base] || r->number[Base] > 65535UL) return FALSE;
      if(!r->seen[Irq] || r->number[Irq] > 15) return FALSE;
      r->method = kComMethodUART;
   }
   else return FALSE;
#endif
   return TRUE;
}

static const BYTE numericKeys[] = { Node, Number, Columns, Rows, FileUTF8,
   Level, Mono, Pause, Expert, Sound, Display, TimeLeft, Idle, Port,
   Base, Irq, Rate };
static const BYTE textKeys[] = { Software, SystemName, Sysop, Alias,
   RealName, Location };

static BOOL ODDropValidate(tDoorDrop *r)
{
   unsigned i, key;
   unsigned last = strcmp(r->value[Comm], "local") == 0 ? Comm : Rows;
   for(i = 0; i <= last; ++i)
      if(!r->value[i][0]) return FALSE;
   for(i = 0; i < DIM(numericKeys); ++i)
   {
      key = numericKeys[i];
      if(r->seen[key] && !ODDropNumber(r->value[key], &r->number[key]))
         return FALSE;
   }
   if(!r->number[Node] || r->number[Node] > 65535UL) return FALSE;
   if(r->number[Level] > 99) return FALSE;
   if(!r->seen[Columns]) r->number[Columns] = 80;
   if(!r->seen[Rows]) r->number[Rows] = 24;
   for(i = Columns; i <= Rows; ++i)
      if(!r->number[i] || r->number[i] > 65535UL) return FALSE;
   if(r->seen[UserKey] && !ODDropKey(r->value[UserKey])) return FALSE;
   for(i = 0; i < DIM(textKeys); ++i)
   {
      key = textKeys[i];
      if(r->seen[key] && !ODDropText(r->value[key], r->number[FileUTF8] != 0))
         return FALSE;
   }
   return ODDropConnection(r);
}

/* Convert once on ingestion. The wire encoding is independent of FILE_UTF8. */
static void ODDropApply(tDoorDrop *r)
{
   BOOL local = strcmp(r->value[Comm], "local") == 0;
   BOOL utf8 = strcmp(r->value[Charset], "UTF-8") == 0;
   unsigned i;
   struct {
      unsigned key;
      char *dest;
      size_t size;
   } fields[] = {
      { SystemName, od_control.system_name, sizeof(od_control.system_name) },
      { Sysop, od_control.sysop_name, sizeof(od_control.sysop_name) },
      { Alias, od_control.user_handle, sizeof(od_control.user_handle) },
      { RealName, od_control.user_name, sizeof(od_control.user_name) },
      { Location, od_control.user_location, sizeof(od_control.user_location) }
   };

   if(!r->seen[RealName])
      fields[3].key = r->seen[Alias] ? Alias : Sysop;
   for(i = 0; i < DIM(fields); ++i)
   {
      char *source = r->value[fields[i].key];
      if(r->number[FileUTF8] != 0)
         ODBBSDevCopyText(fields[i].dest, fields[i].size, source);
      else
         od_cp437_to_utf8(fields[i].dest, fields[i].size, source);
   }

   od_control.od_node = (WORD)r->number[Node];
   od_control.user_num = r->number[Number] > 65535UL ? 0 : (WORD)r->number[Number];
   od_control.user_security = (WORD)r->number[Level];
   bIsSysop = strcmp(r->value[Role], "sysop") == 0;
   bIsCoSysop = strcmp(r->value[Role], "cosysop") == 0;
   od_control.user_screenwidth = (WORD)r->number[Columns];
   od_control.user_screen_length = (WORD)r->number[Rows];
   od_control.user_avatar = strcmp(r->value[Terminal], "avatar") == 0;
   od_control.user_ansi = od_control.user_avatar || strcmp(r->value[Terminal], "ansi") == 0;
   od_control.user_rip = strcmp(r->value[Terminal], "ansi") == 0 && r->value[Rip][0] != 0;
   od_control.user_expert = r->number[Expert] != 0;
   od_control.od_page_pausing = !r->seen[Pause] || r->number[Pause] != 0;
   bDoorDropMono = r->number[Mono] != 0;
   bDoorDropMute = r->seen[Sound] && !r->number[Sound];
   if(!local && r->seen[Display] && !r->number[Display])
      od_control.od_silent_mode = TRUE;
   wDoorDropIdle = r->number[Idle] > 32767 ? 0 : (WORD)r->number[Idle];
   bLauncherDeadlineSet = r->seen[TimeLeft];
   dwTimeLeft = r->number[TimeLeft];
   od_control.user_timelimit = OD_TIMELIMIT_MAX;
   od_control.od_force_local = local;
   od_control.od_use_socket = r->method == kComMethodSocket
      || r->method == kComMethodTelnetSocket;
   od_control.od_open_handle = r->handle;
   bLauncherOpenHandleSet = od_control.od_use_socket
      || strcmp(r->value[Comm], "serial") == 0;
   nLauncherComMethod = r->method;
   bLauncherSession = TRUE;
   nForcedPort = -1;
   dwForcedBPS = 1;
   od_control.od_no_fossil = r->method == kComMethodUART;
   od_control.od_cp437_to_utf8_out = utf8;
   od_set_input_utf8(utf8);
   od_set_user_8bit(TRUE);
#ifdef ODPLAT_NIX
   od_control.baud = 1;
#else
   od_control.baud = local ? 0 : 1;
#endif
#if defined(ODPLAT_DOS) || defined(ODPLAT_DOS32)
   if(!local)
   {
      od_control.port = (INT16)(r->number[Port] - 1);
      od_control.od_com_address = (INT16)r->number[Base];
      od_control.od_com_irq = (BYTE)r->number[Irq];
      if(r->number[Rate]) od_control.baud = r->number[Rate];
      else od_control.od_disable |= DIS_BPS_SETTING;
   }
#endif
}

BOOL ODInitReadDoorDrop(char *path)
{
   tDoorDrop *record;
   FILE *file;
   BOOL valid;
   if(!ODBBSDevAbsolutePath(path) || !ODStringHasTail(path, ".ini"))
      return FALSE;
   file = fopen(path, "rb");
   if(!file) return FALSE;
   record = (tDoorDrop *)calloc(1, sizeof(*record));
   valid = record != NULL && ODDropRead(file, record);
   fclose(file);
   if(valid) valid = ODDropValidate(record);
   if(valid)
   {
      pszLauncherStorage = (char *)malloc(65);
      if(!pszLauncherStorage) valid = FALSE;
      else
      {
         strcpy(pszLauncherStorage, record->value[UserKey]);
         pszLauncherUserID = pszLauncherStorage;
         ODDropApply(record);
      }
   }
   free(record);
   return valid;
}
