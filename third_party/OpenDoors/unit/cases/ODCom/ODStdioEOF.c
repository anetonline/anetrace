static tPortInfo ut_port;

static void only_the_active_stream_can_end(void)
{
   hSerialPort = ODPTR2HANDLE(&ut_port, tPortInfo);
   ut_port.Method = kComMethodStdIO;
   ut_port.bStdioEOF = TRUE;
   od_control.baud = 0;
   UT_ASSERT(!utt_ODStdioEOF());
   od_control.baud = 9600;
   UT_ASSERT(utt_ODStdioEOF());
   ut_port.bStdioEOF = FALSE;
   UT_ASSERT(!utt_ODStdioEOF());
   ut_port.Method = kComMethodSocket;
   ut_port.bStdioEOF = TRUE;
   UT_ASSERT(!utt_ODStdioEOF());
   hSerialPort = 0;
   UT_ASSERT(!utt_ODStdioEOF());
}

static const UTTestCase ut_cases[] = {
   {"remote stream", only_the_active_stream_can_end}
};
