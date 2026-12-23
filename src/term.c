/* ANetRACE -- terminal layer (from Ashline; colors and terminal replies as
 * in ANetPRISM). See term.h. */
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

TermCaps g_caps;

/* A cell's colors are any Colors.  The front buffer keeps what the terminal
 * really shows as a "look": fg | bg << 32 after fitting the colors to the
 * output depth and folding bright backgrounds (-1 = unknown). */
typedef struct { unsigned char ch; Color fg, bg; } Cell;
typedef struct { unsigned char ch; int64_t key; } Shown;
static Cell  g_back[SCR_H][SCR_W];
static Shown g_front[SCR_H][SCR_W];
static int   g_front_valid = 0;
static int64_t t_attr = -1;            /* what the terminal is set to between frames (-1 = unknown) */
static int   t_x = -1, t_y = -1;
static int   g_ice = 0, g_sync = 0, g_depth = DEPTH_16;

/* Output is collected here and handed to od_disp_emu() in one call per
 * frame.  od_disp_emu() needs a NUL-terminated string, which is safe:
 * scr_putc() never stores a 0 byte. */
static char   g_out[96 * 1024];
static size_t g_outlen = 0;

static void out_send(void)
{
    if (!g_outlen) return;
    g_out[g_outlen] = '\0';
    od_disp_emu(g_out, TRUE);
    g_outlen = 0;
}
static void out_raw(const char *s, size_t n)
{
    if (g_outlen + n + 1 >= sizeof(g_out)) out_send();    /* never expected; flush early */
    memcpy(g_out + g_outlen, s, n);
    g_outlen += n;
}
static void out_str(const char *s) { out_raw(s, strlen(s)); }

/* Control strings: the caller's terminal only.  The local window's ANSI
 * emulator doesn't know APC/OSC/DCS strings and would print them. */
void term_ctl(const char *s)
{
    out_send();                                      /* keep the byte order */
    if (*s) od_disp(s, (INT)strlen(s), FALSE);
}

/* ------------------------------------------------------------------ */
/*  Colors                                                             */
/* ------------------------------------------------------------------ */
void term_set_ice(int on) { if (g_ice != !!on) { g_ice = !!on; scr_invalidate(); } }
void term_set_sync(int on) { g_sync = !!on; }
int scr_ice_ok(void) { return g_ice; }
void term_set_depth(int depth)
{
    if (depth != DEPTH_256 && depth != DEPTH_24BIT) depth = DEPTH_16;
    if (g_depth != depth) { g_depth = depth; scr_invalidate(); }
}
int term_depth(void) { return g_depth; }
int term_256(void) { return g_depth != DEPTH_16; }
int term_24bit(void) { return g_depth == DEPTH_24BIT; }

static const int ANSI_FG[8] = { 30, 34, 32, 36, 31, 35, 33, 37 };
static const int XLV[6] = { 0, 95, 135, 175, 215, 255 };
static const unsigned char VGA_RGB[16][3] = {
    {0,0,0},{0,0,170},{0,170,0},{0,170,170},{170,0,0},{170,0,170},{170,85,0},{170,170,170},
    {85,85,85},{85,85,255},{85,255,85},{85,255,255},{255,85,85},{255,85,255},{255,255,85},{255,255,255} };

void term_rgb_of(Color c, int rgb[3])
{
    if (TC_IS(c)) { rgb[0] = TC_R(c); rgb[1] = TC_G(c); rgb[2] = TC_B(c); }
    else if ((c & 255) < 16) { rgb[0] = VGA_RGB[c & 15][0]; rgb[1] = VGA_RGB[c & 15][1]; rgb[2] = VGA_RGB[c & 15][2]; }
    else if ((c & 255) < 232) { int i = (int)(c & 255) - 16; rgb[0] = XLV[i / 36]; rgb[1] = XLV[i / 6 % 6]; rgb[2] = XLV[i % 6]; }
    else rgb[0] = rgb[1] = rgb[2] = 8 + 10 * ((int)(c & 255) - 232);
}

