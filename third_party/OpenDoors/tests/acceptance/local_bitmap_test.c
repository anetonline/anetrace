/* Public bitmap API against the actual local st_console window. */

#include <stdlib.h>
#include "test_support.h"

#ifdef ODPLAT_NIX
#include <sys/socket.h>
#include <unistd.h>
#endif

#ifdef ODPLAT_WIN32
#include "windows_socket_pair.h"

static HWND bitmap_window;
static unsigned window_count;

static BOOL CALLBACK find_window(HWND window, LPARAM unused)
{
   DWORD process;
   WCHAR name[32];

   (void)unused;
   GetWindowThreadProcessId(window, &process);
   if(process == GetCurrentProcessId() && GetClassNameW(window, name, 32)
      && lstrcmpW(name, L"STConsoleGDI") == 0)
   {
      bitmap_window = window;
      ++window_count;
   }
   return(TRUE);
}

static HWND only_window(void)
{
   bitmap_window = NULL;
   window_count = 0;
   EnumWindows(find_window, 0);
   return(window_count == 1 ? bitmap_window : NULL);
}

static COLORREF window_pixel(HWND window, int x, int y)
{
   HDC dc;
   COLORREF pixel;

   RedrawWindow(window, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
   dc = GetDC(window);
   pixel = GetPixel(dc, x, y);
   ReleaseDC(window, dc);
   return(pixel);
}

static BOOL wait_for_pixel(HWND window, int x, int y, COLORREF color)
{
   unsigned attempt;
   for(attempt = 0; attempt < 100; ++attempt)
   {
      if(window_pixel(window, x, y) == color)
         return(TRUE);
      Sleep(10);
   }
   return(FALSE);
}

/* Query the cursor selected by SetCursor on the window thread. The desktop
 * cursor can be suppressed or unavailable on a headless Windows runner. */
static volatile LONG pointer_selected;

static LRESULT CALLBACK read_window_pointer(int code, WPARAM wparam, LPARAM lparam)
{
   if(code == HC_ACTION)
   {
      const CWPSTRUCT *message = (const CWPSTRUCT *)lparam;
      if(message->message == WM_NULL && message->wParam == (WPARAM)&pointer_selected)
         InterlockedExchange(&pointer_selected, GetCursor() != NULL);
   }
   return(CallNextHookEx(NULL, code, wparam, lparam));
}

static BOOL wait_for_pointer(HWND window, BOOL visible)
{
   DWORD thread = GetWindowThreadProcessId(window, NULL);
   HHOOK hook;
   unsigned attempt;
   LONG selected;

   if(thread == 0)
      return(FALSE);
   hook = SetWindowsHookExW(WH_CALLWNDPROC, read_window_pointer, NULL, thread);
   if(hook == NULL)
   {
      fprintf(stderr, "Cannot observe the window cursor (%lu)\n", GetLastError());
      return(FALSE);
   }
   for(attempt = 0; attempt < 100; ++attempt)
   {
      InterlockedExchange(&pointer_selected, -1);
      SendMessageW(window, WM_NULL, (WPARAM)&pointer_selected, 0);
      selected = pointer_selected;
      if(selected == visible || selected == -1)
         break;
      Sleep(10);
   }
   if(!UnhookWindowsHookEx(hook))
      return(FALSE);
   if(selected == -1)
      fprintf(stderr, "The window thread did not report its cursor\n");
   return(selected == visible);
}

static int check_window_pointer(HWND window, tODBitmap *bitmap, const RECT *client)
{
   POINT original;
   POINT center;
   POINT top;
   RECT frame;

   center.x = client->right / 2;
   center.y = client->bottom / 2;
   top.x = center.x;
   top.y = 0;
   OD_TEST_CHECK(GetCursorPos(&original));
   OD_TEST_CHECK(ClientToScreen(window, &center));
   OD_TEST_CHECK(ClientToScreen(window, &top));
   OD_TEST_CHECK(GetWindowRect(window, &frame));
   top.y = (top.y + frame.top) / 2;

   OD_TEST_CHECK(SetCursorPos(center.x, center.y));
   SendMessageW(window, WM_SETCURSOR, (WPARAM)window,
      MAKELPARAM(HTCLIENT, WM_MOUSEMOVE));
   OD_TEST_CHECK(wait_for_pointer(window, TRUE));
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, FALSE) == OD_BITMAP_OK);
   OD_TEST_CHECK(wait_for_pointer(window, FALSE));

   OD_TEST_CHECK(SetCursorPos(top.x, top.y));
   SendMessageW(window, WM_SETCURSOR, (WPARAM)window,
      MAKELPARAM(HTCAPTION, WM_NCMOUSEMOVE));
   OD_TEST_CHECK(wait_for_pointer(window, TRUE));
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, TRUE) == OD_BITMAP_OK);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, FALSE) == OD_BITMAP_OK);
   OD_TEST_CHECK(wait_for_pointer(window, TRUE));

   OD_TEST_CHECK(SetCursorPos(center.x, center.y));
   SendMessageW(window, WM_SETCURSOR, (WPARAM)window,
      MAKELPARAM(HTCLIENT, WM_MOUSEMOVE));
   OD_TEST_CHECK(wait_for_pointer(window, FALSE));

   SendMessageW(window, WM_LBUTTONDOWN, MK_LBUTTON,
      MAKELPARAM(client->right / 2, client->bottom / 2));
   OD_TEST_CHECK(SetCursorPos(top.x, top.y));
   SendMessageW(window, WM_MOUSEMOVE, MK_LBUTTON,
      MAKELPARAM(client->right / 2, -1));
   OD_TEST_CHECK(wait_for_pointer(window, TRUE));
   OD_TEST_CHECK(SetCursorPos(center.x, center.y));
   SendMessageW(window, WM_MOUSEMOVE, MK_LBUTTON,
      MAKELPARAM(client->right / 2, client->bottom / 2));
   OD_TEST_CHECK(wait_for_pointer(window, FALSE));
   SendMessageW(window, WM_LBUTTONUP, 0,
      MAKELPARAM(client->right / 2, client->bottom / 2));

   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, TRUE) == OD_BITMAP_OK);
   OD_TEST_CHECK(wait_for_pointer(window, TRUE));
   OD_TEST_CHECK(SetCursorPos(original.x, original.y));
   return(0);
}

