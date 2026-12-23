/* ANetRACE -- what the caller's terminal can do, and the player's color
 * setting.  Queries are sent only to terminals that answer the first one:
 *
 *   any terminal answering Device Attributes   asked its name (XTVERSION)
 *                                              and Secondary DA
 *   SyncTERM (CTerm)                           feature list, version, cell
 *                                              size; bright backgrounds on
 *
 * A plain ANSI terminal that answers nothing is sent nothing else. */
#ifndef ANR_CAPS_H
#define ANR_CAPS_H

enum { COLOR_AUTO, COLOR_16, COLOR_256, COLOR_24BIT, NCOLOR_PREFS };

void caps_detect(void);          /* after term_init */
void caps_start(void);           /* switch on what's there (bright backgrounds, sync) */
void caps_stop(void);            /* put the caller's terminal back */
int  caps_can_256(void);
int  caps_can_24bit(void);
void caps_set_color(int pref);   /* COLOR_*: the output depth */
const char *caps_describe(void); /* one line for the Options screen */
const char *caps_color_name(int pref);
int  caps_next_color(void);      /* V: 16 -> 256 -> 24-bit -> 16, as a COLOR_* */

#endif