/* the nearest DOS color to each xterm color, built once */
uint8_t term_dos_of(uint8_t xc)
{
    static uint8_t map[256];
    static int built = 0;
    if (xc < 16) return xc;
    if (!built) {
        int i, k;
        for (i = 16; i < 256; i++) {
            int v[3];
            long best = -1;
            term_rgb_of((Color)i, v);
            for (k = 0; k < 16; k++) {
                long dr = v[0] - VGA_RGB[k][0], dg = v[1] - VGA_RGB[k][1], db = v[2] - VGA_RGB[k][2];
                long d = 3 * dr * dr + 4 * dg * dg + 2 * db * db;
                if (best < 0 || d < best) { best = d; map[i] = (uint8_t)k; }
            }
        }
        built = 1;
    }
    return map[xc];
}

/* RGB to the nearest of the xterm cube (16-231) and gray ramp (232-255) */
uint8_t term_x256_of(Color c)
{
    int v[3], q[3], i, gi, gv;
    long dc = 0, dg = 0;
    if (!TC_IS(c)) return (uint8_t)c;
    v[0] = TC_R(c); v[1] = TC_G(c); v[2] = TC_B(c);
    for (i = 0; i < 3; i++) {
        q[i] = v[i] < 48 ? 0 : v[i] < 115 ? 1 : (v[i] - 35) / 40;
        if (q[i] > 5) q[i] = 5;
        dc += (long)(v[i] - XLV[q[i]]) * (v[i] - XLV[q[i]]);
    }
    gi = ((v[0] + v[1] + v[2]) / 3 - 3) / 10;
    if (gi < 0) gi = 0;
    if (gi > 23) gi = 23;
    gv = 8 + 10 * gi;
    for (i = 0; i < 3; i++) dg += (long)(v[i] - gv) * (v[i] - gv);
    {   /* a color with a clear hue keeps one: dark purples and blues would
         * otherwise fall onto the gray ramp and band a gradient in gray */
        int hi = v[0] > v[1] ? (v[0] > v[2] ? v[0] : v[2]) : (v[1] > v[2] ? v[1] : v[2]);
        int lo = v[0] < v[1] ? (v[0] < v[2] ? v[0] : v[2]) : (v[1] < v[2] ? v[1] : v[2]);
        if (hi - lo > 18 && (q[0] != q[1] || q[1] != q[2])) dg = dc + 1;
    }
    return dg < dc ? (uint8_t)(232 + gi) : (uint8_t)(16 + 36 * q[0] + 6 * q[1] + q[2]);
}

#define KF(k) ((Color)((uint64_t)(k) & 0xFFFFFFFFu))
#define KB(k) ((Color)((uint64_t)(k) >> 32))
static int64_t look(Color fg, Color bg)
{
    if (g_depth != DEPTH_24BIT) { fg = term_x256_of(fg); bg = term_x256_of(bg); }
    if (g_depth == DEPTH_16) {
        fg = term_dos_of((uint8_t)fg); bg = term_dos_of((uint8_t)bg);
        if (!g_ice) bg &= 7;                          /* no bright backgrounds: the dark twin */
    }
    return (int64_t)((uint64_t)fg | ((uint64_t)bg << 32));
}
static int classic(int64_t k) { Color f = KF(k), b = KB(k); return f < 16 && b < 16 && (b < 8 || g_ice); }
static int legacy(int64_t k) { return (int)((KF(k) & 15) | ((KB(k) & 15) << 4)); }

