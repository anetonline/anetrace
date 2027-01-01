/* ANetRACE -- the race. See race.h.
 *
 * The view is the classic segment-projection road: the track is a list of
 * short segments, each with a bend and a height; every frame the next
 * DRAW_DIST segments are projected from the camera and filled row by row,
 * nearest first, so a crest hides the road behind it.  Scenery, cars and
 * pickups are scaled sprites drawn farthest first. */
#include "race.h"
#include "gfx.h"
#include "term.h"
#include "pad.h"
#include "OpenDoor.h"
#include "caps.h"
#include "snd.h"
#include "pal.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_low_detail = 0;           /* set per race from the profile */
#define FRAME_MS   80                    /* 12.5 frames a second: smooth, and kind to slow links */
#define FPS        (1000.0 / FRAME_MS)
#define DT         (FRAME_MS / 1000.0)
#define DRAW_DIST  160
#define CAM_H      1000.0
#define CAM_DEPTH  0.8391                /* 1 / tan(50 degrees): a 100 degree view */
#define PLAYER_Z   (CAM_H * CAM_DEPTH)   /* the car sits this far ahead of the camera */
#define HORIZON    16                    /* pixel row of a flat road's vanishing line */
#define KX         40.0
#define KY         26.0
#define CURVE_K    0.7                   /* how hard bends look on an 80-column screen */
#define MAX_SPEED  (SEG_LEN * 55)        /* top speed of a baseline car, units/second */
#define CAR_WORLD_W 700.0
#define CAR_HALF   0.36                  /* half a car's width, in road half-widths */
#define CAR_LEN    (SEG_LEN * 1.1)
#define FIELD_ROW  2                     /* text row where the pixel view starts */

const char *const g_mode_name[3] = { "Grand Prix", "Time Trial", "Highway Run" };

/* ------------------------------------------------------------------ */
/*  World objects                                                      */
/* ------------------------------------------------------------------ */
typedef struct {
    double dist, x, speed, target_x, spin, lane_t, hit_cool;
    float  skill;
    uint8_t c1, c2, c3;
    int    truck, traffic, finished, rank, ahead, boss;
    const char *name;
} AiCar;

enum { IT_AMMO, IT_NITRO, IT_REPAIR, IT_CASH, IT_CONE, IT_BARREL, IT_OIL };
static const int IT_SPRITE[] = { SPR_AMMO, SPR_NITRO, SPR_REPAIR, SPR_CASH, SPR_CONE, SPR_BARREL, SPR_OIL };
static const double IT_WORLD_W[] = { 330, 330, 330, 330, 240, 280, 650 };

typedef struct { double dist; float x; int type, taken_lap, dead; } Item;
typedef struct { double dist; float x, life; } Bolt;
typedef struct { double dist; float x, t; int kind; } Fx;     /* kind 0 sparks, 1 smoke */

#define MAX_CARS  24
#define MAX_ITEMS 160
#define MAX_BOLTS 8
#define MAX_FX    16

static AiCar g_car[MAX_CARS];
static int   g_ncar;
static Item  g_item[MAX_ITEMS];
static int   g_nitem;
static Bolt  g_bolt[MAX_BOLTS];
static Fx    g_fx[MAX_FX];

static const struct { const char *name; uint8_t c1, c2, c3; float skill; } RIVALS[] = {
    { "Byte Knight",  LBLUE,    BLUE,    WHITE,  0.80f },
    { "Turbo Packet", YELLOW,   BROWN,   WHITE,  0.65f },
    { "Null Pointer", WHITE,    GRAY,    LRED,   0.55f },
    { "Carrier Lost", LGREEN,   GREEN,   WHITE,  0.45f },
    { "Baud Rage",    LRED,     RED,     YELLOW, 0.70f },
    { "ANSI Annie",   LMAGENTA, MAGENTA, WHITE,  0.60f },
    { "Zmodem",       LCYAN,    CYAN,    WHITE,  0.35f },
};
static const uint8_t TRAFFIC_COLORS[][3] = {
    { GRAY, DGRAY, WHITE }, { BROWN, RED, YELLOW }, { CYAN, BLUE, WHITE }, { WHITE, GRAY, DGRAY },
    { GREEN, DGRAY, LGREEN }, { MAGENTA, BLUE, LMAGENTA }, { YELLOW, BROWN, WHITE }, { RED, BLACK, LRED },
};

/* world widths of the scenery sprites, and how much of each is solid */
static double spr_world_w(int s)
{
    switch (s) {
        case SPR_PALM: return 950;   case SPR_PINE: return 900;   case SPR_CACTUS: return 520;
        case SPR_ROCK: return 750;   case SPR_TOWER: return 1900; case SPR_PYLON: return 330;
        case SPR_BILLBOARD: return 1700; case SPR_SIGN_L: case SPR_SIGN_R: return 480;
        case SPR_POST: return 130;   case SPR_LAMP: return 560;   case SPR_DATAPOST: return 420;
    }
    return 400;
}
static double spr_solid(int s)        /* half width that can be hit, road half-widths */
{
    switch (s) {
        case SPR_TOWER: return 0.9; case SPR_BILLBOARD: return 0.15; case SPR_ROCK: return 0.35;
        case SPR_PALM: case SPR_PINE: return 0.12; case SPR_CACTUS: return 0.15;
        case SPR_LAMP: return 0.05;
    }
    return 0.1;
}

/* ------------------------------------------------------------------ */
/*  Small helpers                                                      */
/* ------------------------------------------------------------------ */
static uint32_t g_seed = 1;
static uint32_t rnd(void) { g_seed = g_seed * 1664525u + 1013904223u; return g_seed >> 8; }
static double   rndf(void) { return (rnd() & 0xFFFF) / 65536.0; }
static double   clampd(double v, double a, double b) { return v < a ? a : v > b ? b : v; }

static double wrap_rel(double d)       /* distance between two cars, nearest way around */
{
    d = fmod(d, g_track_len);
    if (d > g_track_len / 2) d -= g_track_len;
    if (d < -g_track_len / 2) d += g_track_len;
    return d;
}
static double lane_x(int lane, int lanes) { return -1.0 + (2.0 * lane + 1.0) / lanes; }
static int    seg_index(double z)
{
    long n;
    z = fmod(z, g_track_len);
    if (z < 0) z += g_track_len;
    n = (long)(z / SEG_LEN);
    return n >= g_nseg ? g_nseg - 1 : (int)n;
}

static void fmt_time(long ms, char *out, size_t n)
{
    if (ms < 0) ms = 0;
    snprintf(out, n, "%ld:%02ld.%01ld", ms / 60000, (ms / 1000) % 60, (ms / 100) % 10);
}

/* ------------------------------------------------------------------ */
/*  Sky and skyline                                                    */
/* ------------------------------------------------------------------ */
#define SKY_W 160
static uint8_t  g_sl_h[SKY_W];
static uint16_t g_sl_lit[SKY_W];
static const Theme *g_th;

/* 256 / 24-bit palettes, one per theme (track.c's order).  The 16-color
 * look keeps the Theme's DOS colors exactly. */
typedef struct {
    Color sky[4];                       /* top .. horizon, blended smoothly */
    Color haze;                         /* what the distance fades to */
    Color sun_hi, sun_lo, glow;
    Color ground[2], road[2], rumble[2], lane;
    Color line_c, line_lit;
    int   haze_max;                     /* 0-256: how far the horizon fades */
} Rich;
static const Rich RICH[] = {
    /* Neon: synthwave dusk */
    { { TC(8,4,24), TC(34,10,66), TC(122,24,124), TC(255,84,150) }, TC(196,62,140),
      TC(255,232,90), TC(255,64,160), TC(255,120,140),
      { TC(14,6,30), TC(30,12,70) }, { TC(42,40,54), TC(46,44,58) }, { TC(255,60,200), TC(70,230,255) }, TC(240,240,255),
      TC(44,24,76), TC(255,220,90), 170 },
    /* Neon Cyan */
    { { TC(2,6,20), TC(6,22,52), TC(12,72,122), TC(44,210,230) }, TC(40,160,190),
      TC(190,255,255), TC(60,130,255), TC(90,220,255),
      { TC(4,10,24), TC(8,26,60) }, { TC(40,44,56), TC(44,48,60) }, { TC(70,230,255), TC(240,250,255) }, TC(240,250,255),
      TC(18,30,52), TC(130,240,255), 170 },
    /* Desert sunset */
    { { TC(40,42,112), TC(150,60,130), TC(240,100,70), TC(255,182,92) }, TC(240,160,110),
      TC(255,240,150), TC(255,92,52), TC(255,170,80),
      { TC(170,100,45), TC(196,126,58) }, { TC(70,62,60), TC(76,68,64) }, { TC(230,50,40), TC(250,245,235) }, TC(255,220,80),
      TC(120,52,58), TC(120,52,58), 150 },
    /* Forest: moonlit fog */
    { { TC(2,4,10), TC(6,10,24), TC(16,24,44), TC(34,42,60) }, TC(62,68,76),
      TC(240,240,225), TC(170,170,160), TC(80,90,110),
      { TC(18,46,24), TC(12,32,18) }, { TC(40,42,44), TC(44,46,48) }, { TC(235,235,235), TC(210,50,50) }, TC(240,240,240),
      TC(6,14,10), TC(6,14,10), 200 },
    /* Rain City */
    { { TC(6,8,12), TC(14,18,26), TC(40,46,58), TC(62,72,92) }, TC(70,78,96),
      TC(0,0,0), TC(0,0,0), TC(0,0,0),
      { TC(14,16,22), TC(28,32,42) }, { TC(36,38,46), TC(40,42,50) }, { TC(250,210,60), TC(34,34,34) }, TC(240,240,240),
      TC(30,34,46), TC(255,210,90), 190 },
    /* Day */
    { { TC(40,92,200), TC(72,132,230), TC(132,190,245), TC(204,236,255) }, TC(190,220,240),
      TC(255,255,232), TC(255,248,200), TC(255,255,225),
      { TC(60,150,50), TC(86,180,68) }, { TC(80,80,86), TC(86,86,92) }, { TC(230,40,40), TC(250,250,250) }, TC(255,255,255),
      TC(72,140,84), TC(72,140,84), 150 },
    /* Night Rain */
    { { TC(2,3,10), TC(8,12,30), TC(20,30,60), TC(50,60,82) }, TC(60,70,92),
      TC(0,0,0), TC(0,0,0), TC(0,0,0),
      { TC(8,10,20), TC(14,20,40) }, { TC(32,34,42), TC(36,38,46) }, { TC(230,40,40), TC(240,240,240) }, TC(255,220,80),
      TC(26,30,46), TC(130,240,255), 190 },
    /* Mainframe: green phosphor */
    { { TC(0,0,0), TC(0,8,2), TC(0,30,10), TC(20,122,40) }, TC(20,140,50),
      TC(0,0,0), TC(0,0,0), TC(0,0,0),
      { TC(0,10,4), TC(0,42,12) }, { TC(10,22,14), TC(14,28,18) }, { TC(80,255,120), TC(20,140,50) }, TC(120,255,150),
      TC(10,80,30), TC(150,255,170), 160 },
};
static const Rich *g_rich;               /* this race's, while term_256() */
static int rich(void) { return term_256() && g_rich != NULL; }

