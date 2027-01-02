/* ANetRACE -- files several nodes share.  See files.h. */
#if !defined(_WIN32) && !defined(__FreeBSD__) && !defined(__APPLE__) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif
#include "files.h"
#include <errno.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

void make_dir(const char *path)
{
#ifdef _WIN32
    _mkdir(path);
#else
    mkdir(path, 0755);
#endif
}

/* A file that is there but couldn't be read (another node, a backup program or
 * the wrong owner had hold of it): it's remembered here, and replace_file()
 * leaves it alone until it has been read after all. */
static char s_unread[16][1100];
static int unread_at(const char *path) { int i; for (i = 0; i < 16; i++) if (s_unread[i][0] && !strcmp(s_unread[i], path)) return i; return -1; }
int file_unread(const char *path) { return unread_at(path) >= 0; }
FILE *open_kept_as(const char *path, const char *mode, int *bad)
{
    int i, e = 0, at = unread_at(path), tries = at < 0 ? 20 : 1;      /* a second, but only the first time */
    for (i = 0; i < tries; i++) {
        FILE *f = fopen(path, mode);
        if (f) { *bad = 0; if (at >= 0) s_unread[at][0] = 0; return f; }
        e = errno;
        if (e == ENOENT) break;
        if (i + 1 == tries) break;
#ifdef _WIN32
        Sleep(50);
#else
        { struct timespec ts = { 0, 50000000 }; nanosleep(&ts, NULL); }
#endif
    }
    *bad = e != ENOENT;
    if (!*bad) { if (at >= 0) s_unread[at][0] = 0; }
    else if (at < 0) {
        static unsigned next;
        for (i = 0; i < 16 && s_unread[i][0]; i++) { }
        snprintf(s_unread[i < 16 ? i : (int)(next++ % 16)], sizeof s_unread[0], "%s", path);
    }
    return NULL;
}
FILE *open_kept(const char *path, int *bad) { return open_kept_as(path, "r", bad); }
int replace_file(const char *tmp, const char *path)
{
    if (file_unread(path)) { remove(tmp); return 0; }
#ifdef _WIN32
    int i;
    for (i = 0; i < 40; i++) {           /* another node may have it open for a moment */
        if (MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return 1;
        Sleep(50);
    }
#else
    if (rename(tmp, path) == 0) return 1;
#endif
    remove(tmp);
    return 0;
}

/* The system drops the lock if the door dies, so none is ever left behind. */
void *lock_file(const char *path)
{
    int i;
#ifdef _WIN32
    for (i = 0; i < 100; i++) {
        HANDLE h = CreateFileA(path, GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
        if (h != INVALID_HANDLE_VALUE) return h;
        Sleep(50);
    }
    return NULL;
#else
    int fd = open(path, O_RDWR | O_CREAT, 0644);
    struct flock l = { 0 };
    if (fd < 0) return NULL;
    l.l_type = F_WRLCK; l.l_whence = SEEK_SET;
    for (i = 0; i < 100; i++) {
        struct timespec ts = { 0, 50000000 };
        if (fcntl(fd, F_SETLK, &l) == 0) return (void *)(intptr_t)(fd + 1);
        nanosleep(&ts, NULL);
    }
    close(fd);
    return NULL;
#endif
}

void unlock_file(void *lock)
{
    if (!lock) return;
#ifdef _WIN32
    CloseHandle((HANDLE)lock);
#else
    close((int)((intptr_t)lock - 1));
#endif
}
