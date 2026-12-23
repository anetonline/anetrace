/* ANetRACE -- color helpers (from ANetPRISM).  See pal.h. */
#include "pal.h"
#include "term.h"

const uint8_t PAL_RAMP[NRAMPS][PAL_STEPS] = {
    {  52,  88, 124, 160, 196, 203, 224 },   /* ruby */
    {  17,  19,  20,  27,  33,  75, 153 },   /* sapphire */
    {  22,  28,  34,  40,  46,  84, 157 },   /* emerald */
    {  94, 136, 178, 220, 226, 228, 230 },   /* topaz */
    {  53,  91, 128, 165, 171, 177, 219 },   /* amethyst */
    {  23,  30,  37,  44,  51, 123, 195 },   /* diamond */
    { 234, 237, 240, 243, 246, 250, 254 },   /* gloom, glass */
};

const uint8_t PAL_HUE[PAL_HUES] = {
    196, 202, 208, 214, 220, 226, 190, 154, 118,  82,  46,  48,
     50,  51,  45,  39,  33,  27,  21,  57,  93, 129, 165, 201,
};

const uint8_t *pal_ramp_of(uint8_t dos)
{
    switch (dos & 7) {
        case RED:     return PAL_RAMP[RAMP_RED];
        case BLUE:    return PAL_RAMP[RAMP_BLUE];
        case GREEN:   return PAL_RAMP[RAMP_GREEN];
        case BROWN:   return PAL_RAMP[RAMP_GOLD];
        case MAGENTA: return PAL_RAMP[RAMP_VIOLET];
        case CYAN:    return PAL_RAMP[RAMP_CYAN];
    }
    return PAL_RAMP[RAMP_GRAY];
}

uint8_t pal_shade(uint8_t dos, int step)
{
    if (step < 0) step = 0;
    if (step >= PAL_STEPS) step = PAL_STEPS - 1;
    return pal_ramp_of(dos)[step];
}

Color pal_rgb(Color c)
{
    int v[3];
    if (TC_IS(c)) return c;
    term_rgb_of(c, v);
    return TC(v[0], v[1], v[2]);
}

Color pal_mix(Color a, Color b, int t)
{
    int x[3], y[3], i, o[3];
    if (t < 0) t = 0;
    if (t > 256) t = 256;
    term_rgb_of(a, x); term_rgb_of(b, y);
    for (i = 0; i < 3; i++) o[i] = x[i] + ((y[i] - x[i]) * t) / 256;
    return TC(o[0], o[1], o[2]);
}

Color pal_light(Color c, int l)
{
    return l >= 0 ? pal_mix(c, TC(255, 255, 255), l) : pal_mix(c, TC(0, 0, 0), -l);
}

Color pal_hsv(int h, int s, int v)
{
    int region, rem, p, q, t;
    h = ((h % 360) + 360) % 360;
    if (s <= 0) return TC(v, v, v);
    region = h / 60; rem = (h % 60) * 255 / 60;
    p = v * (255 - s) / 255; q = v * (255 - s * rem / 255) / 255; t = v * (255 - s * (255 - rem) / 255) / 255;
    switch (region) {
        case 0: return TC(v, t, p);
        case 1: return TC(q, v, p);
        case 2: return TC(p, v, t);
        case 3: return TC(p, q, v);
        case 4: return TC(t, p, v);
    }
    return TC(v, p, q);
}

Color pal_desat(Color c, int sat, int dim)
{
    int v[3], g, i;
    term_rgb_of(c, v);
    g = (v[0] * 77 + v[1] * 150 + v[2] * 29) / 256;
    for (i = 0; i < 3; i++) v[i] = (g + (v[i] - g) * sat / 256) * dim / 256;
    return TC(v[0], v[1], v[2]);
}

int pal_wave(unsigned t, int period)
{
    int k = (int)(t % (unsigned)period), half = period / 2;
    if (half < 1) return 256;
    return k < half ? k * 256 / half : (period - k) * 256 / half;
}