/* how far segment n (0 near .. DRAW_DIST far) has faded into the distance:
 * a soft curve for clear air, and real fog that closes in on foggy tracks */
static int haze_at(int n)
{
    double f = (double)n / DRAW_DIST;
    int h = (int)(f * f * g_rich->haze_max);
    if (g_th->fog) {
        double a = (n - g_th->fog * 0.35) / (g_th->fog * 0.65);
        int fh = a <= 0 ? 0 : a >= 1 ? 256 : (int)(a * 256);
        if (fh > h) h = fh;
    }
    return h;
}

static void sky_prepare(int skyline, uint32_t seed)
{
    int x = 0, i;
    uint32_t save = g_seed;
    g_seed = seed;
    memset(g_sl_h, 0, sizeof g_sl_h);
    memset(g_sl_lit, 0, sizeof g_sl_lit);
    while (x < SKY_W) {
        int w, h;
        switch (skyline) {
            case LINE_CITY:
                w = 3 + (int)(rnd() % 6); h = 2 + (int)(rnd() % 9);
                for (i = 0; i < w && x < SKY_W; i++, x++) {
                    int r;
                    g_sl_h[x] = (uint8_t)(i == w - 1 ? 0 : h);
                    for (r = 2; r <= h; r++) if (i > 0 && i < w - 2 && rnd() % 4 == 0) g_sl_lit[x] |= (uint16_t)(1u << r);
                }
                break;
            case LINE_MESAS:
                w = 8 + (int)(rnd() % 14); h = 2 + (int)(rnd() % 6);
                for (i = 0; i < w && x < SKY_W; i++, x++) {
                    int edge = i < 2 ? i : (i > w - 3 ? w - 1 - i : 2);
                    g_sl_h[x] = (uint8_t)(edge < 2 ? (h * (edge + 1)) / 3 : h);
                }
                for (i = 0; i < 4 && x < SKY_W; i++, x++) g_sl_h[x] = 1;
                break;
            case LINE_PINES:
                h = 3 + (int)(rnd() % 6);
                for (i = 0; i < h * 2 - 1 && x < SKY_W; i++, x++) g_sl_h[x] = (uint8_t)(h - abs(i - (h - 1)) + 1);
                if (x < SKY_W && rnd() % 2) g_sl_h[x++] = 1;
                break;
            case LINE_HILLS:
                for (; x < SKY_W; x++)
                    g_sl_h[x] = (uint8_t)(3 + 2 * sin(x * 2 * 3.14159 / SKY_W * 3) + 1.5 * sin(x * 2 * 3.14159 / SKY_W * 7));
                break;
            case LINE_GRID:
                w = 2 + (int)(rnd() % 3); h = 3 + (int)(rnd() % 10);
                for (i = 0; i < w && x < SKY_W; i++, x++) {
                    int r;
                    g_sl_h[x] = (uint8_t)h;
                    for (r = 1; r <= h; r++) if (rnd() % 3 == 0) g_sl_lit[x] |= (uint16_t)(1u << r);
                }
                for (i = 0; i < 2 + (int)(rnd() % 4) && x < SKY_W; i++, x++) g_sl_h[x] = 0;
                break;
            default:
                x = SKY_W;
        }
    }
    g_seed = save;
}

/* the rich sky: a smooth gradient, the sun with a glow, the skyline hazed */
static void draw_sky_rich(double bg_off, int horizon)
{
    int y, x;
    const Rich *rc = g_rich;
    for (y = 0; y < PX_H; y++) {
        Color c;
        if (y < horizon) {
            double t = (double)y / (horizon > 1 ? horizon - 1 : 1) * 3;
            int k = (int)t;
            if (k > 2) k = 2;
            c = pal_mix(rc->sky[k], rc->sky[k + 1], (int)((t - k) * 256));
        } else c = pal_mix(rc->ground[0], rc->haze, rc->haze_max);
        gfx_hline(y, 0, PX_W - 1, c);
    }
    if (g_th->sky_obj == SKY_SUN) {
        int r = 7, cx = 40 - (int)(bg_off * 0.15) % 20, cy = horizon - 4;
        for (y = -r - 5; y < 0 + 6 && cy + y < horizon; y++)       /* the glow */
            for (x = -r * 2 - 10; x <= r * 2 + 10; x++) {
                double d = sqrt((double)(x * x) / 4 + y * y);
                if (cy + y < 0 || cx + x < 0 || cx + x >= PX_W || d <= r || d > r + 6) continue;
                g_px[cy + y][cx + x] = pal_mix(g_px[cy + y][cx + x], rc->glow, (int)((r + 6 - d) * 22));
            }
        for (y = -r; y <= r; y++) {
            int yy = cy + y, half;
            if (yy >= horizon) break;
            if (y > 0 && (y % 3) == 1) continue;           /* the striped lower half */
            half = (int)sqrt((double)(r * r - y * y)) * 2;
            gfx_hline(yy, cx - half, cx + half, pal_mix(rc->sun_hi, rc->sun_lo, (y + r) * 256 / (2 * r)));
        }
    } else if (g_th->sky_obj == SKY_MOON) {
        int cx = 62 - (int)(bg_off * 0.1) % 10, cy = 4;
        for (y = -6; y <= 6; y++)
            for (x = -12; x <= 12; x++) {
                double d = sqrt((double)(x * x) / 4 + y * y);
                if (cy + y < 0 || cy + y >= horizon || cx + x < 0 || cx + x >= PX_W || d <= 3 || d > 6) continue;
                g_px[cy + y][cx + x] = pal_mix(g_px[cy + y][cx + x], rc->glow, (int)((6 - d) * 40));
            }
        for (y = -3; y <= 3; y++) {
            int half = (int)sqrt((double)(9 - y * y)) * 2;
            gfx_hline(cy + y, cx - half, cx + half, rc->sun_hi);
            gfx_hline(cy + y, cx + half - 2, cx + half, rc->sun_lo);
        }
    }
    if (g_th->skyline != LINE_NONE) {
        int off = (int)floor(bg_off);
        Color line = pal_mix(rc->line_c, rc->haze, 90);
        for (x = 0; x < PX_W; x++) {
            int col = ((x + off) % SKY_W + SKY_W) % SKY_W, h = g_sl_h[col], r;
            for (r = 1; r <= h; r++) {
                int yy = horizon - r;
                if (yy < 0) break;
                gfx_plot(x, yy, (g_sl_lit[col] >> r) & 1 ? rc->line_lit : line);
            }
        }
    }
}