static BOOL wait_for_type(tODBitmap *bitmap, tODBitmapEvent *event,
   tODBitmapEventType type)
{
   unsigned attempt;
   for(attempt = 0; attempt < 32; ++attempt)
   {
      if(od_local_bitmap_wait(bitmap, event, 1000) != OD_BITMAP_OK)
         return(FALSE);
      if(event->type == type)
         return(TRUE);
   }
   return(FALSE);
}
#endif

static unsigned kernel_calls;

static void count_kernel_calls(void)
{
   ++kernel_calls;
}

int main(int argc, char **argv)
{
   static BYTE pixels[644 * 200];
   tODBitmapColor palette[16] = {{0, 0, 0}, {0xcc, 0x20, 0x10}};
   const tODBitmapMode mode = {640, 200, 4, 3, OD_BITMAP_INDEX8, 16};
   const tODBitmapFrame frame = {pixels, sizeof(pixels), 644, palette};
   tODBitmap *bitmap;
   tODBitmap *second = NULL;
   tODBitmapEvent event;
   INT column;
   INT row;
   int result;
   int remote = argc == 2 && strcmp(argv[1], "remote") == 0;
   tODInputEvent input;
#ifdef ODPLAT_WIN32
   SOCKET door_socket;
   SOCKET caller;
   HWND window;
   RECT client;
   RECT original;
   POINT saved_pointer;
   COLORREF text_pixel;
   unsigned attempt;
#else
   int sockets[2];
   int caller;
#endif

#ifdef ODPLAT_NIX
   if(getenv("DISPLAY") == NULL && getenv("WAYLAND_DISPLAY") == NULL)
      return(77);
#endif
   ODTestConfigureLocal();
   od_control.od_disable &= ~DIS_LOCAL_INPUT;
   od_control.od_silent_mode = FALSE;
   od_control.user_ansi = TRUE;
   if(remote)
   {
      od_control.od_force_local = FALSE;
      od_control.od_info_type = CUSTOM;
      od_control.baud = od_control.od_connect_speed = 38400;
      od_control.od_use_socket = TRUE;
#ifdef ODPLAT_WIN32
      OD_TEST_CHECK(ODTestCreateSocketPair(&door_socket, &caller));
      od_control.od_open_handle = (DWORD_PTR)door_socket;
#else
      OD_TEST_CHECK(socketpair(AF_UNIX, SOCK_STREAM, 0, sockets) == 0);
      od_control.od_open_handle = (DWORD_PTR)sockets[0];
      caller = sockets[1];
#endif
   }
   od_init();
   if(remote)
   {
      OD_TEST_CHECK(od_control.od_com_method == COM_SOCKET);
      OD_TEST_CHECK(od_control.baud != 0);
   }
   od_disp_str("Bitmap text state");
   od_set_cursor(5, 7);
#ifdef ODPLAT_WIN32
   window = only_window();
   OD_TEST_CHECK(window != NULL);
   OD_TEST_CHECK(GetWindowRect(window, &original));
   OD_TEST_CHECK(GetClientRect(window, &client));
   /* The first paint can still be pending when the window appears. */
   for(attempt = 0; attempt < 100; ++attempt)
   {
      text_pixel = window_pixel(window, 0, client.bottom - 1);
      if(text_pixel != CLR_INVALID)
         break;
      Sleep(10);
   }
   OD_TEST_CHECK(text_pixel != CLR_INVALID);
#endif

   result = od_local_bitmap_open(&mode, &bitmap);
#ifdef ODPLAT_NIX
   if(!remote && result == OD_BITMAP_UNAVAILABLE)
   {
      od_exit(0, FALSE);
      return(77);
   }
#endif
   OD_TEST_CHECK(result == OD_BITMAP_OK);
   OD_TEST_CHECK(od_local_bitmap_open(&mode, &second) == OD_BITMAP_ERROR);
   OD_TEST_CHECK(second == NULL);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(NULL, FALSE) == OD_BITMAP_ERROR);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, FALSE) == OD_BITMAP_OK);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, TRUE) == OD_BITMAP_OK);
   memset(pixels, 1, sizeof(pixels));
   OD_TEST_CHECK(od_local_bitmap_present(bitmap, &frame) == OD_BITMAP_OK);
   if(remote)
   {
      unsigned i;
      od_control.od_ker_exec = count_kernel_calls;
      for(i = 0; i < 2; ++i)
      {
#ifdef ODPLAT_WIN32
         Sleep(300);
#else
         sleep(1);
#endif
         kernel_calls = 0;
         if(i == 0)
         {
            result = od_local_bitmap_wait(bitmap, &event, 0);
            OD_TEST_CHECK(result == OD_BITMAP_OK || result == OD_BITMAP_TIMEOUT);
            OD_TEST_CHECK(kernel_calls == 1);
         }
         OD_TEST_CHECK(od_local_bitmap_present(bitmap, &frame) == OD_BITMAP_OK);
         OD_TEST_CHECK(kernel_calls >= 1);
      }
      od_control.od_ker_exec = NULL;
   }
   pixels[643] = 255;
   OD_TEST_CHECK(od_local_bitmap_present(bitmap, &frame) == OD_BITMAP_OK);
   memset(pixels, 15, sizeof(pixels));
   palette[1].blue = 0xff;

   if(remote)
   {
      static const char caller_text[] = "Caller terminal";
      static const char expected[] = "Bitmap text state\x1b[5;7HCaller terminal";
      char wire[sizeof(expected) - 1];
      int received = 0;

      od_disp(caller_text, sizeof(caller_text) - 1, FALSE);
      while(received < (int)sizeof(wire))
      {
         int count = (int)recv(caller, wire + received,
            (int)sizeof(wire) - received, 0);
         OD_TEST_CHECK(count > 0);
         received += count;
      }
      OD_TEST_CHECK(memcmp(wire, expected, sizeof(wire)) == 0);
      OD_TEST_CHECK(send(caller, "r", 1, 0) == 1);
   }

