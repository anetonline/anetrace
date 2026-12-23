#include <stddef.h>

#if defined(__unix__) || defined(__APPLE__)
#pragma pack(push, 1)
#elif defined(_WIN32) || defined(WIN32) || defined(__WIN32__)
/* Include the Windows SDK at its required default packing. */
#include <ws2tcpip.h>
#include <windows.h>
#ifdef __WATCOMC__
#pragma pack( __push, 2 )
#else
#pragma pack(push, 2)
#endif
typedef struct { BYTE tag; DWORD value; } BeforeOpenDoors;
#endif

#include "OpenDoor.h"

#ifdef ODPLAT_WIN32
typedef struct { BYTE tag; DWORD value; } AfterOpenDoors;
#ifdef __WATCOMC__
#pragma pack( __pop )
#else
#pragma pack(pop)
#endif
typedef char check_initial_pack[offsetof(BeforeOpenDoors, value) == 2 ? 1 : -1];
typedef char check_restored_pack[offsetof(AfterOpenDoors, value)
   == offsetof(BeforeOpenDoors, value) ? 1 : -1];
typedef char check_control_pack[offsetof(tODControl, od_com_rx_buf) == 73 ? 1 : -1];
#endif

#ifdef ODPLAT_NIX
#if !defined(__cplusplus) && (!defined(__STDC_VERSION__) || __STDC_VERSION__ < 199901L)
typedef char check_legacy_char[sizeof(CHAR) == 1 ? 1 : -1];
#endif
typedef struct { char tag; DWORD value; } AfterOpenDoors;
#pragma pack(pop)
typedef char check_restored_pack[offsetof(AfterOpenDoors, value) == 1 ? 1 : -1];
typedef char check_control_pack[offsetof(tODControl, user_name)
   == (sizeof(void *) == 8 ? 292 : 284) ? 1 : -1];
#endif
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
typedef char check_dword[sizeof(DWORD) == 4 && sizeof(INT32) == 4 ? 1 : -1];
typedef char check_event[offsetof(tODInputEvent, dwCodePoint)
   == (sizeof(BOOL) == 4 ? 12 : 8) ? 1 : -1];
typedef char check_editor[offsetof(tODEditOptions, pfMenuCallback)
   == (sizeof(void *) == 8 ? 24 : 20) ? 1 : -1];
static OD_COMPONENT * volatile component = ODConfigInit;
static OD_PERSONALITY_PROC * volatile personality = pdef_opendoors;
#endif

#include "ODStat.h"

static DWORD (ODCALL * volatile pSaveScreenSize)(void) =
    od_save_screen_size;
static BOOL (ODCALL * volatile pSaveScreenEx)(void *, DWORD) =
    od_save_screen_ex;
static BOOL (ODCALL * volatile pRestoreScreenEx)(const void *, DWORD) =
    od_restore_screen_ex;

int main(void)
{
#if defined(ODPLAT_NIX) || defined(ODPLAT_WIN32)
    if (!component || !personality) return 1;
#endif
    return od_control_get() == &od_control && pSaveScreenSize != NULL
        && pSaveScreenEx != NULL && pRestoreScreenEx != NULL ? 0 : 1;
}
