/* ANetRACE -- whose progress it is when the same caller is on twice.
 *
 * A dropped line can leave its door running for a while.  The newest session
 * takes the seat before it loads anything; from then on the older one writes
 * nothing, so it can't put old progress over new.  Nobody is locked out. */
#ifndef ANR_SEAT_H
#define ANR_SEAT_H
void seat_take(const char *file);      /* this session has the progress in `file` from now on */
int  seat_mine(void);                  /* 0: a newer session has it */
#endif