static void draw_sky(double bg_off, int horizon)
{
    int y, x, k;
    int band = horizon / 4 > 0 ? horizon / 4 : 1;
    if (rich()) { draw_sky_rich(bg_off, horizon); return; }
    for (y = 0; y < PX_H; y++) {
        uint8_t c;
        if (y < horizon) { k = y / band; if (k > 3) k = 3; c = g_th->sky[k]; }
        else c = g_th->ground[0];
        gfx_hline(y, 0, PX_W - 1, c);
    }
    if (g_th->sky_obj == SKY_SUN) {
        int r = 7, cx = 40 - (int)(bg_off * 0.15) % 20, cy = horizon - 4;
        for (y = -r; y <= r; y++) {
            int yy = cy + y, half;
            if (yy >= horizon) break;
            if (y > 0 && (y % 3) == 1) continue;           /* the striped lower half */
            half = (int)sqrt((double)(r * r - y * y)) * 2;
            gfx_hline(yy, cx - half, cx + half, y < 0 ? g_th->sun_hi : g_th->sun_lo);
        }
    } else if (g_th->sky_obj == SKY_MOON) {
        int cx = 62 - (int)(bg_off * 0.1) % 10, cy = 4;
        for (y = -3; y <= 3; y++) {
            int half = (int)sqrt((double)(9 - y * y)) * 2;
            gfx_hline(cy + y, cx - half, cx + half, g_th->sun_hi);
            gfx_hline(cy + y, cx + half - 2, cx + half, g_th->sun_lo);
        }
    }
    if (g_th->skyline != LINE_NONE) {
        int off = (int)floor(bg_off);
        for (x = 0; x < PX_W; x++) {
            int col = ((x + off) % SKY_W + SKY_W) % SKY_W, h = g_sl_h[col], r;
            for (r = 1; r <= h; r++) {
                int yy = horizon - r;
                if (yy < 0) break;
                gfx_plot(x, yy, (g_sl_lit[col] >> r) & 1 ? g_th->line_lit : g_th->line_c);
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Road projection                                                    */
/* ------------------------------------------------------------------ */
typedef struct {
    int    idx, valid, clip;
    double x1, y1, s1, x2, y2, s2;      /* road center x, y and scale at near / far edge */
    double wx1, wx2;                    /* world x of the road center (for scenery) */
} Proj;
static Proj g_proj[DRAW_DIST];

static void project(double camx, double camy, double camz, double wx, double wy, double wz,
                    double *sx, double *sy, double *sc)
{
    double z = wz - camz, s;
    if (z < 1) z = 1;
    s = CAM_DEPTH / z;
    *sc = s;
    *sx = PX_W / 2.0 + s * (wx - camx) * KX;
    *sy = HORIZON - s * (wy - camy) * KY;
}

/* Draws the road for a camera at cam_z (distance along the track) with the
 * car's sideways position px; fills g_proj for the sprites. */
static void draw_road(double cam_z, double px, int lanes)
{
    int base = seg_index(cam_z), n, maxy = PX_H;
    double base_pct = fmod(fmod(cam_z, SEG_LEN) + SEG_LEN, SEG_LEN) / SEG_LEN;
    double camy = CAM_H + track_height(cam_z + PLAYER_Z);
    double x = 0, dx = -(g_seg[base].curve * CURVE_K * base_pct);
    double camx = px * ROAD_W;
    double cz = fmod(cam_z, g_track_len);
    if (cz < 0) cz += g_track_len;

    for (n = 0; n < DRAW_DIST; n++) {
        int idx = (base + n) % g_nseg, next = (idx + 1) % g_nseg, band, r, y_top, y_bot;
        Proj *p = &g_proj[n];
        double z1 = (base + n) * SEG_LEN, z2 = z1 + SEG_LEN;
        double x1, y1, s1, x2, y2, s2;
        const Segment *sg = &g_seg[idx];
        int fogged = g_th->fog && n > g_th->fog;

        project(camx, camy, cz, x, sg->y, z1, &x1, &y1, &s1);
        project(camx, camy, cz, x + dx, g_seg[next].y, z2, &x2, &y2, &s2);
        p->idx = idx; p->clip = maxy; p->valid = 0;
        p->x1 = x1; p->y1 = y1; p->s1 = s1; p->x2 = x2; p->y2 = y2; p->s2 = s2;
        p->wx1 = x; p->wx2 = x + dx;
        x += dx;
        dx += sg->curve * CURVE_K;
        if (z1 - cz <= CAM_DEPTH || y2 >= y1 || y2 >= maxy) continue;
        p->valid = 1;

        band = (idx / 3) & 1;
        if (rich()) {                                   /* every color fades into the distance */
            int h = haze_at(n);
            const Rich *rc = g_rich;
            Color gc = pal_mix(rc->ground[g_low_detail ? 0 : band], rc->haze, h), rdc = pal_mix(rc->road[band], rc->haze, h);
            Color rm = pal_mix(rc->rumble[band], rc->haze, h), ln = pal_mix(rc->lane, rc->haze, h);
            y_top = (int)ceil(y2);
            y_bot = (int)ceil(y1) - 1;
            if (y_bot >= maxy) y_bot = maxy - 1;
            for (r = y_top < 0 ? 0 : y_top; r <= y_bot; r++) {
                double t = (y1 - y2) > 0.0001 ? (r - y2) / (y1 - y2) : 1;
                double cx = x2 + (x1 - x2) * t, s = s2 + (s1 - s2) * t;
                double w = s * ROAD_W * KX, rw = w / 7 + 0.5;
                int l = (int)floor(cx - w), rr = (int)floor(cx + w), lane;
                gfx_hline(r, 0, PX_W - 1, gc);
                if (h < 250) {
                    gfx_hline(r, (int)floor(cx - w - rw), l - 1, rm);
                    gfx_hline(r, rr + 1, (int)floor(cx + w + rw), rm);
                }
                gfx_hline(r, l, rr, rdc);
                if (h < 250 && band == 0 && w > 11) {
                    int lw = (int)(w / 40);
                    for (lane = 1; lane < lanes; lane++) {
                        int lx = (int)floor(cx - w + 2 * w * lane / lanes);
                        gfx_hline(r, lx - lw / 2, lx + lw / 2, ln);
                    }
                }
            }
            if (y_top < maxy) maxy = y_top < 0 ? 0 : y_top;
            continue;
        }
        y_top = (int)ceil(y2);
        y_bot = (int)ceil(y1) - 1;
        if (y_bot >= maxy) y_bot = maxy - 1;
        for (r = y_top < 0 ? 0 : y_top; r <= y_bot; r++) {
            double t = (y1 - y2) > 0.0001 ? (r - y2) / (y1 - y2) : 1;
            double cx = x2 + (x1 - x2) * t, s = s2 + (s1 - s2) * t;
            double w = s * ROAD_W * KX, rw = w / 7 + 0.5;
            int l = (int)floor(cx - w), rr = (int)floor(cx + w), lane;
            uint8_t ground = fogged ? g_th->fog_c : g_th->ground[g_low_detail ? 0 : band];
            uint8_t road = fogged ? g_th->fog_c : g_th->road[band];
            gfx_hline(r, 0, PX_W - 1, ground);
            if (!fogged) {
                gfx_hline(r, (int)floor(cx - w - rw), l - 1, g_th->rumble[band]);
                gfx_hline(r, rr + 1, (int)floor(cx + w + rw), g_th->rumble[band]);
            }
            gfx_hline(r, l, rr, road);
            if (!fogged && band == 0 && w > 11) {     /* none in the far distance, where cars are small */
                int lw = (int)(w / 40);
                for (lane = 1; lane < lanes; lane++) {
                    int lx = (int)floor(cx - w + 2 * w * lane / lanes);
                    gfx_hline(r, lx - lw / 2, lx + lw / 2, g_th->lane);
                }
            }
        }
        if (y_top < maxy) maxy = y_top < 0 ? 0 : y_top;
    }
}

/* screen position of something at distance `dist` and sideways `xoff`
 * (road half-widths).  Returns 0 if it isn't in view. */
static int place(double cam_z, double dist, double xoff, double *sx, double *sy, double *sc, int *clip, int *n_out)
{
    double rel = fmod(dist - (cam_z - fmod(fmod(cam_z, SEG_LEN) + SEG_LEN, SEG_LEN)), g_track_len), f;
    int n;
    if (rel < 0) rel += g_track_len;
    n = (int)(rel / SEG_LEN);
    if (n < 0 || n >= DRAW_DIST) return 0;
    if (!g_proj[n].valid && !(n + 1 < DRAW_DIST && g_proj[n + 1].valid)) return 0;
    f = (rel - n * SEG_LEN) / SEG_LEN;
    {
        Proj *p = &g_proj[n];
        double s = p->s1 + (p->s2 - p->s1) * f;
        double cx = p->x1 + (p->x2 - p->x1) * f;
        *sc = s;
        *sx = cx + s * xoff * ROAD_W * KX;
        *sy = p->y1 + (p->y2 - p->y1) * f;
        *clip = p->clip;
        /* No crest between it and the camera (the clip line is this segment's own
         * near edge): the tires and shadow may touch the road just in front.
         * Rounding puts the tires on the clip line itself about half the time,
         * and cutting them off left the car floating. */
        if (*clip >= (int)ceil(p->y1)) *clip += 2;
        if (n_out) *n_out = n;
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Race state                                                         */
/* ------------------------------------------------------------------ */
typedef struct {
    int    track, mode, lanes;
    const TrackInfo *ti;
    Profile *prof;
    const CarInfo *car;
    double dist, x, speed;
    double steer_t; int steer_dir;
    double pad_steer;                      /* a gamepad's stick: -1 .. 1, never more than the keys give */
    double brake_t, boost_t, nitro, fire_cool;
    double damage; int maxdmg;
    int    ammo, ammo_cap;
    double spin_t, wreck_t, oil_t, shake_t, hit_cool;
    double repair_acc;
    long   time_ms, lap_start_ms, best_lap, last_lap;
    int    lap;                          /* laps completed */
    int    finished, finish_pos;
    double bg_off;
    long   frames;
    /* highway */
    double clock_ms; long score; int combo; double combo_t; int last_check;
    double next_item;
    /* messages */
    char   big[24]; double big_t; uint8_t big_c;
    char   msg[64]; double msg_t; uint8_t msg_c;
    /* ghost */
    float *g_dist, *g_x; int g_n;        /* replay */
    float *r_dist, *r_x; int r_n;        /* recording */
    RaceResult *res;
} Race;

static Race R;

static void big_msg(const char *s, double t, uint8_t c) { snprintf(R.big, sizeof R.big, "%s", s); R.big_t = t; R.big_c = c; }
static void hud_msg(const char *s, uint8_t c) { snprintf(R.msg, sizeof R.msg, "%s", s); R.msg_t = 2.0; R.msg_c = c; }

static void add_fx(double dist, double x, int kind)
{
    int i;
    for (i = 0; i < MAX_FX; i++) if (g_fx[i].t <= 0) { g_fx[i].dist = dist; g_fx[i].x = (float)x; g_fx[i].t = 0.8f; g_fx[i].kind = kind; return; }
}

/* ------------------------------------------------------------------ */
/*  Setup                                                              */
/* ------------------------------------------------------------------ */
static void spawn_traffic(AiCar *c, double from, double to)
{
    const uint8_t *col = TRAFFIC_COLORS[rnd() % (sizeof TRAFFIC_COLORS / sizeof TRAFFIC_COLORS[0])];
    int lane = (int)(rnd() % (unsigned)R.lanes);
    memset(c, 0, sizeof *c);
    c->traffic = 1;
    c->truck = rnd() % 5 == 0;
    c->dist = R.dist + from + rndf() * (to - from);
    c->x = c->target_x = lane_x(lane, R.lanes);
    c->speed = MAX_SPEED * (0.28 + rndf() * 0.25 + R.ti->difficulty * 0.08);
    if (c->truck) c->speed *= 0.85;
    c->c1 = col[0]; c->c2 = col[1]; c->c3 = col[2];
    c->lane_t = 3 + rndf() * 6;
    c->ahead = 1;
}

static void place_items(void)
{
    int s, highway = R.ti->kind == KIND_HIGHWAY;
    g_nitem = 0;
    if (highway) { R.next_item = 60 * SEG_LEN; return; }
    for (s = 60; s < g_nseg - 30 && g_nitem < MAX_ITEMS - 2; s += 90 + (int)(rnd() % 60)) {
        Item *it = &g_item[g_nitem++];
        int roll = (int)(rnd() % 100);
        it->dist = s * SEG_LEN;
        it->x = (float)lane_x((int)(rnd() % (unsigned)R.lanes), R.lanes);
        it->type = roll < 35 ? IT_AMMO : roll < 65 ? IT_NITRO : roll < 82 ? IT_REPAIR : IT_CASH;
        it->taken_lap = -1;
        /* the harder circuits have oil on the racing line */
        if (R.ti->difficulty >= 0.75f && rnd() % 3 == 0) {
            Item *o = &g_item[g_nitem++];
            o->dist = (s + 25) * SEG_LEN;
            o->x = (float)(rndf() * 1.2 - 0.6);
            o->type = IT_OIL;
            o->taken_lap = -1;
        }
    }
}

static void highway_items(void)
{
    /* keep pickups and obstacles coming ahead of the car */
    while (R.next_item < R.dist + 200 * SEG_LEN) {
        Item *it = NULL;
        int i, roll = (int)(rnd() % 100);
        for (i = 0; i < MAX_ITEMS; i++) if (g_item[i].dead || i >= g_nitem) { it = &g_item[i]; if (i >= g_nitem) g_nitem = i + 1; break; }
        if (!it) break;
        memset(it, 0, sizeof *it);
        it->dist = R.next_item;
        it->x = (float)lane_x((int)(rnd() % (unsigned)R.lanes), R.lanes);
        it->type = roll < 18 ? IT_AMMO : roll < 32 ? IT_NITRO : roll < 40 ? IT_REPAIR : roll < 50 ? IT_CASH
                 : roll < 75 ? IT_CONE : roll < 90 ? IT_BARREL : IT_OIL;
        it->taken_lap = -1;
        R.next_item += (45 + rnd() % 70) * SEG_LEN * (1.1 - R.ti->difficulty * 0.3);
    }
    {   /* forget the ones far behind */
        int i;
        for (i = 0; i < g_nitem; i++) if (!g_item[i].dead && g_item[i].dist < R.dist - 40 * SEG_LEN) g_item[i].dead = 1;
    }
}

static void setup(int track, int mode, Profile *p, RaceResult *res)
{
    int i;
    memset(&R, 0, sizeof R);
    memset(g_car, 0, sizeof g_car);
    memset(g_bolt, 0, sizeof g_bolt);
    memset(g_fx, 0, sizeof g_fx);
    R.track = track; R.mode = mode; R.ti = &g_tracks[track]; R.lanes = R.ti->lanes;
    R.prof = p; R.car = &g_cars[p->car]; R.res = res;
    g_th = &g_themes[R.ti->theme];
    g_rich = &RICH[R.ti->theme];
    track_build(track);
    sky_prepare(g_th->skyline, 1234u + (uint32_t)track);
    g_seed = (uint32_t)term_now() ^ (uint32_t)(track * 7919);

    R.maxdmg = max_damage(p);
    R.ammo_cap = R.ammo = ammo_capacity(p);
    R.nitro = 100;
    R.x = 0;
    g_ncar = 0;

    if (mode == MODE_GP) {
        int boss = !strcmp(R.ti->id, "the-mainframe");
        for (i = 0; i < 7; i++) {
            AiCar *c = &g_car[g_ncar++];
            int slot = i;                                   /* 0 = pole */
            c->name = RIVALS[i].name; c->c1 = RIVALS[i].c1; c->c2 = RIVALS[i].c2; c->c3 = RIVALS[i].c3;
            c->skill = RIVALS[i].skill;
            if (boss && i == 0) { c->name = "The Sysop"; c->c1 = DGRAY; c->c2 = BLACK; c->c3 = LRED; c->skill = 1.15f; c->boss = 1; }
            c->dist = -(2 + (slot / 2) * 5) * SEG_LEN;
            c->x = c->target_x = (slot % 2) ? 0.45 : -0.45;
            c->lane_t = 2 + rndf() * 3;
        }
        R.dist = -(2 + (7 / 2) * 5) * SEG_LEN;
        R.x = 0.45;
    } else if (mode == MODE_TT) {
        R.dist = -2 * SEG_LEN;
        R.g_dist = malloc(sizeof(float) * GHOST_MAX); R.g_x = malloc(sizeof(float) * GHOST_MAX);
        R.r_dist = malloc(sizeof(float) * GHOST_MAX); R.r_x = malloc(sizeof(float) * GHOST_MAX);
        if (R.g_dist && R.g_x) R.g_n = ghost_load(track, p->name, R.g_dist, R.g_x, GHOST_MAX);
    } else {
        R.dist = 0;
        R.clock_ms = 40000;
        R.combo = 0;
        for (i = 0; i < 14; i++) spawn_traffic(&g_car[g_ncar++], 25 * SEG_LEN, 300 * SEG_LEN);
    }
    place_items();
}

/* ------------------------------------------------------------------ */
/*  Rendering                                                          */
/* ------------------------------------------------------------------ */
static void draw_gantry(double cam_z, int n, int checkpoint)
{
    Proj *p = &g_proj[n];
    double s = p->s1, wpost, hpost, xl, xr;
    int y = (int)p->y1, h, by, x, top;
    if (!p->valid) return;
    wpost = 130 * s * KX;
    hpost = wpost * 8;
    xl = p->x1 - s * 1.12 * ROAD_W * KX;
    xr = p->x1 + s * 1.12 * ROAD_W * KX;
    gfx_sprite(&g_sprites[SPR_POST], (int)xl, y, (int)(wpost + 0.5) < 1 ? 1 : (int)(wpost + 0.5), p->clip, 0, 0, 0);
    gfx_sprite(&g_sprites[SPR_POST], (int)xr, y, (int)(wpost + 0.5) < 1 ? 1 : (int)(wpost + 0.5), p->clip, 0, 0, 0);
    top = (int)(y - hpost);
    h = (int)(hpost * 0.24); if (h < 1) h = 1;
    for (by = 0; by < h; by++) {
        int yy = top + by;
        if (yy >= p->clip || yy < 0) continue;
        for (x = (int)xl; x <= (int)xr; x++) {
            uint8_t c;
            if (checkpoint) c = ((x + by) / 2) % 2 ? YELLOW : BLACK;
            else c = ((x / 2) + (by / 2)) % 2 ? WHITE : BLACK;
            gfx_plot(x, yy, c);
        }
    }
    if (h >= 8 && top + 1 + 7 < p->clip) {
        const char *t = checkpoint ? "CHECKPOINT" : (R.mode == MODE_HIGHWAY ? "A-NET" : "FINISH");
        int tw = gfx_text_w(t, 1), mid = (int)((xl + xr) / 2);
        if (tw < xr - xl - 2) {
            gfx_rect(mid - tw / 2 - 1, top + (h - 7) / 2 - 1, tw + 2, 9, checkpoint ? BLACK : BLUE);
            gfx_text(mid - tw / 2, top + (h - 7) / 2, t, 1, checkpoint ? YELLOW : WHITE, PX_NONE);
        }
    }
    (void)cam_z;
}

#ifdef ANR_TESTING
extern char g_dbg_tag;
extern long g_dbg_cover[128];
#define TAG(c) (g_dbg_tag = (c))
#else
#define TAG(c) ((void)0)
#endif

static void draw_world(double cam_z, int with_player)
{
    int n, i;
    int horizon = HORIZON;
    TAG('K');
    draw_sky(R.bg_off, horizon);
    draw_road(cam_z, R.x, R.lanes);

    for (n = DRAW_DIST - 1; n >= 0; n--) {
        Proj *p = &g_proj[n];
        const Segment *sg = &g_seg[p->idx];
        int fogged = g_th->fog && n > g_th->fog, side, rh = rich();
        if (!p->valid && !(n + 1 < DRAW_DIST && g_proj[n + 1].valid)) continue;
        if (rh) {                                       /* sprites fade with the road */
            int h = haze_at(n);
            gfx_set_haze(g_rich->haze, h);
            fogged = h >= 250;
        }
        if (p->valid && (R.prof == NULL || R.prof->detail || n < 60)) {
            for (side = 0; side < 2; side++) {
                int sp = sg->spr[side], w;
                double sx;
                if (sp == 0xFF) continue;
                sx = p->x1 + p->s1 * sg->off[side] * ROAD_W * KX;
                w = (int)(spr_world_w(sp) * p->s1 * KX + 0.5);
                if (w < 1 || sx < -w || sx > PX_W + w) continue;
                if (fogged) continue;
                TAG('S');
                if (!rh && g_th->fog && n > g_th->fog / 2) gfx_sprite_mono(&g_sprites[sp], (int)sx, (int)p->y1, w, p->clip, g_th->fog_c);
                else gfx_sprite(&g_sprites[sp], (int)sx, (int)p->y1, w, p->clip, 0, 0, 0);
            }
        }
        TAG('G');
        if (sg->flags & SEGF_START) draw_gantry(cam_z, n, 0);
        if (sg->flags & SEGF_CHECK) draw_gantry(cam_z, n, 1);

        /* things on the road in this segment */
        for (i = 0; i < g_nitem; i++) {
            Item *it = &g_item[i];
            double sx, sy, sc; int clip, nn;
            if (it->dead || it->taken_lap == R.lap) continue;
            if (!place(cam_z, it->dist, it->x, &sx, &sy, &sc, &clip, &nn) || nn != n) continue;
            if (fogged) continue;
            TAG('I');
            gfx_sprite(&g_sprites[IT_SPRITE[it->type]], (int)sx, (int)sy, (int)(IT_WORLD_W[it->type] * sc * KX + 0.5), clip, 0, 0, 0);
        }
        if (R.g_n > 0 && R.mode == MODE_TT) {          /* the ghost */
            long f = R.frames < R.g_n ? R.frames : R.g_n - 1;
            double sx, sy, sc; int clip, nn;
            if (place(cam_z, R.g_dist[f], R.g_x[f], &sx, &sy, &sc, &clip, &nn) && nn == n && !fogged)
                gfx_vehicle(0, (int)floor(sx + 0.5), (int)floor(sy + 0.5), (int)(CAR_WORLD_W * sc * KX + 0.5), clip,
                            0, 0, 0, 1, (R.frames / 2) % 2 ? LBLUE : BLUE);
        }
        for (i = 0; i < g_ncar; i++) {
            AiCar *c = &g_car[i];
            double sx, sy, sc; int clip, nn, w;
            if (!place(cam_z, c->dist, c->x, &sx, &sy, &sc, &clip, &nn) || nn != n) continue;
            w = (int)((c->truck ? 850 : CAR_WORLD_W) * sc * KX + 0.5);
            if (fogged) { if (!rh) gfx_vehicle(c->truck, (int)floor(sx + 0.5), (int)floor(sy + 0.5), w, clip, 0, 0, 0, 1, g_th->fog_c); continue; }
            if (c->spin > 0 && ((int)(c->spin * 10)) % 2) sx += 1;
            TAG('V');
            gfx_vehicle(c->truck, (int)floor(sx + 0.5), (int)floor(sy + 0.5), w, clip, c->c1, c->c2, c->c3, 0, 0);
        }
        for (i = 0; i < MAX_BOLTS; i++) {
            Bolt *b = &g_bolt[i];
            double sx, sy, sc; int clip, nn, w;
            if (b->life <= 0) continue;
            if (!place(cam_z, b->dist, b->x, &sx, &sy, &sc, &clip, &nn) || nn != n) continue;
            w = (int)(160 * sc * KX + 0.5); if (w < 2) w = 2;
            gfx_effect(FX_BOLT, (int)sx, (int)(sy - 250 * sc * KY), w, clip, (int)R.frames);
        }
        for (i = 0; i < MAX_FX; i++) {
            Fx *f = &g_fx[i];
            double sx, sy, sc; int clip, nn;
            if (f->t <= 0) continue;
            if (!place(cam_z, f->dist, f->x, &sx, &sy, &sc, &clip, &nn) || nn != n) continue;
            gfx_effect(f->kind ? FX_SMOKE : FX_SPARK, (int)sx, (int)sy, (int)(600 * sc * KX * (1.2 - f->t * 0.4) + 0.5), clip, (int)(R.frames / 2) + i);
        }
    }

    gfx_set_haze(0, 0);
    TAG('R');
    if (g_th->rain && (R.prof == NULL || R.prof->detail)) {      /* rain streaks */
        for (i = 0; i < 26; i++) {
            int x = (int)(rnd() % PX_W), y = (int)(rnd() % (PX_H - 2));
            if (rich()) {                               /* see-through */
                g_px[y][x] = pal_mix(g_px[y][x], TC(200, 215, 240), 120);
                g_px[y + 1][x] = pal_mix(g_px[y + 1][x], TC(150, 170, 210), 80);
            } else { gfx_plot(x, y, LBLUE); gfx_plot(x, y + 1, BLUE); }
        }
    }

    TAG('P');
    if (with_player) {
        int bounce = 0, lean = 0;
        if (R.speed > MAX_SPEED * 0.3 && fabs(R.x) > 1.0) bounce = (R.frames % 2);
        if (R.shake_t > 0) bounce = (R.frames % 2) ? 1 : 0;
        if (R.steer_t > 0) lean = R.steer_dir;
        else if (fabs(R.pad_steer) > 0.35) lean = R.pad_steer < 0 ? -1 : 1;
        if (R.wreck_t > 0) {
            gfx_player_car(5, 40 + ((R.frames / 2) % 3 - 1) * 2, PX_H - 1, 0, R.car->c_dark, BLACK, DGRAY, 0, 0, 1, (int)R.frames);
            gfx_effect(FX_SPARK, 40 + (int)(rnd() % 20) - 10, PX_H - 4 - (int)(rnd() % 4), 12, PX_H, (int)R.frames);
        } else {
            int sx = 40;
            if (R.spin_t > 0) sx += ((R.frames % 4) < 2 ? -2 : 2);
            if (R.oil_t > 0) sx += ((R.frames % 2) ? -1 : 1);
            gfx_player_car((int)(R.car - g_cars), sx, PX_H - 1 - bounce, lean, R.car->c_main, R.car->c_dark, R.car->c_trim,
                           R.brake_t > 0, R.boost_t > 0, R.damage >= R.maxdmg * 0.7, (int)R.frames);
        }
    }

    TAG('T');
    if (R.big_t > 0 && R.big[0]) {
        int sx = gfx_text_w2(R.big, 2) <= PX_W - 4 ? 2 : 1;
        gfx_text_center2(1, R.big, sx, sx * 2, R.big_c, BLACK);   /* up in the sky, clear of the cars (and their HD sprites) */
    }
}

static void bar(int x, int y, int width, double frac, uint8_t on, uint8_t off)
{
    int i, n = (int)(frac * width + 0.5);
    if (n < 0) n = 0;
    if (n > width) n = width;
    if (term_24bit()) {                                 /* a lit gradient, a dim track */
        Color base = pal_rgb(on & 15);
        for (i = 0; i < width; i++)
            if (i < n) scr_putc2(x + i, y, 0xDB, pal_light(base, width > 1 ? -110 + i * 150 / (width - 1) : 0), BLACK);
            else scr_putc2(x + i, y, 0xB0, TC(70, 72, 80), BLACK);
        (void)off;
        return;
    }
    for (i = 0; i < width; i++) scr_putc(x + i, y, i < n ? 0xDB : 0xB0, i < n ? on : off);
}

static int gp_position(void)            /* rivals already home, plus those ahead on the road */
{
    int i, pos = 1;
    for (i = 0; i < g_ncar; i++)
        if (g_car[i].finished || g_car[i].dist > R.dist) pos++;
    return pos;
}

static void draw_hud(void)
{
    char t[24], b[24], line[96];
    uint8_t hb = ATTR(WHITE, BLUE), hl = ATTR(YELLOW, BLUE), hd = ATTR(LCYAN, BLUE);
    int i;

    scr_fill(1, 1, 80, 1, ' ', hb);
    scr_printf(2, 1, hl, "%s", R.ti->name);
    if (R.mode == MODE_HIGHWAY) {
        long secs = (long)(R.clock_ms / 1000 + 0.999);
        scr_printf(24, 1, hb, "SCORE "); scr_printf(30, 1, hl, "%-7ld", R.score);
        scr_printf(39, 1, hb, "TIME "); scr_printf(44, 1, secs <= 10 ? ATTR(LRED, BLUE) : hl, "%3ld", secs < 0 ? 0 : secs);
        scr_printf(50, 1, hb, "DIST "); scr_printf(55, 1, hd, "%5.1fkm", R.dist / SEG_LEN * 5 / 1000.0);
        if (R.combo > 1) scr_printf(66, 1, ATTR(LMAGENTA, BLUE), "COMBO x%d", R.combo);
    } else {
        int lap = R.lap + 1;
        if (lap > R.ti->laps) lap = R.ti->laps;
        if (R.dist < 0) lap = 1;
        fmt_time(R.time_ms, t, sizeof t);
        scr_printf(24, 1, hb, "LAP "); scr_printf(28, 1, hl, "%d/%d", lap, R.ti->laps);
        if (R.mode == MODE_GP) { scr_printf(34, 1, hb, "POS "); scr_printf(38, 1, hl, "%d/8", R.finished ? R.finish_pos : gp_position()); }
        else if (R.g_n > 0) scr_put(34, 1, "GHOST", ATTR(LBLUE, BLUE));
        scr_printf(44, 1, hb, "TIME "); scr_printf(49, 1, hl, "%s", t);
        if (R.best_lap > 0) { fmt_time(R.best_lap, b, sizeof b); scr_printf(60, 1, hb, "BEST LAP "); scr_printf(69, 1, hd, "%s", b); }
    }

    scr_fill(1, 23, 80, 1, ' ', ATTR(GRAY, BLACK));
    scr_fill(1, 24, 79, 1, ' ', ATTR(GRAY, BLACK));
    {
        int kmh = (int)(R.speed / MAX_SPEED * 240);
        scr_put(2, 23, "SPD", ATTR(DGRAY, BLACK));
        bar(6, 23, 12, R.speed / (MAX_SPEED * 1.35), R.boost_t > 0 ? ATTR(LCYAN, BLACK) : ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        scr_printf(19, 23, ATTR(WHITE, BLACK), "%3d", kmh);
        scr_put(23, 23, "km/h", ATTR(DGRAY, BLACK));
        scr_put(29, 23, "NITRO", ATTR(DGRAY, BLACK));
        bar(35, 23, 8, R.nitro / 100.0, ATTR(LCYAN, BLACK), ATTR(DGRAY, BLACK));
        scr_put(45, 23, "AMMO", ATTR(DGRAY, BLACK));
        scr_printf(50, 23, R.ammo ? ATTR(YELLOW, BLACK) : ATTR(LRED, BLACK), "%2d/%-2d", R.ammo, R.ammo_cap);
        scr_put(57, 23, "DMG", ATTR(DGRAY, BLACK));
        bar(61, 23, 10, R.damage / R.maxdmg, R.damage >= R.maxdmg * 0.7 ? ATTR(LRED, BLACK) : ATTR(YELLOW, BLACK), ATTR(DGRAY, BLACK));
        if (R.mode == MODE_HIGHWAY) scr_printf(73, 23, ATTR(LGREEN, BLACK), "$%-5ld", R.res->cash);
    }
    /* row 24: track strip with every car, or the message of the moment */
    if (R.msg_t > 0) {
        snprintf(line, sizeof line, "%s", R.msg);
        scr_put((80 - (int)strlen(line)) / 2, 24, line, R.msg_c);
    } else if (R.mode != MODE_HIGHWAY) {
        int x0 = 6, w = 68;
        scr_put(2, 24, "LAP", ATTR(DGRAY, BLACK));
        scr_putc(x0 - 1, 24, 0xB3, ATTR(DGRAY, BLACK));
        for (i = 0; i < w; i++) scr_putc(x0 + i, 24, 0xC4, ATTR(DGRAY, BLACK));
        scr_putc(x0 + w, 24, 0xB3, ATTR(DGRAY, BLACK));
        for (i = 0; i < g_ncar; i++) {
            double z = fmod(g_car[i].dist, g_track_len); int px;
            if (z < 0) z += g_track_len;
            px = (int)(z / g_track_len * w);
            scr_putc(x0 + px, 24, 0xFE, ATTR(g_car[i].c1, BLACK));
        }
        if (R.g_n > 0) {
            long f = R.frames < R.g_n ? R.frames : R.g_n - 1;
            double z = fmod(R.g_dist[f], g_track_len);
            if (z < 0) z += g_track_len;
            scr_putc(x0 + (int)(z / g_track_len * w), 24, 'g', ATTR(LBLUE, BLACK));
        }
        {
            double z = fmod(R.dist, g_track_len); int px;
            if (z < 0) z += g_track_len;
            px = (int)(z / g_track_len * w);
            scr_putc(x0 + px, 24, 'P', ATTR(WHITE, RED));
        }
    } else {
        scr_put(2, 24, pad_present() ? "Gamepad: stick steers  LT brake  RT or X nitro  A fire  START pause" : "Arrows/AD steer  S brake  SPACE nitro  F fire  P pause  V display  Q quit", ATTR(DGRAY, BLACK));
    }
}

/* the world into the pixel buffer; in HD, again (with the same random
 * numbers) while an HD sprite turns out to be behind something nearer */
#ifdef ANR_TESTING
long g_hd_frames, g_hd_redrawn, g_hd_fallback;   /* test builds: how often HD had to redraw */
#endif
static void draw_frame(double cam_z, int with_player)
{
    uint32_t seed = g_seed;
    int pass;
    for (pass = 0; pass < 4; pass++) {
        g_seed = seed;
        gfx_clear(BLACK);
        draw_world(cam_z, with_player);
        if (!gfx_hd_settle(pass)) break;
    }
#ifdef ANR_TESTING
    g_hd_frames++;
    if (pass > 0) g_hd_redrawn++;
    if (pass >= 3) g_hd_fallback++;
    if (getenv("ANR_HDSTATS")) {
        FILE *f = fopen(getenv("ANR_HDSTATS"), "w");
        if (f) {
            int k;
            fprintf(f, "frames %ld redrawn %ld fallback %ld\ncovered by:", g_hd_frames, g_hd_redrawn, g_hd_fallback);
            for (k = 0; k < 128; k++) if (g_dbg_cover[k]) fprintf(f, " %c=%ld", k, g_dbg_cover[k]);
            fprintf(f, "\n");
            fclose(f);
        }
    }
#endif
}

static void render(void)
{
    draw_frame(R.dist - PLAYER_Z, 1);
    gfx_resolve(FIELD_ROW);
    draw_hud();
    scr_flush();
}

/* ------------------------------------------------------------------ */
/*  Physics                                                            */
/* ------------------------------------------------------------------ */
static void damage_car(double amount)
{
    if (R.wreck_t > 0) return;
    R.damage += amount;
    R.res->damage_taken += (int)(amount + 0.5);
    if (R.damage >= R.maxdmg) {
        R.damage = R.maxdmg;
        R.wreck_t = 2.4;
        R.speed = 0;
        R.res->wrecks++;
        big_msg("WRECKED!", 2.2, LRED);
        snd_sfx(SFX_CRASH);
        add_fx(R.dist, R.x, 0);
    }
}

static void player_physics(void)
{
    double pct = R.speed / MAX_SPEED, top, accel, dx;
    const Segment *sg = seg_at(R.dist);
    double grip = R.car->grip * (1 + 0.05 * R.prof->perks[PERK_STEADY]);
    double centri = 0.15 * (g_th->rain ? 1.25 : 1.0) * (1 - 0.08 * R.prof->perks[PERK_STEADY]);

    if (R.wreck_t > 0) {
        R.wreck_t -= DT;
        if (R.wreck_t <= 0) {
            R.damage = R.maxdmg / 2.0;
            if (fabs(R.x) > 0.9) R.x = R.x > 0 ? 0.6 : -0.6;
            hud_msg("Back in the race - repaired to half", ATTR(YELLOW, BLACK));
        }
        return;
    }

    top = MAX_SPEED * R.car->top;
    if (R.damage >= R.maxdmg * 0.7) top *= 0.9;
    accel = MAX_SPEED / 5.0 * R.car->accel;
    if (R.boost_t > 0) {
        top *= 1.3 + 0.15 * R.prof->perks[PERK_TURBO];
        accel *= 2.2;
        R.boost_t -= DT;
        R.nitro -= 40 * DT;
        if (R.nitro <= 0) { R.nitro = 0; R.boost_t = 0; }
    } else if (R.nitro < 100) {
        R.nitro += 3.5 * DT;
        if (R.nitro > 100) R.nitro = 100;
    }

    if (R.brake_t > 0) { R.speed -= MAX_SPEED * 1.3 * DT; R.brake_t -= DT; }
    else if (R.speed < top) { R.speed += accel * DT * (R.speed < top * 0.5 ? 1.3 : 1.0); if (R.speed > top) R.speed = top; }
    else R.speed -= MAX_SPEED * 0.6 * DT;                         /* coming off a boost */

    if (fabs(R.x) > 1.0) {                                         /* on the grass */
        if (R.speed > MAX_SPEED * 0.35) R.speed -= MAX_SPEED * 1.1 * DT;
    }
    if (R.speed < 0) R.speed = 0;

    pct = R.speed / MAX_SPEED;
    dx = DT * 2 * pct;
    if (R.steer_t > 0) { R.x += R.steer_dir * DT * 2.2 * (pct > 0.35 ? pct : 0.35) * grip; R.steer_t -= DT; }
    else if (R.pad_steer != 0) R.x += R.pad_steer * DT * 2.2 * (pct > 0.35 ? pct : 0.35) * grip;
    R.x -= dx * pct * sg->curve * centri;
    if (R.oil_t > 0) { R.x += (rndf() - 0.5) * 0.12; R.oil_t -= DT; }
    R.x = clampd(R.x, -2.6, 2.6);

    if (R.spin_t > 0) R.spin_t -= DT;
    if (R.shake_t > 0) R.shake_t -= DT;
    if (R.hit_cool > 0) R.hit_cool -= DT;
    if (R.fire_cool > 0) R.fire_cool -= DT;

    if (R.prof->perks[PERK_REPAIR] > 0 && R.damage > 0) {
        R.repair_acc += R.prof->perks[PERK_REPAIR] * 0.6 * DT;
        if (R.repair_acc >= 1) { R.damage -= 1; R.repair_acc -= 1; if (R.damage < 0) R.damage = 0; }
    }

    R.bg_off += sg->curve * pct * DT * 9;
    R.dist += R.speed * DT;
}

static void crash_scenery(void)
{
    int k, side;
    if (fabs(R.x) < 1.05 || R.hit_cool > 0 || R.wreck_t > 0) return;
    for (k = 0; k < 2; k++) {
        const Segment *sg = seg_at(R.dist + k * SEG_LEN);
        for (side = 0; side < 2; side++) {
            int sp = sg->spr[side];
            if (sp == 0xFF) continue;
            if (fabs(R.x - sg->off[side]) < CAR_HALF + spr_solid(sp)) {
                R.speed *= 0.15;
                R.x += R.x > 0 ? -0.25 : 0.25;
                R.spin_t = 0.8; R.shake_t = 0.4; R.hit_cool = 0.7;
                R.res->crashes++;
                hud_msg("CRASH!", ATTR(LRED, BLACK));
                snd_sfx(SFX_CRASH);
                add_fx(R.dist + SEG_LEN, sg->off[side], 0);
                damage_car(9);
                return;
            }
        }
    }
}

static void ai_physics(void)
{
    int i, j;
    for (i = 0; i < g_ncar; i++) {
        AiCar *c = &g_car[i];
        double target, rel;
        const Segment *sg = seg_at(c->dist);
        if (c->hit_cool > 0) c->hit_cool -= DT;
        if (c->traffic) {
            target = c->speed;
            c->lane_t -= DT;
            if (c->lane_t <= 0) {
                c->lane_t = 4 + rndf() * 6;
                if (rnd() % 3 == 0) c->target_x = lane_x((int)(rnd() % (unsigned)R.lanes), R.lanes);
            }
        } else {
            double gap = (c->dist - R.dist) / SEG_LEN;
            target = MAX_SPEED * (0.80 + 0.13 * R.ti->difficulty) * (0.93 + 0.11 * c->skill);
            target *= 1.0 - fabs(sg->curve) * 0.012;
            if (gap > 30) target *= 0.95;
            else if (gap < -20) target *= 1.05;
            if (c->finished) target *= 0.6;
            if (R.time_ms < 0) target = 0;
            c->lane_t -= DT;
            if (c->lane_t <= 0) {
                const Segment *ahead = seg_at(c->dist + 25 * SEG_LEN);
                c->lane_t = 2 + rndf() * 4;
                c->target_x = clampd(-ahead->curve * 0.12 + (rndf() - 0.5) * 1.0, -0.65, 0.65);
            }
            /* pull out to pass a slower car just ahead */
            for (j = -1; j < g_ncar; j++) {
                double ox = j < 0 ? R.x : g_car[j].x, od = j < 0 ? R.dist : g_car[j].dist;
                double ospeed = j < 0 ? R.speed : g_car[j].speed;
                if (j == i) continue;
                rel = wrap_rel(od - c->dist);
                if (rel > 0 && rel < SEG_LEN * 4 && fabs(ox - c->x) < 0.7 && ospeed < c->speed) {
                    c->target_x = ox > 0 ? ox - 0.8 : ox + 0.8;
                    c->target_x = clampd(c->target_x, -0.7, 0.7);
                    if (rel < SEG_LEN * 1.5) target = ospeed * 0.98;
                }
            }
            /* the rivals smack into things you leave on the road too */
        }
        if (c->spin > 0) { c->spin -= DT; target *= 0.3; }
        if (c->speed < target) c->speed += MAX_SPEED / 4.0 * DT; else c->speed -= MAX_SPEED / 2.5 * DT;
        if (c->speed < 0) c->speed = 0;
        if (fabs(c->target_x - c->x) > 0.01) c->x += (c->target_x > c->x ? 1 : -1) * fmin(fabs(c->target_x - c->x), 0.9 * DT);
        c->dist += c->speed * DT;

        if (!c->traffic && !c->finished && R.ti->laps > 0 && c->dist >= R.ti->laps * g_track_len) {
            int k, done = R.finished ? 1 : 0;
            for (k = 0; k < g_ncar; k++) if (g_car[k].finished) done++;
            c->finished = 1;
            c->rank = done + 1;
        }
        if (c->traffic) {
            rel = c->dist - R.dist;
            if (rel < -30 * SEG_LEN) spawn_traffic(c, 170 * SEG_LEN, 320 * SEG_LEN);
            else if (rel > 360 * SEG_LEN) spawn_traffic(c, -25 * SEG_LEN, -20 * SEG_LEN);
        }
    }
}

static void collide_cars(void)
{
    int i;
    if (R.wreck_t > 0) return;
    for (i = 0; i < g_ncar; i++) {
        AiCar *c = &g_car[i];
        double rel = wrap_rel(c->dist - R.dist), dxx = fabs(c->x - R.x);
        if (c->traffic) {                                  /* passing traffic: points */
            int ahead = rel > 0;
            if (c->ahead && !ahead && dxx < 2.0) {
                long pts = (10 + 5 * R.prof->perks[PERK_LUCKY]);
                R.combo = R.combo_t > 0 ? R.combo + 1 : 1;
                if (R.combo > 8) R.combo = 8;
                R.combo_t = 3.0;
                pts *= R.combo;
                if (dxx < 0.95) { pts += 25; hud_msg("CLOSE PASS! +25", ATTR(LMAGENTA, BLACK)); }
                R.score += pts * 10;
                R.res->passes++;
            }
            c->ahead = ahead;
        }
        if (dxx < CAR_HALF * 2 && fabs(rel) < CAR_LEN && c->hit_cool <= 0) {
            double hit = fabs(R.speed - c->speed) / MAX_SPEED;
            if (rel > 0) {                                 /* we ran into it */
                if (R.speed > c->speed) R.speed = c->speed * 0.85;
                c->speed += MAX_SPEED * 0.05;
            } else {                                       /* it ran into us */
                R.speed += MAX_SPEED * 0.05;
                c->speed *= 0.8;
            }
            if (c->x > R.x) { c->target_x = c->x + 0.25; R.x -= 0.12; }
            else            { c->target_x = c->x - 0.25; R.x += 0.12; }
            c->hit_cool = 0.6;
            R.shake_t = 0.3;
            R.res->crashes++;
            if (R.mode == MODE_HIGHWAY) R.combo = 0;
            add_fx(c->dist, (c->x + R.x) / 2, 0);
            snd_sfx(hit > 0.25 ? SFX_HURT : SFX_BUMP);
            damage_car(3 + hit * 14);
        }
    }
}

static void use_items(void)
{
    int i;
    for (i = 0; i < g_nitem; i++) {
        Item *it = &g_item[i];
        double rel;
        if (it->dead || it->taken_lap == R.lap) continue;
        rel = wrap_rel(it->dist - R.dist);
        if (rel < -SEG_LEN * 0.2 || rel > SEG_LEN * 0.9) continue;
        if (fabs(it->x - R.x) > (it->type == IT_OIL ? 0.55 : 0.42)) continue;
        if (R.wreck_t > 0) continue;
        if (R.mode == MODE_HIGHWAY) it->dead = 1; else it->taken_lap = R.lap;
        switch (it->type) {
            case IT_AMMO:   R.ammo = R.ammo_cap; hud_msg("AMMO RELOADED", ATTR(YELLOW, BLACK)); R.res->pickups++; snd_sfx(SFX_PICKUP); break;
            case IT_NITRO:  R.nitro = fmin(100, R.nitro + 50); hud_msg("NITRO +50", ATTR(LCYAN, BLACK)); R.res->pickups++; snd_sfx(SFX_PICKUP); break;
            case IT_REPAIR: R.damage = fmax(0, R.damage - R.maxdmg * 0.4); hud_msg("REPAIRED", ATTR(LGREEN, BLACK)); R.res->pickups++; snd_sfx(SFX_REPAIR); break;
            case IT_CASH:   R.res->cash += 100; R.score += 500; hud_msg("+$100", ATTR(LGREEN, BLACK)); R.res->pickups++; snd_sfx(SFX_CASH); break;
            case IT_CONE:   R.speed *= 0.85; damage_car(3); add_fx(it->dist, it->x, 0); hud_msg("Cone!", ATTR(BROWN, BLACK)); snd_sfx(SFX_BUMP); break;
            case IT_BARREL: R.speed *= 0.55; R.shake_t = 0.4; damage_car(10); add_fx(it->dist, it->x, 0); hud_msg("BARREL!", ATTR(LRED, BLACK)); snd_sfx(SFX_CRASH); break;
            case IT_OIL:    R.oil_t = 1.0; R.x += (rndf() - 0.5) * 0.6; hud_msg("OIL SLICK!", ATTR(DGRAY, BLACK)); snd_sfx(SFX_SKID); break;
        }
    }
}

static void fire(void)
{
    int i;
    if (R.ammo <= 0) { hud_msg("Out of ammo - grab a yellow box", ATTR(LRED, BLACK)); return; }
    if (R.fire_cool > 0 || R.wreck_t > 0) return;
    for (i = 0; i < MAX_BOLTS; i++) if (g_bolt[i].life <= 0) {
        g_bolt[i].dist = R.dist + SEG_LEN * 0.5;
        g_bolt[i].x = (float)R.x;
        g_bolt[i].life = 1.4f;
        R.ammo--;
        R.res->shots++;
        snd_sfx(SFX_FIRE);
        R.fire_cool = 0.22;
        return;
    }
}

static void bolts(void)
{
    int i, j;
    for (i = 0; i < MAX_BOLTS; i++) {
        Bolt *b = &g_bolt[i];
        if (b->life <= 0) continue;
        b->life -= (float)DT;
        b->dist += (R.speed + MAX_SPEED * 1.6) * DT;
        for (j = 0; j < g_ncar && b->life > 0; j++) {
            AiCar *c = &g_car[j];
            double rel = wrap_rel(c->dist - b->dist);
            if (fabs(rel) < SEG_LEN * 1.6 && fabs(c->x - b->x) < 0.42) {
                c->spin = 1.6;
                b->life = 0;
                R.res->hits++;
                R.score += R.mode == MODE_HIGHWAY ? 300 : 0;
                add_fx(c->dist, c->x, 0);
                hud_msg(c->traffic ? "HIT! +300" : "DIRECT HIT!", ATTR(YELLOW, BLACK));
                snd_sfx(SFX_HIT);
            }
        }
        for (j = 0; j < g_nitem && b->life > 0; j++) {
            Item *it = &g_item[j];
            double rel;
            if (it->dead || it->taken_lap == R.lap || (it->type != IT_CONE && it->type != IT_BARREL)) continue;
            rel = wrap_rel(it->dist - b->dist);
            if (fabs(rel) < SEG_LEN * 1.6 && fabs(it->x - b->x) < 0.42) {
                it->dead = 1;
                b->life = 0;
                R.res->hits++;
                R.score += 150;
                add_fx(it->dist, it->x, 0);
                snd_sfx(SFX_HIT);
            }
        }
    }
    for (i = 0; i < MAX_FX; i++) if (g_fx[i].t > 0) g_fx[i].t -= (float)DT;
}

/* ------------------------------------------------------------------ */
/*  Laps, checkpoints, finishing                                       */
/* ------------------------------------------------------------------ */
static void laps_and_clock(void)
{
    if (R.mode == MODE_HIGHWAY) {
        int check = (int)(fmod(R.dist, g_track_len) / SEG_LEN);
        int seg = seg_index(R.dist);
        R.clock_ms -= FRAME_MS;
        if (R.combo_t > 0) { R.combo_t -= DT; if (R.combo_t <= 0) R.combo = 0; }
        R.score += (long)(R.speed * DT / SEG_LEN * 2);
        if ((g_seg[seg].flags & (SEGF_CHECK | SEGF_START)) && seg != R.last_check && R.dist > SEG_LEN * 10) {
            long add = (long)(21000 - R.ti->difficulty * 5000);
            char b[32];
            R.clock_ms += add;
            R.last_check = seg;
            snprintf(b, sizeof b, "+%ld SEC", add / 1000);
            big_msg("CHECKPOINT", 1.5, YELLOW);
            snd_sfx(SFX_CHECK);
            hud_msg(b, ATTR(YELLOW, BLACK));
            R.score += 1000;
        }
        (void)check;
        if (R.clock_ms <= 0) {
            R.clock_ms = 0;
            if (!R.finished) { R.finished = 1; big_msg("TIME UP", 3, LRED); snd_jingle(0); }
        }
        return;
    }
    if (R.dist >= 0) {
        int done = (int)(R.dist / g_track_len);
        if (done > R.lap) {
            long lt = R.time_ms - R.lap_start_ms;
            R.last_lap = lt;
            if (!R.best_lap || lt < R.best_lap) R.best_lap = lt;
            R.lap_start_ms = R.time_ms;
            R.lap = done;
            if (R.lap >= R.ti->laps) {
                R.finish_pos = R.mode == MODE_GP ? gp_position() : 1;
                R.finished = 1;
                if (R.mode == MODE_GP) {
                    char b[24];
                    snprintf(b, sizeof b, R.finish_pos == 1 ? "YOU WIN!" : "FINISH P%d", R.finish_pos);
                    big_msg(b, 4, R.finish_pos <= 3 ? YELLOW : WHITE);
                    snd_jingle(R.finish_pos <= 3);
                } else { big_msg("FINISH!", 4, YELLOW); snd_jingle(1); }
            } else if (R.lap == R.ti->laps - 1) { big_msg("FINAL LAP", 2, LMAGENTA); snd_sfx(SFX_LAP); }
            else { char b[16]; snprintf(b, sizeof b, "LAP %d", R.lap + 1); big_msg(b, 1.5, WHITE); snd_sfx(SFX_LAP); }
            {
                char b[48], t[16];
                fmt_time(lt, t, sizeof t);
                snprintf(b, sizeof b, "Lap time %s%s", t, lt == R.best_lap ? "  (best)" : "");
                hud_msg(b, ATTR(LCYAN, BLACK));
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Input                                                              */
/* ------------------------------------------------------------------ */
static int ask_quit(void)
{
    int pad = pad_present();
    scr_box(24, 9, 32, 5, ATTR(WHITE, RED), "Quit race?");
    scr_fill(25, 10, 30, 3, ' ', ATTR(WHITE, RED));
    scr_put(27, 11, pad ? "Leave?  A: yes  B: no" : "Leave this race?  Y / N", ATTR(YELLOW, RED));
    scr_flush();
    for (;;) {
        int k, was = pad_mode(PAD_ASK);
        k = term_key(1000);
        pad_mode(was);
        if (!term_online()) return 1;
        if (pad && k == 'A') k = 'Y';                /* the button's letter, typed */
        if (pad && k == 'B') k = 'N';
        if (k == 'Y') return 1;
        if (k == 'N' || k == KEY_ESC || k == 'Q' || k == KEY_ENTER) { scr_invalidate(); return 0; }
    }
}

static int pause_race(void)
{
    scr_box(22, 8, 36, 7, ATTR(WHITE, BLUE), "Paused");
    scr_fill(23, 9, 34, 5, ' ', ATTR(WHITE, BLUE));
    scr_put(26, 10, "P or ENTER  keep racing", ATTR(WHITE, BLUE));
    scr_put(26, 12, "Q           quit the race", ATTR(WHITE, BLUE));
    if (pad_present()) scr_put(26, 13, "(A keeps racing, B quits)", ATTR(LCYAN, BLUE));
    scr_flush();
    for (;;) {
        int k, was = pad_mode(PAD_MENU);
        k = term_key(1000);
        pad_mode(was);
        if (!term_online()) return 1;
        if (k == 'P' || k == KEY_ENTER || k == ' ') { scr_invalidate(); return 0; }
        if (k == 'Q' || k == KEY_ESC) { if (ask_quit()) return 1; scr_box(22, 8, 36, 7, ATTR(WHITE, BLUE), "Paused"); scr_flush(); }
    }
}

#define STEER_TAP 0.14                  /* one key press steers for ~2 frames; repeats extend it */

#ifdef ANR_TESTING
/* test builds only: ANR_AUTOPILOT=1 drives the car, so a harness can run whole races */
static void autopilot(int racing)
{
    static int on = -1;
    const Segment *ahead;
    double want = 0;
    int i;
    if (on < 0) on = getenv("ANR_AUTOPILOT") != NULL;
    if (!on || !racing || R.wreck_t > 0) return;
    ahead = seg_at(R.dist + 6 * SEG_LEN);
    want = ahead->curve * 0.06;                      /* hug the inside a little */
    for (i = 0; i < g_ncar; i++) {                   /* dodge whatever is just ahead */
        double gap = g_car[i].dist - R.dist;
        if (gap > 0 && gap < 8 * SEG_LEN && fabs(g_car[i].x - R.x) < 0.6) want = g_car[i].x > 0 ? g_car[i].x - 0.8 : g_car[i].x + 0.8;
    }
    if (R.x < want - 0.08) { R.steer_dir = 1; R.steer_t = STEER_TAP; }
    else if (R.x > want + 0.08) { R.steer_dir = -1; R.steer_t = STEER_TAP; }
    if (fabs(ahead->curve) >= 5.5 && R.speed > MAX_SPEED * 0.9) R.brake_t = 0.1;
    if (R.ammo > 0 && R.fire_cool <= 0 && (rand() & 7) == 0) fire();
    if (R.nitro >= 90 && fabs(ahead->curve) < 1 && R.boost_t <= 0) { R.boost_t = 1.8; R.res->boosts++; snd_sfx(SFX_NITRO); }
}
#endif

/* the gamepad's buttons in a race; its stick steers and its triggers brake and boost */
static const PadKey PAD_KEYS[] = {
    { PAD_A, 'F' }, { PAD_X, ' ' }, { PAD_B, ' ' }, { PAD_RB, ' ' }, { PAD_START, 'P' }, { PAD_SELECT, 'Q' }, { 0, 0 }
};

static void nitro(void)
{
    if (R.boost_t <= 0 && R.nitro >= 15 && R.wreck_t <= 0) { R.boost_t = 1.8; R.res->boosts++; snd_sfx(SFX_NITRO); }
}

static void read_pad(int racing)
{
    static int pulled = 0;
    int pull = pad_right() > 0.5f;
    R.pad_steer = racing ? pad_x() : 0;
    if (!racing) return;
    if (pad_left() > 0.25f || pad_y() > 0.75f) R.brake_t = DT;
    if (pull && !pulled) nitro();
    pulled = pull;
}

/* returns 1 to quit */
static int read_keys(int racing)
{
    int k;
#ifdef ANR_TESTING
    autopilot(racing);
#endif
    while ((k = term_key(0)) != KEY_NONE) {
        if (k == KEY_LEFT || k == 'A' || k == '4') { R.steer_dir = -1; R.steer_t = STEER_TAP; }
        else if (k == KEY_RIGHT || k == 'D' || k == '6') { R.steer_dir = 1; R.steer_t = STEER_TAP; }
        else if (k == KEY_DOWN || k == 'S' || k == '2') R.brake_t = 0.25;
        else if (k == KEY_UP || k == 'W' || k == '8') R.brake_t = 0;      /* go: off the brake (the car accelerates on its own) */
        else if (racing && k == 'F') fire();
        else if (racing && (k == ' ' || k == 'N' || k == '0')) nitro();
        else if (k == 'P') { snd_engine(-1); if (pause_race()) return 1; }
        else if (k == 'V') {                         /* 16 / 256 / 24-bit color / HD */
            int c = caps_next_color(), was24 = term_24bit();
            if (R.prof) R.prof->colors = c;
            snd_engine(-1);
            caps_set_color(c);
            {
                char m[48];
                const char *why = c == COLOR_16 && was24 ? caps_hd_why_not() : NULL;      /* HD would have been next */
                snprintf(m, sizeof m, "Display: %s", caps_display_name());
                hud_msg(why ? why : m, ATTR(YELLOW, BLACK));
                if (why) R.msg_t = 5.0;
            }
        }
        else if (k == 'Q' || k == KEY_ESC) { snd_engine(-1); if (ask_quit()) return 1; }
    }
    read_pad(racing);
    return 0;
}

/* ------------------------------------------------------------------ */
/*  The race                                                           */
/* ------------------------------------------------------------------ */
static void frame_wait(uint64_t *next)
{
    uint64_t now = term_now();
    *next += FRAME_MS;
    if (*next > now) term_sleep((int)(*next - now));
    else if (now - *next > 500) *next = now;          /* fell far behind: don't sprint */
}

static RaceResult *s_res;                                /* the race being driven */
static void tally(RaceResult *res, int quit)
{
    res->quit = quit;
    res->finished = R.finished && !quit;
    res->time_ms = R.time_ms;
    res->best_lap_ms = R.best_lap;
    res->position = R.mode == MODE_GP ? (R.finished ? R.finish_pos : gp_position()) : 1;
    res->distance_m = (long)(R.dist / SEG_LEN * 5);
    if (R.mode == MODE_HIGHWAY) res->score = R.score;
    else res->score = (long)res->passes * 0 + res->hits * 50 + res->pickups * 100;
}
int race_cut(RaceResult *res)
{
    if (!s_res || !R.finished) return 0;
    *res = *s_res; tally(res, 0);
    s_res = NULL;
    return 1;
}
int race_run(int track, int mode, Profile *p, RaceResult *res)
{
    uint64_t next;
    int i, quit = 0;
    double after = 0;

    memset(res, 0, sizeof *res); s_res = res;
    g_low_detail = p && !p->detail;
    setup(track, mode, p, res);
    res->cars = mode == MODE_GP ? 8 : 1;
    scr_clear(ATTR(GRAY, BLACK));
    scr_invalidate();
    snd_music(mode == MODE_HIGHWAY || track % 2 ? MUS_RACE_B : MUS_RACE_A);
    snd_music_volume(65);                             /* under the engine */

    pad_play_keys(PAD_KEYS);
    pad_mode(PAD_PLAY);

    /* countdown on the grid */
    next = term_now();
    for (i = 3; i >= 0; i--) {
        int f;
        char b[8];
        snprintf(b, sizeof b, i ? "%d" : "GO!", i);
        big_msg(b, 1.0, i ? (i == 1 ? YELLOW : LRED) : LGREEN);
        snd_sfx(i ? SFX_BEEP : SFX_GO);
        for (f = 0; f < (i ? 1000 / FRAME_MS : 1); f++) {
            R.time_ms = -1;
            if (read_keys(0)) { quit = 1; break; }
            snd_engine(0);                            /* idling on the grid */
            snd_poll();
            render();
            frame_wait(&next);
            if (!term_online()) { res->hungup = 1; goto done; }
        }
        if (quit) break;
    }
    R.time_ms = 0;
    R.big_t = 0.8;

    while (!quit) {
        if (!term_online()) { res->hungup = 1; break; }
        if (read_keys(!R.finished)) { quit = 1; break; }
        if (!term_online()) { res->hungup = 1; break; }

        if (!R.finished) {
            player_physics();
            crash_scenery();
            use_items();
            if (R.mode == MODE_HIGHWAY) highway_items();
        } else {
            /* rolling to a stop after the line */
            R.speed -= MAX_SPEED * 0.5 * DT;
            if (R.speed < 0) R.speed = 0;
            R.dist += R.speed * DT;
            if (fabs(R.x) > 0.5) R.x += R.x > 0 ? -0.02 : 0.02;
            after += DT;
        }
        ai_physics();
        collide_cars();
        bolts();
        if (!R.finished) laps_and_clock();
        if (!R.finished) R.time_ms += FRAME_MS;

        if (R.mode == MODE_TT && R.r_dist && R.r_n < GHOST_MAX && !R.finished) {
            R.r_dist[R.r_n] = (float)R.dist; R.r_x[R.r_n] = (float)R.x; R.r_n++;
        }
        if (R.big_t > 0) R.big_t -= DT;
        if (R.msg_t > 0) R.msg_t -= DT;
        R.frames++;
        snd_engine(R.wreck_t > 0 ? 0 : R.speed / MAX_SPEED);
        if (!R.finished && fabs(R.x) > 1.0 && R.speed > MAX_SPEED * 0.3 && R.frames % 6 == 0) snd_sfx(SFX_SKID);   /* on the grass */
        snd_poll();
        render();
        frame_wait(&next);
        if (R.finished && after > 3.5) break;
    }

done:
    pad_mode(PAD_MENU);
    snd_engine(-1);
    snd_music_volume(100);
    tally(res, quit && !R.finished);                       /* Q after the line is only impatience */
    s_res = NULL;
    if (mode == MODE_TT && res->finished && R.r_dist && R.r_n > 0) {
        if (!p->best_time[track] || res->time_ms < p->best_time[track])
            ghost_save(track, p->name, R.r_dist, R.r_x, R.r_n);
    }
    free(R.g_dist); free(R.g_x); free(R.r_dist); free(R.r_x);
    R.g_dist = R.g_x = R.r_dist = R.r_x = NULL;
    return !res->hungup;
}

/* ------------------------------------------------------------------ */
/*  A still frame for the menus                                        */
/* ------------------------------------------------------------------ */
void race_preview(int track, double z, int with_cars)
{
    static Profile dummy;
    memset(&R, 0, sizeof R);
    g_low_detail = 0;
    R.ti = &g_tracks[track];
    R.lanes = R.ti->lanes;
    R.prof = &dummy;
    dummy.detail = 1;
    g_th = &g_themes[R.ti->theme];
    g_rich = &RICH[R.ti->theme];
    track_build(track);
    sky_prepare(g_th->skyline, 1234u + (uint32_t)track);
    g_ncar = 0; g_nitem = 0;
    memset(g_bolt, 0, sizeof g_bolt);
    memset(g_fx, 0, sizeof g_fx);
    R.lap = -2;
    if (with_cars) {
        int i;
        for (i = 0; i < 3; i++) {
            AiCar *c = &g_car[g_ncar++];
            memset(c, 0, sizeof *c);
            c->dist = z + PLAYER_Z + (6 + i * 7) * SEG_LEN;
            c->x = i == 1 ? 0.5 : (i ? -0.4 : -0.1);
            c->c1 = RIVALS[i].c1; c->c2 = RIVALS[i].c2; c->c3 = RIVALS[i].c3;
        }
    }
    R.dist = z + PLAYER_Z;
    R.bg_off = z / SEG_LEN * 0.3;
    draw_frame(z, 0);
}

int race_standings(char names[][24], unsigned char colors[], int max)
{
    int order[MAX_CARS + 1], n = 0, i, j;
    double key[MAX_CARS + 1];
    for (i = 0; i <= g_ncar && n < MAX_CARS + 1; i++) {
        if (i < g_ncar && g_car[i].traffic) continue;
        order[n] = i;
        if (i == g_ncar) key[n] = R.finished ? 1e12 - R.finish_pos : R.dist;
        else key[n] = g_car[i].finished ? 1e12 - g_car[i].rank : g_car[i].dist;
        n++;
    }
    /* finished cars by rank (rank counts the player), then the rest by distance */
    for (i = 0; i < n; i++)
        for (j = i + 1; j < n; j++)
            if (key[j] > key[i]) { double tk = key[i]; int to = order[i]; key[i] = key[j]; order[i] = order[j]; key[j] = tk; order[j] = to; }
    for (i = 0; i < n && i < max; i++) {
        if (order[i] == g_ncar) { snprintf(names[i], 24, "YOU"); colors[i] = R.car ? R.car->c_main : WHITE; }
        else { snprintf(names[i], 24, "%s", g_car[order[i]].name ? g_car[order[i]].name : "?"); colors[i] = g_car[order[i]].c1; }
    }
    return i;
}

void race_draw_car(int car, int cx, int bottom_y, int frame)
{
    const CarInfo *c = &g_cars[car];
    gfx_player_car(car, cx, bottom_y, 0, c->c_main, c->c_dark, c->c_trim, 0, 0, 0, frame);
}
