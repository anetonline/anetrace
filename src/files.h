/* ANetRACE -- files several nodes share. */
#ifndef AR_FILES_H
#define AR_FILES_H
#include <stdio.h>
void  make_dir(const char *path);
int   replace_file(const char *tmp, const char *path);  /* tmp takes path's place in one step */
/* To read a file several nodes share.  NULL and *bad 0: there is none yet.  *bad 1: it is
 * there and can't be read, and replace_file() leaves it alone until it has been. */
FILE *open_kept(const char *path, int *bad);
FILE *open_kept_as(const char *path, const char *mode, int *bad);
int   file_unread(const char *path);                    /* the last try at it failed */
void *lock_file(const char *path);                      /* waits up to 5 s; NULL = no luck */
void  unlock_file(void *lock);
#endif