static void sgr_full(int a, char *buf)
{
    int fg = a & 15, bg = (a >> 4) & 15;
    sprintf(buf, "\x1b[0;%s%s%d;%dm", (fg & 8) ? "1;" : "", (bg & 8) ? "5;" : "", ANSI_FG[fg & 7], ANSI_FG[bg & 7] + 10);
}
/* shortest 16-color SGR from attribute `from` (-1 unknown) to `to` */
static void sgr_delta(int from, int to, char *buf)
{
    int ff = from & 15, tf = to & 15, fb = (from >> 4) & 15, tb = (to >> 4) & 15;
    char *p = buf;
    if (from < 0 || ((ff & 8) && !(tf & 8)) || ((fb & 8) && !(tb & 8))) { sgr_full(to, buf); return; }   /* bold/blink off needs reset */
    p += sprintf(p, "\x1b[");
    if (!(ff & 8) && (tf & 8)) p += sprintf(p, "1;");
    if (!(fb & 8) && (tb & 8)) p += sprintf(p, "5;");
    if ((ff & 7) != (tf & 7)) p += sprintf(p, "%d;", ANSI_FG[tf & 7]);
    if ((fb & 7) != (tb & 7)) p += sprintf(p, "%d;", ANSI_FG[tb & 7] + 10);
    if (p == buf + 2) { buf[0] = '\0'; return; }
    p[-1] = 'm';
    *p = '\0';
}
static char *spec_fg(Color f, char *p)
{
    if (f < 16) return p + sprintf(p, "%s%d", (f & 8) ? "1;" : "", ANSI_FG[f & 7]);
    if (TC_IS(f)) return p + sprintf(p, "38;2;%d;%d;%d", TC_R(f), TC_G(f), TC_B(f));
    return p + sprintf(p, "38;5;%u", (unsigned)f);
}
static char *spec_bg(Color b, char *p)
{
    if (b < 8) return p + sprintf(p, "%d", ANSI_FG[b] + 10);
    if (b < 16) return g_ice ? p + sprintf(p, "5;%d", ANSI_FG[b & 7] + 10) : p + sprintf(p, "48;5;%d", ANSI_FG[b & 7] - 30 + 8);
    if (TC_IS(b)) return p + sprintf(p, "48;2;%d;%d;%d", TC_R(b), TC_G(b), TC_B(b));
    return p + sprintf(p, "48;5;%u", (unsigned)b);
}
/* bold (bright DOS fg) and blink (iCE bright bg) would also act on a 38;5 /
 * 38;2 color: change just one side only when neither is on */
static int sgr_flags(int64_t k) { Color f = KF(k), b = KB(k); return (f < 16 && (f & 8)) || (b >= 8 && b < 16 && g_ice); }

static void sgr_to(int64_t from, int64_t to, char *buf)
{
    char *p = buf;
    if (classic(to) && from >= 0 && classic(from)) { sgr_delta(legacy(from), legacy(to), buf); return; }
    if (classic(to)) { sgr_full(legacy(to), buf); return; }
    if (from >= 0 && !sgr_flags(from) && !sgr_flags(to)) {
        p += sprintf(p, "\x1b[");
        if (KF(from) != KF(to)) { p = spec_fg(KF(to), p); *p++ = ';'; }
        if (KB(from) != KB(to)) { p = spec_bg(KB(to), p); *p++ = ';'; }
        if (p == buf + 2) { buf[0] = 0; return; }
        p[-1] = 'm'; *p = 0;
        return;
    }
    p += sprintf(p, "\x1b[0;");
    p = spec_fg(KF(to), p); *p++ = ';';
    p = spec_bg(KB(to), p);
    strcpy(p, "m");
}

/* ------------------------------------------------------------------ */
/*  The cell buffer                                                    */
/* ------------------------------------------------------------------ */
void scr_clear(uint8_t attr)
{
    int x, y;
    for (y = 0; y < SCR_H; y++)
        for (x = 0; x < SCR_W; x++) { g_back[y][x].ch = ' '; g_back[y][x].fg = attr & 15; g_back[y][x].bg = attr >> 4; }
}

void scr_putc2(int x, int y, unsigned char c, Color fg, Color bg)
{
    if (x < 1 || y < 1 || x > SCR_W || y > SCR_H) return;
    if (x == SCR_W && y == SCR_H) return;             /* writing here scrolls the screen */
    if (c < 32 || c == 127 || c == 255) c = ' ';      /* control bytes are never safe to send */
    g_back[y - 1][x - 1].ch = c;
    g_back[y - 1][x - 1].fg = fg;
    g_back[y - 1][x - 1].bg = bg;
}
void scr_putc(int x, int y, unsigned char c, uint8_t attr) { scr_putc2(x, y, c, attr & 15, attr >> 4); }

