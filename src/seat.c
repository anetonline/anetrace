/* ANetRACE -- see seat.h.  The mark is a small file beside the progress, *.on. */
#include "seat.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <process.h>
#define getpid _getpid
#else
#include <unistd.h>
#endif
static char s_path[160], s_mark[64];

void seat_take(const char *file)
{
    static unsigned count;
    FILE *f;
    snprintf(s_path, sizeof s_path, "%s.on", file);
    snprintf(s_mark, sizeof s_mark, "%ld-%ld-%u", (long)time(NULL), (long)getpid(), ++count);
    f = fopen(s_path, "w");
    if (f) { fprintf(f, "%s\n", s_mark); fclose(f); }
    else s_path[0] = 0;                 /* a full disk: play on as before */
}
int seat_mine(void)
{
    char line[64] = "";
    FILE *f;
    if (!s_path[0]) return 1;
    if (!(f = fopen(s_path, "r"))) return 1;      /* tidied away: nobody else has it */
    if (!fgets(line, sizeof line, f)) line[0] = 0;
    fclose(f);
    line[strcspn(line, "\r\n")] = 0;
    return !strcmp(line, s_mark);
}
