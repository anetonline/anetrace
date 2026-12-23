/* Exercise the example with real records and failing I/O at each ticket. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ex_votio.h"

#define CHECK(expr) do { if(!(expr)) { \
   fprintf(stderr, "%d: %s\n", __LINE__, #expr); exit(1); \
} } while(0)

static int ticket, held, closed, fail_close, fail_write, fail_release;

BOOL ODCALL od_reserve_request(const char *name)
{
   CHECK(!held);
   ++ticket;
   if(ticket == 3)
   {
      /* A separate vote can finish between the claim and compensation. */
      FILE *other = fopen("vote.usr", "r+b");
      CHECK(other && fseek(other, 37L, SEEK_SET) == 0);
      CHECK(fputc(1, other) == 1 && fclose(other) == 0);
   }
   CHECK(!strcmp(name, ticket == 2 ? "VoteQuestions" : "VoteUsers"));
   held = TRUE;
   closed = FALSE;
   return(TRUE);
}

tODReserveResult ODCALL od_reserve_wait(tODMilliSec wait)
{
   CHECK(held && wait == 20000);
   return(OD_RESERVE_ACQUIRED);
}

BOOL ODCALL od_reserve_end(void)
{
   CHECK(held && closed);
   held = FALSE;
   return(ticket != fail_release);
}

static int test_close(FILE *file)
{
   CHECK(held && !closed);
   closed = TRUE;
   CHECK(fclose(file) == 0);
   return(ticket == fail_close ? EOF : 0);
}

static size_t test_write(const void *data, size_t size, size_t count, FILE *file)
{
   CHECK(held && !closed);
   if(ticket == fail_write) return(0);
   return(fwrite(data, size, count, file));
}

#define MULTINODE_AWARE
#define fclose test_close
#define fwrite test_write
#include "ex_votio.c"
#undef fwrite
#undef fclose

static tUserRecord user;
static tQuestionRecord question;

static void prepare(void)
{
   FILE *f;
   unsigned char row[VOTE_QUESTION_RECORD_SIZE];
   CHECK(!held);
   ticket = fail_close = fail_write = fail_release = 0;
   memset(&user, 0, sizeof(user));
   strcpy(user.szUserName, "Caller");
   memset(&question, 0, sizeof(question));
   strcpy(question.szQuestion, "Question");
   strcpy(question.aszAnswer[0], "Yes");
   question.nTotalAnswers = 1;
   question.bCanAddAnswers = TRUE;
   f = fopen("vote.usr", "wb");
   CHECK(f && VoteUserRecordEncode(row, &user));
   CHECK(fwrite(row, VOTE_USER_RECORD_SIZE, 1, f) == 1 && fclose(f) == 0);
   f = fopen("vote.qst", "wb");
   CHECK(f && VoteQuestionRecordEncode(row, &question));
   CHECK(fwrite(row, VOTE_QUESTION_RECORD_SIZE, 1, f) == 1 && fclose(f) == 0);
}

static void verify(int tickets, int claimed, int counted)
{
   FILE *f;
   CHECK(!held && ticket == tickets);
   f = fopen("vote.usr", "rb");
   CHECK(f && VoteUserRecordRead(f, &user) == kVoteIOSuccess);
   CHECK(fclose(f) == 0);
   CHECK(user.bVotedOnQuestion[0] == claimed);
   CHECK(user.bVotedOnQuestion[1] == (tickets == 3));
   f = fopen("vote.qst", "rb");
   CHECK(f && VoteQuestionRecordRead(f, &question) == kVoteIOSuccess);
   CHECK(fclose(f) == 0);
   CHECK(question.uTotalVotes == (DWORD)counted);
}

static void test_flags(void)
{
   prepare();
   strcpy(user.szUserName, "Someone else");
   CHECK(VoteSetFlag(0, &user, 0, TRUE) == kVoteCastFailed);
   verify(1, 0, 0);
   ticket = 0;
   CHECK(VoteSetFlag(0, &user, 0, TRUE) == kVoteCastSuccess);
   verify(1, 1, 0);
   ticket = 0;
   CHECK(VoteSetFlag(0, &user, 0, FALSE) == kVoteCastSuccess);
   verify(1, 0, 0);
}

static void test_answers(void)
{
   static tQuestionRecord current;
   prepare();
   current = question;
   current.nTotalAnswers = MAX_ANSWERS;
   CHECK(VoteCountAnswer(&current, &question, NEW_ANSWER, "No") == kVoteCastFull);
   current = question;
   current.bCanAddAnswers = FALSE;
   CHECK(VoteCountAnswer(&current, &question, NEW_ANSWER, "No") == kVoteCastFailed);
   current = question;
   ++current.uCreationTime;
   CHECK(VoteCountAnswer(&current, &question, 0, NULL) == kVoteCastFailed);
   current = question;
   current.uTotalVotes = 0xffffffffUL;
   CHECK(VoteCountAnswer(&current, &question, 0, NULL) == kVoteCastFailed);
   current = question;
   current.auVotesForAnswer[0] = 0xffffffffUL;
   CHECK(VoteCountAnswer(&current, &question, 0, NULL) == kVoteCastFailed);
   current = question;
   CHECK(VoteCountAnswer(&current, &question, 0, NULL) == kVoteCastSuccess);
   CHECK(current.uTotalVotes == 1 && current.auVotesForAnswer[0] == 1);
}

static void test_cast(void)
{
   int i;
   prepare();
   CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastSuccess);
   verify(2, 1, 1);
   ticket = 0;
   user.bVotedOnQuestion[0] = FALSE;
   CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastDuplicate);
   CHECK(user.bVotedOnQuestion[0]);
   verify(1, 1, 1);

   prepare();
   CHECK(VoteCast(0, &user, 0, &question, -1, "No") == kVoteCastSuccess);
   verify(2, 1, 1);
   CHECK(question.nTotalAnswers == 2 && question.auVotesForAnswer[1] == 1);

   prepare();
   strcpy(question.aszAnswer[0], "Changed");
   CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastFailed);
   verify(3, 0, 0);

   for(i = 1; i <= 3; ++i)
   {
      prepare();
      fail_close = i;
      if(i == 3) strcpy(question.szQuestion, "Changed");
      CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastUncertain);
      verify(i, i != 3, i == 2);

      prepare();
      fail_write = i;
      if(i == 3) strcpy(question.szQuestion, "Changed");
      CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastUncertain);
      verify(i, i != 1, 0);
   }
   prepare();
   fail_release = 2;
   CHECK(VoteCast(0, &user, 0, &question, 0, NULL) == kVoteCastUncertain);
   verify(2, 1, 1);
}

int main(void)
{
   tVoteFile file;
   CHECK(fopen("vote.usr", "rb") == NULL && fopen("vote.qst", "rb") == NULL);
   fail_close = 1;
   CHECK(VoteFileOpen(&file, "vote.usr", "VoteUsers", "w+b", 20));
   CHECK(!VoteFileClose(&file));
   CHECK(!held && VoteFileError(&file)[0] != '\0');
   test_flags();
   test_answers();
   test_cast();
   remove("vote.usr");
   remove("vote.qst");
   return(0);
}