void scr_put(int x, int y, const char *s, uint8_t attr)
{
    for (; *s; s++, x++) scr_putc(x, y, (unsigned char)*s, attr);
}
void scr_put2(int x, int y, const char *s, Color fg, Color bg)
{
    for (; *s; s++, x++) scr_putc2(x, y, (unsigned char)*s, fg, bg);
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
    Cell *c;
    if (x < 1 || y < 1 || x > SCR_W || y > SCR_H) return 7;
    c = &g_back[y - 1][x - 1];
    return (uint8_t)(term_dos_of(term_x256_of(c->fg)) | (term_dos_of(term_x256_of(c->bg)) << 4));
}

void scr_invalidate(void) { g_front_valid = 0; t_attr = -1; t_x = t_y = -1; }

void scr_flush(void)
{
    int x, y, cx = t_x, cy = t_y;
    int64_t cur = t_attr;
    char esc[80];
    size_t start;
    if (g_sync) out_str("\x1b[?2026h");              /* the frame appears all at once */
    start = g_outlen;
    if (!g_front_valid) {
        out_str("\x1b[0m\x1b[2J\x1b[H");
        cur = 7; cx = 0; cy = 0;
        for (y = 0; y < SCR_H; y++) for (x = 0; x < SCR_W; x++) { g_front[y][x].ch = ' '; g_front[y][x].key = -1; }
        g_front_valid = 1;
    }
    for (y = 0; y < SCR_H; y++) {
        for (x = 0; x < SCR_W; x++) {
            Cell b = g_back[y][x];
            int64_t bs = look(b.fg, b.bg);
            unsigned char ch = b.ch;
            if (x == SCR_W - 1 && y == SCR_H - 1) continue;
            if (ch == g_front[y][x].ch && bs == g_front[y][x].key) continue;
            /* re-sending a short run of unchanged cells beats a cursor jump,
             * as long as they need no color change */
            if (cy == y && cx < x && x - cx <= 4) {
                int k, ok = 1;
                for (k = cx; k < x; k++) {
                    int64_t ck = look(g_back[y][k].fg, g_back[y][k].bg);
                    if (ck != cur && !(g_back[y][k].ch == ' ' && cur >= 0 && KB(ck) == KB(cur))) { ok = 0; break; }
                }
                if (ok) { for (k = cx; k < x; k++) out_raw((const char *)&g_back[y][k].ch, 1); cx = x; }
            }
            if (cy == y && cx < x) { sprintf(esc, x - cx == 1 ? "\x1b[C" : "\x1b[%dC", x - cx); out_str(esc); }
            else if (cy != y || cx != x) { sprintf(esc, "\x1b[%d;%dH", y + 1, x + 1); out_str(esc); }
            if (bs != cur) {
                /* the same look without a color change when possible: a half
                 * block flipped (upper in fg/bg == lower in bg/fg), or a blank
                 * / full block that only needs the matching color */
                int64_t sw = (int64_t)((uint64_t)KB(bs) | ((uint64_t)KF(bs) << 32));
                if ((ch == 0xDF || ch == 0xDC) && cur >= 0 && sw == cur && (classic(sw) ? (KB(sw) < 8 || g_ice) : 1)) ch = ch == 0xDF ? 0xDC : 0xDF;
                else if (ch == ' ' && cur >= 0 && KB(bs) == KB(cur)) ;
                else if (ch == 0xDB && cur >= 0 && KF(bs) == KF(cur)) ;
                else { sgr_to(cur, bs, esc); out_str(esc); cur = bs; }
            }
            out_raw((const char *)&ch, 1);
            g_front[y][x].ch = b.ch;                 /* the logical cell, even if drawn flipped */
            g_front[y][x].key = bs;
            cx = x + 1; cy = y;
            if (cx >= SCR_W) { cx = -1; cy = -1; }
        }
    }
    t_attr = cur; t_x = cx; t_y = cy;
    if (g_sync) {
        if (g_outlen == start) g_outlen = start - 8;  /* nothing changed: drop the empty BSU */
        else out_str("\x1b[?2026l");
    }
    out_send();
}

