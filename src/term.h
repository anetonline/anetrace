/* ANetRACE -- terminal layer (from Ashline): an 80x24 cell buffer that sends only
 * what changed since the last frame, keyboard input, and timing.
 * All output goes through od_disp_emu() so the local OpenDoors window
 * shows exactly what the caller sees. */
#ifndef ANR_TERM_H
#define ANR_TERM_H

#include <stdint.h>

#define SCR_W 80
#define SCR_H 24

/* DOS color numbers (0-15). Attribute = fg | (bg << 4), bg 0-7. */
enum { BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, GRAY,
       DGRAY, LBLUE, LGREEN, LCYAN, LRED, LMAGENTA, YELLOW, WHITE };
#define ATTR(fg, bg) ((uint8_t)((fg) | ((bg) << 4)))

/* Keys returned by term_key(). Printable keys come back upper-cased. */
enum { KEY_NONE = 0, KEY_UP = 256, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_ENTER, KEY_ESC, KEY_BKSP };

void     term_init(void);
void     term_shutdown(void);

void     scr_clear(uint8_t attr);
void     scr_put(int x, int y, const char *s, uint8_t attr);      /* 1-based; CP437 bytes */
void     scr_putc(int x, int y, unsigned char c, uint8_t attr);
void     scr_center(int y, const char *s, uint8_t attr);
void     scr_fill(int x, int y, int w, int h, unsigned char c, uint8_t attr);
void     scr_box(int x, int y, int w, int h, uint8_t attr, const char *title);
void     scr_printf(int x, int y, uint8_t attr, const char *fmt, ...);
uint8_t  scr_attr(int x, int y);     /* attribute currently in the back buffer */
void     scr_flush(void);
void     scr_invalidate(void);         /* next flush repaints everything */

int      term_key(int wait_ms);        /* KEY_NONE on timeout */
int      term_dir(int k);              /* arrow keys -> KEY_UP.., anything else 0 */
uint64_t term_now(void);               /* milliseconds, monotonic */
void     term_sleep(int ms);
int      term_online(void);

#endif
