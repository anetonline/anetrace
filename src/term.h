/* ANetRACE -- terminal layer (from Ashline, and ANetPRISM's color work): an
 * 80x24 cell buffer that sends only what changed since the last frame,
 * keyboard input, terminal replies, and timing.
 * Screen output goes through od_disp_emu() so the local OpenDoors window
 * shows what the caller sees; control strings for the caller's terminal
 * alone (queries, modes) go through term_ctl(). */
#ifndef ANR_TERM_H
#define ANR_TERM_H

#include <stdint.h>
#include <stddef.h>

#define SCR_W 80
#define SCR_H 24

/* DOS color numbers (0-15). Attribute = fg | (bg << 4).  bg 8-15 shows only
 * when the terminal has bright backgrounds (term_set_ice); otherwise its
 * dark twin. */
enum { BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, GRAY,
       DGRAY, LBLUE, LGREEN, LCYAN, LRED, LMAGENTA, YELLOW, WHITE };
#define ATTR(fg, bg) ((uint8_t)((fg) | ((bg) << 4)))

/* More colors.  A Color is a DOS color (0-15), an xterm 256-color index
 * (16-254; 255 stays free for "transparent"), or, with bit 24 set, RGB.
 * Cells and pixels may always hold any of them: in 256-color output RGB
 * is shown as the nearest xterm color, and in 16-color output everything
 * as the nearest DOS color. */
typedef uint32_t Color;
#define XC(r, g, b) ((uint8_t)(16 + 36 * (r) + 6 * (g) + (b)))   /* r, g, b: 0-5 */
#define XGRAY(n)    ((uint8_t)(232 + (n)))                       /* n: 0 (near black) - 22 */
#define TC(r, g, b) ((Color)(0x1000000u | ((uint32_t)((r) & 255) << 16) | ((uint32_t)((g) & 255) << 8) | (uint32_t)((b) & 255)))
#define TC_IS(c)    (((c) & 0x1000000u) != 0)
#define TC_R(c)     ((int)(((c) >> 16) & 255))
#define TC_G(c)     ((int)(((c) >> 8) & 255))
#define TC_B(c)     ((int)((c) & 255))

enum { DEPTH_16 = 16, DEPTH_256 = 256, DEPTH_24BIT = 24 };
void     term_set_depth(int depth);    /* DEPTH_*: what SGR the terminal gets */
int      term_depth(void);
int      term_256(void);               /* 256 colors or more */
int      term_24bit(void);
void     term_set_ice(int on);         /* bright backgrounds available */
int      scr_ice_ok(void);
void     term_set_sync(int on);        /* wrap frames in synchronized updates */
uint8_t  term_dos_of(uint8_t xc);      /* the nearest DOS color */
uint8_t  term_x256_of(Color c);        /* the nearest 0-255 color */
void     term_rgb_of(Color c, int rgb[3]);

/* Keys returned by term_key(). Printable keys come back upper-cased. */
enum { KEY_NONE = 0, KEY_UP = 256, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_ENTER, KEY_ESC, KEY_BKSP };

/* What the caller's terminal said about itself (see caps.c). */
typedef struct {
    int answered;                      /* replied to Device Attributes at all */
    int cterm, rev_major, rev_minor;   /* SyncTERM (CTerm) and its revision */
    int ctda, ice_ok, pal, pixels, ext_pal;   /* CTerm feature list */
    int da2, da2_kind, da2_ver;        /* answered Secondary DA: a modern terminal */
    char ident[48];                    /* SyncTERM:VER, or XTVERSION */
    int cell_w, cell_h;                /* one character cell in pixels (CSI 16 t) */
    int jxl;                           /* SyncTERM decodes JPEG XL (Q;JXL): 1 yes */
    char cache[512];                   /* the last SyncTERM:C;L listing (names, one per line) */
    int cache_replies;
    int midi;                          /* Q;midi: 1 this session can play MIDI */
    int pads;                          /* it can report gamepads (pad.h) */
    int audio_chan, audio_state, audio_events;   /* the last audio channel report, and a count */
} TermCaps;
extern TermCaps g_caps;

void     term_init(void);
void     term_shutdown(void);
void     term_ctl(const char *s);      /* to the caller's terminal only */

void     scr_clear(uint8_t attr);
void     scr_put(int x, int y, const char *s, uint8_t attr);      /* 1-based; CP437 bytes */
void     scr_putc(int x, int y, unsigned char c, uint8_t attr);
void     scr_putc2(int x, int y, unsigned char c, Color fg, Color bg);
void     scr_put2(int x, int y, const char *s, Color fg, Color bg);
void     scr_center(int y, const char *s, uint8_t attr);
void     scr_fill(int x, int y, int w, int h, unsigned char c, uint8_t attr);
void     scr_box(int x, int y, int w, int h, uint8_t attr, const char *title);
void     scr_printf(int x, int y, uint8_t attr, const char *fmt, ...);
uint8_t  scr_attr(int x, int y);     /* attribute currently in the back buffer (as DOS colors) */
void     scr_flush(void);
void     scr_invalidate(void);         /* next flush repaints everything */

/* Pixel sprites (SyncTERM HD): rectangles of the sprite sheet in SyncTERM's
 * image buffer 1, pasted over the text.  Register them after the text under
 * them is drawn (scr_clear() and term_blit_clear() start a new list);
 * scr_flush() sends the cells under any sprite that has to be pasted again,
 * then pastes, so a sprite always lands on fresh text and its soft edges
 * blend once.  A cell drawn over after its sprite was registered (a dialog)
 * is left to the text.  dx, dy: screen pixels of the top left; zoom: whole
 * times; flip: mirrored left to right. */
void     term_set_blit(int on);
int      term_blit_on(void);
void     term_blit_clear(void);
void     scr_blit(int dx, int dy, int sx, int sy, int sw, int sh, int zoom, int flip);

int      term_key(int wait_ms);        /* KEY_NONE on timeout */
int      term_dir(int k);              /* arrow keys -> KEY_UP.., anything else 0 */
uint64_t term_now(void);               /* milliseconds, monotonic */
void     term_sleep(int ms);
int      term_online(void);
void     term_drain(int max_ms, int want_audio);   /* on exit: swallow late terminal reports */

#endif
