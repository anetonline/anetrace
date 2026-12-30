/* Gamepads and joysticks, as SyncTERM reports them to the door (docs/cterm.adoc,
 * "CSI = 6 h").  A terminal without them never sends any, and every function
 * here then says "nothing pressed".  The same file in ANetFLIGHT, ANetRACE and ANetPRISM. */
#ifndef PAD_H
#define PAD_H

/* what the buttons mean to term_key() just now */
enum { PAD_MENU,      /* A: Enter, B: Esc, the pad and the stick: arrows */
       PAD_PLAY,      /* the game's own table (pad_play_keys), PAD_UP.. there for the stick too; or pad_x() */
       PAD_ASK };     /* a Y/N question - A: Y, B: N */

enum { PAD_A = 304, PAD_B = 305, PAD_Y = 307, PAD_X = 308, PAD_LB = 310, PAD_RB = 311, PAD_LT = 312, PAD_RT = 313,
       PAD_SELECT = 314, PAD_START = 315, PAD_L3 = 317, PAD_R3 = 318,
       PAD_UP = 544, PAD_DOWN = 545, PAD_LEFT = 546, PAD_RIGHT = 547 };

typedef struct { int button, key; } PadKey;

void  pad_start(void);                 /* ask for reports, if the terminal has them (after caps_detect) */
void  pad_stop(void);                  /* before the door ends: none may reach the BBS */
int   pad_present(void);               /* one is plugged in, and it was used more recently than the keyboard:
                                        * screens name its buttons.  One that just lies there changes nothing. */
int   pad_mode(int mode);              /* returns the mode before */
void  pad_play_keys(const PadKey *t);  /* PAD_PLAY's buttons, ended by { 0, 0 } */

float pad_x(void);                     /* the left stick, or the pad: -1 left .. 1 right; 0 in the middle */
float pad_y(void);                     /* -1 up (pushed away) .. 1 down (pulled back) */
float pad_left(void);                  /* the triggers, 0 .. 1 */
float pad_right(void);
int   pad_busy(void);                  /* something is held or off center */

/* for term.c */
void  pad_report(const long *v, int nv);   /* a CSI = ... J report's numbers */
int   pad_key(void);                       /* the next press, as a key; 0 = none */
void  pad_keyboard(void);                  /* a key or a click: screens name the keys again */
int   pad_letter(int key);                 /* a click on a button's name in the footer, as that button's key */
extern int g_pad_quiet;                    /* the terminal has said reports are off */
#endif