/* ------------------------------------------------------------------ */
/*  Input                                                              */
/* ------------------------------------------------------------------ */
/* Input is read with GETIN_RAW and escape sequences are decoded here.
 * OpenDoors' own translation appends every byte that arrives soon after an
 * ESC to a small buffer with no bounds check, so an ESC followed by a burst
 * of keys -- easy in an action game -- writes past it.  Raw mode never
 * touches that buffer.  Terminal replies (Device Attributes, the CTerm
 * feature list, version strings, cell size) are decoded into g_caps here
 * and never come back as keys. */
#define SEQ_BYTE_MS 120          /* a sequence's bytes arrive as one burst */
#define ESC_NEXT_MS 150          /* ...but a relaying BBS can split ESC from the rest */

static int g_pend[64];
static int g_npend = 0;

/* next byte, pushed-back first; -1 timeout; local extended keys come back
 * as 0x1000 | scan code */
static int rd(int wait_ms)
{
    tODInputEvent ev;
    if (g_npend) {
        int c = g_pend[0];
        memmove(g_pend, g_pend + 1, (size_t)(--g_npend) * sizeof g_pend[0]);
        return c;
    }
    if (!od_get_input(&ev, (tODMilliSec)(wait_ms < 0 ? 0 : wait_ms), GETIN_RAW)) return -1;
    if (ev.EventType == EVENT_EXTENDED_KEY) return 0x1000 | (unsigned char)ev.chKeyPress;
    return (unsigned char)ev.chKeyPress;
}
static void unrd(int c)
{
    if (g_npend >= (int)(sizeof g_pend / sizeof g_pend[0])) return;
    memmove(g_pend + 1, g_pend, (size_t)g_npend * sizeof g_pend[0]);
    g_pend[0] = c;
    g_npend++;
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

static void da_reply(int priv, const long *v, int nv, int final)
{
    int i;
    if (final == 'c' && priv == '=' && nv >= 5 && v[0] == 67 && v[1] == 84 && v[2] == 101 && v[3] == 114 && v[4] == 109) {
        g_caps.answered = g_caps.cterm = 1;            /* "CTerm" */
        g_caps.rev_major = nv > 5 ? (int)v[5] : 0;
        g_caps.rev_minor = nv > 6 ? (int)v[6] : 0;
    } else if (final == 'c' && priv == '?') {
        g_caps.answered = 1;
    } else if (final == 'c' && priv == '>') {
        g_caps.da2 = 1; g_caps.da2_kind = (int)v[0]; g_caps.da2_ver = nv > 1 ? (int)v[1] : 0;
    } else if (final == 'c' && priv == '<' && nv >= 1 && v[0] == 0) {
        g_caps.ctda = 1;
        for (i = 1; i < nv; i++) {
            if (v[i] == 2) g_caps.ice_ok = 1;
            if (v[i] == 3) g_caps.pal = 1;
            if (v[i] == 4) g_caps.pixels = 1;
            if (v[i] == 6) g_caps.ext_pal = 1;
        }
    }
}

/* after an ESC: a key, or KEY_NONE for a sequence that was consumed */
static int escape_sequence(void)
{
    int c, n = 0, nv = 0, priv = 0, interm = 0;
    long v[12];
    memset(v, 0, sizeof v);
    c = rd(ESC_NEXT_MS);
    if (c < 0) return KEY_ESC;                         /* a real Esc keypress */
    if (c & 0x1000) { unrd(c); return KEY_ESC; }
    if (c == '_' || c == ']' || c == 'P' || c == '^' || c == 'X') {
        /* APC / OSC / DCS / PM / SOS: read to ST (ESC \) or BEL.  Two name
         * the terminal (APC SyncTERM:VER;<v> and XTVERSION's DCS >|<name>) */
        int prev = 0, k, kind = c, len = 0;
        char s[96];
        for (k = 0; k < 65536; k++) {
            c = rd(SEQ_BYTE_MS);
            if (c < 0 || (c & 0x1000)) break;
            if (c == 7 || (prev == 27 && c == '\\')) break;
            if (c != 27 && len < (int)sizeof s - 1) s[len++] = (char)c;
            prev = c;
        }
        s[len] = 0;
        {
            const char *name = kind == '_' && !strncmp(s, "SyncTERM:VER;", 13) ? s + 13
                             : kind == 'P' && !strncmp(s, ">|", 2) ? s + 2 : NULL;
            if (name) {
                int i, o = 0;
                for (i = 0; name[i] && o < (int)sizeof g_caps.ident - 1; i++)
                    if (name[i] >= 32 && name[i] < 127) g_caps.ident[o++] = name[i];
                g_caps.ident[o] = 0;
            }
        }
        return KEY_NONE;
    }
    if (c != '[' && c != 'O') { unrd(c); return KEY_ESC; }   /* Esc, then some other key */
    if (c == 'O') {                                    /* SS3: ESC O x */
        c = rd(SEQ_BYTE_MS);
        switch (c) {
            case 'A': return KEY_UP;   case 'B': return KEY_DOWN;
            case 'C': return KEY_RIGHT; case 'D': return KEY_LEFT;
        }
        if (c >= 0 && (c & 0x1000)) unrd(c);
        return KEY_NONE;
    }
    for (;;) {                                         /* CSI: parameters, then one final byte */
        c = rd(SEQ_BYTE_MS);
        if (c < 0) return KEY_NONE;
        if (c & 0x1000) { unrd(c); return KEY_NONE; }
        if (++n > 40) {                                /* runaway: read to its final byte, drop it */
            int k;
            for (k = 0; k < 256 && !(c >= 0x40 && c <= 0x7E); k++) { c = rd(SEQ_BYTE_MS); if (c < 0 || (c & 0x1000)) break; }
            return KEY_NONE;
        }
        if (c >= '0' && c <= '9') { if (v[nv] < 1000000) v[nv] = v[nv] * 10 + (c - '0'); continue; }
        if (c == ';' || c == ':') { if (nv < 11) nv++; continue; }
        if (c >= 0x3C && c <= 0x3F && n == 1) { priv = c; continue; }
        if (c >= 0x20 && c <= 0x2F) { interm = c; continue; }
        break;
    }
    nv++;
    if (n == 1 && c == 'M') { rd(SEQ_BYTE_MS); rd(SEQ_BYTE_MS); rd(SEQ_BYTE_MS); return KEY_NONE; }   /* X10 mouse */
    if (priv && (c == 'c' || c == 'n')) { da_reply(priv, v, nv, c); return KEY_NONE; }
    if (!priv && !interm && c == 't' && nv >= 3 && v[0] == 6) { g_caps.cell_h = (int)v[1]; g_caps.cell_w = (int)v[2]; return KEY_NONE; }
    if (priv || interm) return KEY_NONE;
    switch (c) {
        case 'A': return KEY_UP;
        case 'B': return KEY_DOWN;
        case 'C': return KEY_RIGHT;
        case 'D': return KEY_LEFT;
    }
    return KEY_NONE;                                   /* F-keys, Home, mouse reports... ignored */
}

int term_key(int wait_ms)
{
    uint64_t end = term_now() + (uint64_t)(wait_ms < 0 ? 0 : wait_ms);
    for (;;) {
        int c, left = (int)((int64_t)(end - term_now()));
        c = rd(left > 0 ? left : 0);
        if (c < 0) return KEY_NONE;
        if (c & 0x1000) { int k = ext_key(c & 0xFF); if (k) return k; continue; }
        if (c == 27) { int k = escape_sequence(); if (k) return k; if (left <= 0) return KEY_NONE; continue; }
        if (c == 0 || c == 0xE0) {                     /* DOORWAY / PC scan code pair */
            int sc = rd(40);
            return sc < 0 ? KEY_NONE : ext_key(sc & 0xFF);
        }
        if (c == '\r') {                               /* swallow the NUL / LF of CR NUL, CR LF */
            int n2 = rd(0);
            if (n2 >= 0 && n2 != 0 && n2 != '\n') unrd(n2);
            return KEY_ENTER;
        }
        if (c == '\n') return KEY_NONE;                /* the LF of a CR LF Enter */
        if (c == 8 || c == 127) return KEY_BKSP;
        if (c < 32 || c > 126) return KEY_NONE;
        if (c >= 'a' && c <= 'z') c -= 32;
        return c;
    }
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