#ifdef ODPLAT_WIN32
   OD_TEST_CHECK(only_window() == window);
   OD_TEST_CHECK(wait_for_pixel(window, client.right / 2, client.bottom / 2,
      RGB(0xcc, 0x20, 0x10)));
   if(!remote)
      OD_TEST_CHECK(check_window_pointer(window, bitmap, &client) == 0);
   OD_TEST_CHECK(SetWindowPos(window, NULL, 0, 0, 590, 480,
      SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
   OD_TEST_CHECK(GetClientRect(window, &client));
   OD_TEST_CHECK(wait_for_pixel(window, client.right / 2, client.bottom / 2,
      RGB(0xcc, 0x20, 0x10)));
   pixels[0] = 16;
   OD_TEST_CHECK(od_local_bitmap_present(bitmap, &frame) == OD_BITMAP_ERROR);
   OD_TEST_CHECK(wait_for_pixel(window, client.right / 2, client.bottom / 2,
      RGB(0xcc, 0x20, 0x10)));
   memset(pixels, 1, sizeof(pixels));
   OD_TEST_CHECK(od_local_bitmap_present(bitmap, &frame) == OD_BITMAP_OK);
   OD_TEST_CHECK(wait_for_pixel(window, client.right / 2, client.bottom / 2,
      RGB(0xcc, 0x20, 0xff)));
   OD_TEST_CHECK(PostMessageW(window, WM_CHAR, 'k', 0));
   OD_TEST_CHECK(wait_for_type(bitmap, &event, OD_BITMAP_CHARACTER));
   OD_TEST_CHECK(event.data.key == 'k');
   OD_TEST_CHECK(PostMessageW(window, WM_KEYDOWN, VK_F12, 0));
   OD_TEST_CHECK(wait_for_type(bitmap, &event, OD_BITMAP_EXTENDED_KEY));
   OD_TEST_CHECK(event.data.key == OD_KEY_F12);
   OD_TEST_CHECK(PostMessageW(window, WM_MOUSEMOVE, 0,
      MAKELPARAM(client.right / 2, client.bottom / 2)));
   OD_TEST_CHECK(wait_for_type(bitmap, &event, OD_BITMAP_MOUSE_MOVE));
   OD_TEST_CHECK(event.data.mouse.x >= 318 && event.data.mouse.x <= 321);
   OD_TEST_CHECK(event.data.mouse.y >= 98 && event.data.mouse.y <= 101);
   if(!remote)
   {
      POINT center;

      center.x = client.right / 2;
      center.y = client.bottom / 2;
      OD_TEST_CHECK(GetCursorPos(&saved_pointer));
      OD_TEST_CHECK(ClientToScreen(window, &center));
      OD_TEST_CHECK(SetCursorPos(center.x, center.y));
      OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, FALSE) == OD_BITMAP_OK);
      OD_TEST_CHECK(wait_for_pointer(window, FALSE));
   }
   OD_TEST_CHECK(PostMessageW(window, WM_CLOSE, 0, 0));
   OD_TEST_CHECK(wait_for_type(bitmap, &event, OD_BITMAP_CLOSE));
   OD_TEST_CHECK(od_local_bitmap_wait(bitmap, &event, 0) == OD_BITMAP_ERROR);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, TRUE) == OD_BITMAP_ERROR);
