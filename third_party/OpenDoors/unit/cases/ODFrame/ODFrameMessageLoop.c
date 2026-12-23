#ifdef ODPLAT_WIN32
#define UT_CUSTOM_MOCK_GetMessageA
#define UT_CUSTOM_MOCK_ODFrameTranslateAccelerator
#define UT_CUSTOM_MOCK_TranslateMessage
#define UT_CUSTOM_MOCK_DispatchMessageA

static unsigned ut_get_calls, ut_translate_calls, ut_dispatch_calls;
static BOOL ut_close_on_get, ut_close_on_dispatch;

BOOL WINAPI utm_GetMessageA(LPMSG message, HWND window, UINT first, UINT last)
{
   UT_ASSERT_NULL(window);
   UT_ASSERT_EQ_UINT(0, first);
   UT_ASSERT_EQ_UINT(0, last);
   message->message = WM_NULL;
   if(ut_close_on_get)
      hwndCurrentFrame = NULL;
   return(ut_get_calls++ < 2);
}

BOOL utm_ODFrameTranslateAccelerator(HWND frame, LPMSG message)
{
   (void)message;
   UT_ASSERT_EQ_PTR((HWND)(UINT_PTR)1, frame);
   UT_ASSERT_EQ_PTR(frame, hwndCurrentFrame);
   return(ut_translate_calls++ == 0);
}

BOOL WINAPI utm_TranslateMessage(const MSG *message)
{
   (void)message;
   return(TRUE);
}

LRESULT WINAPI utm_DispatchMessageA(const MSG *message)
{
   (void)message;
   ++ut_dispatch_calls;
   if(ut_close_on_dispatch)
      hwndCurrentFrame = NULL;
   return(0);
}

static void run_loop(BOOL close_on_get, BOOL close_on_dispatch)
{
   ut_get_calls = ut_translate_calls = ut_dispatch_calls = 0;
   ut_close_on_get = close_on_get;
   ut_close_on_dispatch = close_on_dispatch;
   hwndCurrentFrame = (HWND)(UINT_PTR)1;
   utt_ODFrameMessageLoop((HANDLE)(UINT_PTR)2, hwndCurrentFrame);
}

static void dispatches_only_untranslated_messages(void)
{
   run_loop(FALSE, FALSE);
   UT_ASSERT_EQ_UINT(3, ut_get_calls);
   UT_ASSERT_EQ_UINT(2, ut_translate_calls);
   UT_ASSERT_EQ_UINT(1, ut_dispatch_calls);
}

static void stops_after_close_during_dispatch(void)
{
   run_loop(FALSE, TRUE);
   UT_ASSERT_EQ_UINT(2, ut_get_calls);
   UT_ASSERT_EQ_UINT(2, ut_translate_calls);
   UT_ASSERT_EQ_UINT(1, ut_dispatch_calls);
}

static void ignores_queued_message_after_sent_close(void)
{
   run_loop(TRUE, FALSE);
   UT_ASSERT_EQ_UINT(1, ut_get_calls);
   UT_ASSERT_EQ_UINT(0, ut_translate_calls);
   UT_ASSERT_EQ_UINT(0, ut_dispatch_calls);
}

static const UTTestCase ut_cases[] = {
   {"message loop", dispatches_only_untranslated_messages},
   {"close during dispatch", stops_after_close_during_dispatch},
   {"close during GetMessage", ignores_queued_message_after_sent_close}
};
#endif
