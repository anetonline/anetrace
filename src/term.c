/* ANetRACE -- terminal layer (from Ashline). See term.h. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif
#include "OpenDoor.h"
#include "term.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct { unsigned char ch; uint8_t at; } Cell;
static Cell g_back[SCR_H][SCR_W], g_front[SCR_H][SCR_W];
static int  g_front_valid = 0;
/* what the terminal is currently set to, kept across frames (-1 = unknown) */
static int  t_attr = -1, t_x = -1, t_y = -1;

/* Output is collected here and handed to od_disp_emu() in one call per
 * frame.  od_disp_emu() needs a NUL-terminated string, which is safe:
 * scr_putc() never stores a 0 byte. */
static char   g_out[64 * 1024];
static size_t g_outlen = 0;

static void out_raw(const char *s, size_t n)
{
    if (g_outlen + n + 1 >= sizeof(g_out)) {          /* never expected; flush early */
        g_out[g_outlen] = '\0';
        od_disp_emu(g_out, TRUE);
        g_outlen = 0;
    }
    memcpy(g_out + g_outlen, s, n);
    g_outlen += n;
}
static void out_str(const char *s) { out_raw(s, strlen(s)); }
static void out_send(void)
{
    if (!g_outlen) return;
    g_out[g_outlen] = '\0';
    od_disp_emu(g_out, TRUE);
    g_outlen = 0;
}

static const int ANSI_FG[8] = { 30, 34, 32, 36, 31, 35, 33, 37 };

static void sgr_full(uint8_t a, char *buf)
{
    int fg = a & 15, bg = (a >> 4) & 7;
    sprintf(buf, "\x1b[0;%s%d;%dm", (fg & 8) ? "1;" : "", ANSI_FG[fg & 7], ANSI_FG[bg] + 10);
}

/* Shortest SGR that turns attribute `from` into `to`. */
static void sgr_delta(int from, uint8_t to, char *buf)
{
    int ff = from & 15, tf = to & 15, fb = (from >> 4) & 7, tb = (to >> 4) & 7;
    char *p = buf;
    if (from < 0 || ((ff & 8) && !(tf & 8))) { sgr_full(to, buf); return; }   /* bold off needs reset */
    p += sprintf(p, "\x1b[");
    if (!(ff & 8) && (tf & 8)) p += sprintf(p, "1;");
    if ((ff & 7) != (tf & 7)) p += sprintf(p, "%d;", ANSI_FG[tf & 7]);
    if (fb != tb) p += sprintf(p, "%d;", ANSI_FG[tb] + 10);
    if (p == buf + 2) { buf[0] = '\0'; return; }
    p[-1] = 'm';
    *p = '\0';
}

void scr_clear(uint8_t attr)
{
    int x, y;
    for (y = 0; y < SCR_H; y++)
        for (x = 0; x < SCR_W; x++) { g_back[y][x].ch = ' '; g_back[y][x].at = attr; }
}

void scr_putc(int x, int y, unsigned char c, uint8_t attr)
{
    if (x < 1 || y < 1 || x > SCR_W || y > SCR_H) return;
    if (x == SCR_W && y == SCR_H) return;             /* writing here scrolls the screen */
    if (c < 32 || c == 127 || c == 255) c = ' ';      /* control bytes are never safe to send */
    g_back[y - 1][x - 1].ch = c;
    g_back[y - 1][x - 1].at = attr;
}

void scr_put(int x, int y, const char *s, uint8_t attr)
{
    for (; *s; s++, x++) scr_putc(x, y, (unsigned char)*s, attr);
}

void scr_center(int y, const char *s, uint8_t attr)
{
    scr_put((SCR_W - (int)strlen(s)) / 2 + 1, y, s, attr);
}

void scr_fill(int x, int y, int w, int h, unsigned char c, uint8_t attr)
{
    int i, j;
    for (j = 0; j < h; j++) for (i = 0; i < w; i++) scr_putc(x + i, y + j, c, attr);
}

