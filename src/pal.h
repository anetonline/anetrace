/* ANetRACE -- color helpers (from ANetPRISM): shade ramps and a hue wheel, as
 * extended colors (term.h).  Used only while term_256() is on; the 16-color
 * look is drawn exactly as before. */
#ifndef ANR_PAL_H
#define ANR_PAL_H

#include <stdint.h>
#include "term.h"

#define PAL_STEPS 7                 /* a ramp: 0 deepest shadow .. 6 near white */
#define PAL_HUES  24                /* the color wheel, red round to rose */

enum { RAMP_RED, RAMP_BLUE, RAMP_GREEN, RAMP_GOLD, RAMP_VIOLET, RAMP_CYAN, RAMP_GRAY, NRAMPS };
extern const uint8_t PAL_RAMP[NRAMPS][PAL_STEPS];
extern const uint8_t PAL_HUE[PAL_HUES];

const uint8_t *pal_ramp_of(uint8_t dos);   /* the ramp of a DOS color's family */
uint8_t pal_shade(uint8_t dos, int step);   /* one step of it */

/* 24-bit helpers (results are RGB Colors; inputs any Color) */
Color pal_rgb(Color c);                     /* as an RGB Color */
Color pal_mix(Color a, Color b, int t);     /* t 0 (a) .. 256 (b) */
Color pal_light(Color c, int l);            /* l -256 (black) .. 0 (c) .. 256 (white) */
Color pal_hsv(int h, int s, int v);         /* h 0-359, s and v 0-255 */
Color pal_desat(Color c, int sat, int dim); /* keep sat/256 of the color, then scale by dim/256 */
int   pal_wave(unsigned t, int period);     /* a smooth 0..256..0 over period ticks */

#endif