#else
   do
   {
      result = od_local_bitmap_wait(bitmap, &event, 0);
   } while(result == OD_BITMAP_OK);
   OD_TEST_CHECK(result == OD_BITMAP_TIMEOUT);
   OD_TEST_CHECK(od_local_bitmap_wait(bitmap, &event, 60) == OD_BITMAP_TIMEOUT);
#endif
   if(remote)
   {
      OD_TEST_CHECK(od_get_input(&input, 1000, GETIN_NORMAL));
      OD_TEST_CHECK(input.EventType == EVENT_CHARACTER && input.chKeyPress == 'r');
      OD_TEST_CHECK(input.bFromRemote);
   }
   od_local_bitmap_close(bitmap);
   OD_TEST_CHECK(od_local_bitmap_set_pointer_visible(bitmap, TRUE) == OD_BITMAP_ERROR);
   od_get_cursor(&row, &column);
   OD_TEST_CHECK(row == 5 && column == 7);
#ifdef ODPLAT_WIN32
   OD_TEST_CHECK(only_window() == window);
   if(!remote)
   {
      OD_TEST_CHECK(wait_for_pointer(window, TRUE));
      OD_TEST_CHECK(SetCursorPos(saved_pointer.x, saved_pointer.y));
   }
   OD_TEST_CHECK(SetWindowPos(window, NULL, 0, 0, original.right - original.left,
      original.bottom - original.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE));
   OD_TEST_CHECK(GetClientRect(window, &client));
   OD_TEST_CHECK(wait_for_pixel(window, 0, client.bottom - 1, text_pixel));
   OD_TEST_CHECK(PostMessageW(window, WM_CHAR, 't', 0));
   OD_TEST_CHECK(od_get_input(&input, 1000, GETIN_NORMAL));
   OD_TEST_CHECK(input.EventType == EVENT_CHARACTER && input.chKeyPress == 't');
   OD_TEST_CHECK(!input.bFromRemote);
#endif
   OD_TEST_CHECK(od_local_bitmap_open(&mode, &bitmap) == OD_BITMAP_OK);
   od_exit(0, FALSE);
#ifdef ODPLAT_WIN32
   OD_TEST_CHECK(only_window() == NULL);
#endif
   if(remote)
   {
#ifdef ODPLAT_WIN32
      closesocket(caller);
      WSACleanup();
#else
      close(caller);
#endif
   }
   return(0);
}