void scr_box(int x, int y, int w, int h, uint8_t attr, const char *title)
{
    int i;
    scr_putc(x, y, 0xDA, attr); scr_putc(x + w - 1, y, 0xBF, attr);
    scr_putc(x, y + h - 1, 0xC0, attr); scr_putc(x + w - 1, y + h - 1, 0xD9, attr);
    for (i = 1; i < w - 1; i++) { scr_putc(x + i, y, 0xC4, attr); scr_putc(x + i, y + h - 1, 0xC4, attr); }
    for (i = 1; i < h - 1; i++) { scr_putc(x, y + i, 0xB3, attr); scr_putc(x + w - 1, y + i, 0xB3, attr); }
    if (title && *title) { char t[80]; snprintf(t, sizeof t, " %s ", title); scr_put(x + 2, y, t, attr); }
}

void scr_printf(int x, int y, uint8_t attr, const char *fmt, ...)
{
    char buf[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    scr_put(x, y, buf, attr);
}

uint8_t scr_attr(int x, int y)
{
    if (x < 1 || y < 1 || x > SCR_W || y > SCR_H) return 7;
    return g_back[y - 1][x - 1].at;
}

void scr_invalidate(void) { g_front_valid = 0; t_attr = -1; t_x = t_y = -1; }

void scr_flush(void)
{
    int x, y, cx = t_x, cy = t_y, cur = t_attr;
    char esc[48];
    if (!g_front_valid) {
        out_str("\x1b[0m\x1b[2J\x1b[H");
        cur = 7; cx = 0; cy = 0;
        for (y = 0; y < SCR_H; y++) for (x = 0; x < SCR_W; x++) { g_front[y][x].ch = ' '; g_front[y][x].at = 7; }
        /* make every non-blank cell differ so it gets drawn */
        for (y = 0; y < SCR_H; y++) for (x = 0; x < SCR_W; x++) g_front[y][x].at = 0xFF;
        g_front_valid = 1;
    }
    for (y = 0; y < SCR_H; y++) {
        for (x = 0; x < SCR_W; x++) {
            Cell b = g_back[y][x], f = g_front[y][x];
            if (x == SCR_W - 1 && y == SCR_H - 1) continue;
            if (b.ch == f.ch && b.at == f.at) continue;
            /* re-sending a short run of unchanged cells beats a cursor jump,
             * as long as they don't need a color change */
            if (cy == y && cx < x && x - cx <= 4) {
                int k, ok = 1;
                for (k = cx; k < x; k++) {
                    Cell c = g_back[y][k];
                    if (c.at != cur && !(c.ch == ' ' && (c.at >> 4) == ((cur >> 4) & 7))) { ok = 0; break; }
                }
                if (ok) { for (k = cx; k < x; k++) out_raw((const char *)&g_back[y][k].ch, 1); cx = x; }
            }
            if (cy == y && cx < x) { sprintf(esc, x - cx == 1 ? "\x1b[C" : "\x1b[%dC", x - cx); out_str(esc); }
            else if (cy != y || cx != x) { sprintf(esc, "\x1b[%d;%dH", y + 1, x + 1); out_str(esc); }
            if (b.at != cur) {
                /* draw the same look without a color change when possible:
                 * a half block flipped (upper in fg/bg == lower in bg/fg), or
                 * a blank / full block that only needs the matching color */
                uint8_t sw = (uint8_t)(((b.at & 0x0F) << 4) | (b.at >> 4));
                if ((b.ch == 0xDF || b.ch == 0xDC) && (b.at & 0x0F) < 8 && sw == cur) b.ch = b.ch == 0xDF ? 0xDC : 0xDF;
                else if (b.ch == ' ' && (b.at >> 4) == (cur >> 4)) ;
                else if (b.ch == 0xDB && (b.at & 0x0F) == (cur & 0x0F)) ;
                else { sgr_delta(cur, b.at, esc); out_str(esc); cur = b.at; }
            }
            out_raw((const char *)&b.ch, 1);
            g_front[y][x] = g_back[y][x];       /* the logical cell, even if drawn flipped */
            cx = x + 1; cy = y;
            if (cx >= SCR_W) { cx = -1; cy = -1; }
        }
    }
    t_attr = cur; t_x = cx; t_y = cy;
    out_send();
}

/* ------------------------------------------------------------------ */
/*  Input                                                              */
/* ------------------------------------------------------------------ */
/* Input is read with GETIN_RAW and escape sequences are decoded here.
 * OpenDoors' own translation (od_get_input without GETIN_RAW) appends every
 * byte that arrives within 250 ms of an ESC to a 10-byte static buffer with
 * no bounds check, so an ESC followed by a burst of keys -- easy to do in an
 * action game -- writes past it.  Raw mode never touches that buffer. */
static int g_pushback = -1;

static int raw_byte(int wait_ms, int *local_ext)
{
    tODInputEvent ev;
    *local_ext = 0;
    if (g_pushback >= 0) { int c = g_pushback; g_pushback = -1; return c; }
    if (!od_get_input(&ev, (tODMilliSec)(wait_ms < 0 ? 0 : wait_ms), GETIN_RAW)) return -1;
    if (ev.EventType == EVENT_EXTENDED_KEY) *local_ext = 1;     /* sysop keyboard: already decoded */
    return (unsigned char)ev.chKeyPress;
}

static int ext_key(int scan)
{
    switch (scan) {
        case OD_KEY_UP: return KEY_UP;
        case OD_KEY_DOWN: return KEY_DOWN;
        case OD_KEY_LEFT: return KEY_LEFT;
        case OD_KEY_RIGHT: return KEY_RIGHT;
    }
    return KEY_NONE;
}

static int escape_sequence(void)
{
    int ext, c = raw_byte(40, &ext), n, final = -1;
    if (c < 0) return KEY_ESC;                         /* a real Esc keypress */
    if (ext || (c != '[' && c != 'O')) {               /* Esc then some other key */
        if (!ext) g_pushback = c;
        return KEY_ESC;
    }
    /* CSI / SS3: parameter bytes, then one final byte.  Never read more
     * than a short sequence's worth. */
    for (n = 0; n < 8; n++) {
        c = raw_byte(40, &ext);
        if (c < 0 || ext) return KEY_NONE;
        if (c >= 0x40 && c <= 0x7E) { final = c; break; }
        if (!((c >= '0' && c <= '9') || c == ';')) return KEY_NONE;
    }
    switch (final) {
        case 'A': return KEY_UP;
        case 'B': return KEY_DOWN;
        case 'C': return KEY_RIGHT;
        case 'D': return KEY_LEFT;
    }
    return KEY_NONE;                                   /* F-keys, Home, mouse reports... ignored */
}

int term_key(int wait_ms)
{
    int ext, c = raw_byte(wait_ms, &ext);
    if (c < 0) return KEY_NONE;
    if (ext) return ext_key(c);
    if (c == 27) return escape_sequence();
    if (c == 0 || c == 0xE0) {                         /* DOORWAY / PC scan code pair */
        int ext2, sc = raw_byte(40, &ext2);
        return sc < 0 ? KEY_NONE : ext_key(sc);
    }
    if (c == '\r') {                                   /* swallow the NUL / LF of CR NUL, CR LF */
        int ext2, n2 = raw_byte(0, &ext2);
        if (n2 >= 0 && (ext2 || (n2 != 0 && n2 != '\n'))) g_pushback = ext2 ? -1 : n2;
        return KEY_ENTER;
    }
    if (c == '\n') return KEY_NONE;                    /* the LF of a CR LF Enter */
    if (c == 8 || c == 127) return KEY_BKSP;
    if (c < 32 || c > 126) return KEY_NONE;
    if (c >= 'a' && c <= 'z') c -= 32;
    return c;
}

int term_dir(int k)
{
    switch (k) {
        /* arrow keys only: letters and digits are menu hotkeys ([A]wards,
         * [D]aily, [1] Grand Prix...), so they must never move a selection */
        case KEY_UP: case KEY_DOWN: case KEY_LEFT: case KEY_RIGHT: return k;
    }
    return 0;
}

uint64_t term_now(void)
{
#ifdef _WIN32
    return (uint64_t)GetTickCount64();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)(ts.tv_nsec / 1000000);
#endif
}

void term_sleep(int ms) { if (ms > 0) od_sleep((tODMilliSec)ms); }

/* od_carrier() is meaningless in local mode (it reports FALSE there). */
int term_online(void) { return od_control.baud == 0 || od_carrier(); }

void term_init(void)
{
    out_str("\x1b[0m\x1b[?25l\x1b[2J\x1b[H");
    out_send();
    scr_clear(7);
    scr_invalidate();
}

void term_shutdown(void)
{
    out_str("\x1b[0m\x1b[2J\x1b[H\x1b[?25h");
    out_send();
    scr_invalidate();
}
