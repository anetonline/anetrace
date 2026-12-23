#include <winsock2.h>
#include <windows.h>

#include "test_support.h"
#include "../../src/ODRes.h"

static HWND frame;
static int chats;
static int exits;

static void ToggleChat(void)
{
   SendMessage(frame, WM_COMMAND, ID_DOOR_CHATMODE, 0);
}

static void StartChatOnReturn(void)
{
   od_control.od_ker_exec = NULL;
   ToggleChat();
}

static void BeforeChat(void)
{
   HWND dialog;
   DWORD started;

   ++chats;
   if(chats == 1)
   {
      /* End the first chat without sending a key to the door. */
      ToggleChat();
      return;
   }

   /* Close the frame during the second chat. Only confirm our own dialog. */
   PostMessage(frame, WM_CLOSE, 0, 0);
   started = GetTickCount();
   while(GetTickCount() - started < 5000)
   {
      dialog = NULL;
      while((dialog = FindWindowExA(NULL, dialog, "#32770", NULL)) != NULL)
      {
         if(GetWindow(dialog, GW_OWNER) == frame && GetDlgItem(dialog, IDYES))
         {
            SendMessage(dialog, WM_COMMAND, IDYES, 0);
            return;
         }
      }
      Sleep(10);
   }
}

static void BeforeExit(void)
{
   ++exits;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command,
   int show)
{
   DWORD pid;
   const char *registry = "ODCHAT.SYN";

   (void)instance;
   (void)previous;
   (void)command;
   (void)show;
   ODTestConfigureLocal();
   od_control.od_silent_mode = FALSE;
   od_control.od_cbefore_chat = BeforeChat;
   od_control.od_before_exit = BeforeExit;
   OD_TEST_CHECK(od_reserve_configure(registry));
   od_init();
   OD_TEST_CHECK(od_reserve_request("Chat"));
   OD_TEST_CHECK(od_reserve_wait(0) == OD_RESERVE_ACQUIRED);
   do
   {
      frame = FindWindowExA(NULL, frame, "ODFrame", NULL);
      OD_TEST_CHECK(frame != NULL);
      OD_TEST_CHECK(GetWindowThreadProcessId(frame, &pid) != 0);
   } while(pid != GetCurrentProcessId());

   ToggleChat();
   ToggleChat();
   od_kernel();
   OD_TEST_CHECK(chats == 0);

   ToggleChat();
   od_kernel();
   OD_TEST_CHECK(chats == 1 && !od_control.od_chat_active);
   OD_TEST_CHECK(exits == 0);

   /* The start arrives inside od_kernel, so chat and the nested close run
    * in the final dispatch. The registry must be closed on this return. */
   od_control.od_ker_exec = StartChatOnReturn;
   od_kernel();
   OD_TEST_CHECK(chats == 2 && !od_control.od_chat_active);
   OD_TEST_CHECK(exits == 1);
   OD_TEST_CHECK(remove(registry) == 0);
   OD_TEST_CHECK(od_control_get() == NULL);
   return(0);
}
