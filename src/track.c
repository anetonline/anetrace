/* ANetRACE -- tracks and themes. See track.h. */
#include "track.h"
#include "gfx.h"
#include "term.h"
#include <math.h>
#include <string.h>

Segment g_seg[MAX_SEGS];
int     g_nseg;
double  g_track_len;

enum { TH_NEON, TH_NEON_CYAN, TH_DESERT, TH_FOREST, TH_RAINCITY, TH_DAY, TH_NIGHTRAIN, TH_MAINFRAME };

const Theme g_themes[] = {
    /* name        sky (top .. horizon)                 obj      sun hi / lo         skyline     line   lit */
    { "Neon",      { BLACK, BLACK, BLUE, MAGENTA },      SKY_SUN, YELLOW, LMAGENTA,  LINE_CITY,  DGRAY, YELLOW,
      { BLACK, BLUE }, { DGRAY, DGRAY }, { LMAGENTA, LCYAN }, WHITE, 0, 0, 0,
      { SPR_PYLON, SPR_PALM, SPR_BILLBOARD, SPR_PYLON } },
    { "Neon Cyan", { BLACK, BLACK, BLUE, CYAN },         SKY_SUN, LCYAN, LBLUE,      LINE_CITY,  DGRAY, LCYAN,
      { BLACK, BLUE }, { DGRAY, DGRAY }, { LCYAN, WHITE }, WHITE, 0, 0, 0,
      { SPR_LAMP, SPR_PALM, SPR_BILLBOARD, SPR_PYLON } },
    { "Desert",    { BLUE, MAGENTA, RED, BROWN },        SKY_SUN, YELLOW, LRED,      LINE_MESAS, RED, RED,
      { BROWN, YELLOW }, { DGRAY, DGRAY }, { LRED, WHITE }, YELLOW, 0, 0, 0,
      { SPR_CACTUS, SPR_ROCK, SPR_CACTUS, SPR_BILLBOARD } },
    { "Forest",    { BLACK, BLACK, BLUE, BLUE },         SKY_MOON, WHITE, GRAY,      LINE_PINES, BLACK, BLACK,
      { GREEN, BLACK }, { DGRAY, DGRAY }, { WHITE, LRED }, WHITE, 70, DGRAY, 0,
      { SPR_PINE, SPR_PINE, SPR_ROCK, SPR_PINE } },
    { "Rain City", { BLACK, BLACK, DGRAY, BLUE },        SKY_NONE, 0, 0,             LINE_CITY,  DGRAY, YELLOW,
      { BLACK, DGRAY }, { DGRAY, DGRAY }, { YELLOW, BLACK }, WHITE, 0, 0, 1,
      { SPR_TOWER, SPR_LAMP, SPR_BILLBOARD, SPR_TOWER } },
    { "Day",       { BLUE, BLUE, LBLUE, LCYAN },         SKY_SUN, YELLOW, WHITE,     LINE_HILLS, GREEN, GREEN,
      { GREEN, LGREEN }, { DGRAY, DGRAY }, { LRED, WHITE }, WHITE, 0, 0, 0,
      { SPR_PALM, SPR_BILLBOARD, SPR_LAMP, SPR_ROCK } },
    { "Night Rain",{ BLACK, BLACK, BLUE, DGRAY },        SKY_NONE, 0, 0,             LINE_CITY,  DGRAY, LCYAN,
      { BLACK, BLUE }, { DGRAY, DGRAY }, { LRED, WHITE }, YELLOW, 0, 0, 1,
      { SPR_LAMP, SPR_TOWER, SPR_LAMP, SPR_BILLBOARD } },
    { "Mainframe", { BLACK, BLACK, BLACK, GREEN },       SKY_NONE, 0, 0,             LINE_GRID,  GREEN, LGREEN,
      { BLACK, GREEN }, { DGRAY, DGRAY }, { LGREEN, GREEN }, LGREEN, 0, 0, 0,
      { SPR_DATAPOST, SPR_PYLON, SPR_DATAPOST, SPR_TOWER } },
};

const TrackInfo g_tracks[TRACK_COUNT] = {
    { "neon-1",           "Neon Loop",           "A friendly loop under a synthwave sun.",
      TH_NEON,       KIND_CIRCUIT, 3,  1, 0.30f, 3, 0 },
    { "cyber-highway",    "Cyber Highway",       "Daylight freeway run. Beat the clock, weave the traffic.",
      TH_DAY,        KIND_HIGHWAY, 4,  1, 0.40f, 0, 1 },
    { "neon-2",           "Neon Circuit",        "Faster, tighter: S-bends and a big sweeper.",
      TH_NEON_CYAN,  KIND_CIRCUIT, 3,  3, 0.50f, 3, 2 },
    { "chrome-canyon",    "Chrome Canyon",       "Sunset desert with blind crests. Lift off at the top.",
      TH_DESERT,     KIND_CIRCUIT, 3,  5, 0.60f, 3, 3 },
    { "midnight-express", "Midnight Expressway", "Wet night freeway. Less grip, more traffic.",
      TH_NIGHTRAIN,  KIND_HIGHWAY, 4,  6, 0.70f, 0, 4 },
    { "shadow-pines",     "Shadow Pines",        "Twisting forest road in thick fog. Trust the signs.",
      TH_FOREST,     KIND_CIRCUIT, 3,  7, 0.75f, 3, 5 },
    { "digital-rush",     "Digital Rush",        "Rain-soaked city circuit, four lanes of chaos.",
      TH_RAINCITY,   KIND_CIRCUIT, 4,  9, 0.90f, 3, 6 },
    { "the-mainframe",    "The Mainframe",       "Race the Sysop inside the machine. The final boss.",
      TH_MAINFRAME,  KIND_CIRCUIT, 3, 12, 1.00f, 3, 7 },
};

/* A section eases into its curve over `enter` segments, holds it for
 * `hold`, eases out over `leave`; the road climbs `hill` segment lengths
 * over the whole section.  Every layout's hills add up to zero. */
typedef struct { short enter, hold, leave; float curve, hill; } Section;
#define END { -1, 0, 0, 0, 0 }

static const Section L_NEON1[] = {
    {0,100,0, 0,0}, {30,80,30, 2,0}, {0,60,0, 0,20}, {30,100,30, -3,-20}, {0,80,0, 0,0},
    {40,120,40, 4,30}, {0,60,0, 0,-30}, {30,60,30, -2,0}, {30,60,30, 2,10}, {0,100,0, 0,-10},
    {40,120,40, -4,0}, {0,80,0, 0,0}, END };
static const Section L_CYBERHWY[] = {
    {0,150,0, 0,0}, {60,200,60, 2,0}, {0,100,0, 0,40}, {0,100,0, 0,-40}, {60,200,60, -3,0},
    {0,200,0, 0,0}, {60,160,60, 3,30}, {0,100,0, 0,-30}, {60,200,60, -2,20}, {0,150,0, 0,-20},
    {60,200,60, 3,0}, {0,200,0, 0,0}, {60,160,60, -3,40}, {0,120,0, 0,-40}, {0,150,0, 0,0}, END };
static const Section L_NEON2[] = {
    {0,80,0, 0,0}, {25,60,25, 4,0}, {20,40,20, -4,0}, {0,60,0, 0,40}, {0,60,0, 0,-40},
    {40,140,40, 3,0}, {0,100,0, 0,20}, {30,60,30, -5,-20}, {20,40,20, 5,0}, {20,40,20, -5,0},
    {0,120,0, 0,0}, {40,160,40, 4,30}, {0,80,0, 0,-30}, {30,100,30, -3,0}, {0,60,0, 0,0}, END };
static const Section L_CANYON[] = {
    {0,80,0, 0,0}, {0,50,0, 0,60}, {0,50,0, 0,-60}, {30,90,30, 5,0}, {0,40,0, 0,40},
    {30,90,30, -5,-40}, {0,120,0, 0,0}, {30,60,30, 6,20}, {30,60,30, -6,-20}, {0,40,0, 0,50},
    {0,40,0, 0,-50}, {40,180,40, 3,0}, {0,100,0, 0,0}, {30,80,30, -4,30}, {0,60,0, 0,-30}, END };
static const Section L_MIDNIGHT[] = {
    {0,120,0, 0,0}, {50,150,50, -3,0}, {0,80,0, 0,50}, {50,150,50, 4,-50}, {0,160,0, 0,0},
    {40,100,40, -4,30}, {40,100,40, 4,-30}, {0,200,0, 0,0}, {60,180,60, 3,40}, {0,120,0, 0,-40},
    {50,150,50, -4,0}, {0,150,0, 0,20}, {40,120,40, 3,-20}, {0,150,0, 0,0}, END };
static const Section L_PINES[] = {
    {0,60,0, 0,0}, {20,50,20, -5,0}, {20,50,20, 5,10}, {20,50,20, -6,-10}, {0,80,0, 0,30},
    {40,100,40, 4,-30}, {20,40,20, -6,0}, {20,40,20, 6,0}, {0,100,0, 0,20}, {30,120,30, -4,-20},
    {20,60,20, 5,0}, {0,80,0, 0,0}, {30,60,30, -5,25}, {30,60,30, 5,-25}, {0,60,0, 0,0}, END };
static const Section L_RUSH[] = {
    {0,80,0, 0,0}, {20,40,20, 6,0}, {20,40,20, -6,0}, {0,40,0, 0,50}, {0,40,0, 0,-50},
    {30,120,30, -5,0}, {0,120,0, 0,30}, {20,40,20, 6,-30}, {20,40,20, -6,0}, {20,40,20, 6,0},
    {0,60,0, 0,40}, {0,60,0, 0,-40}, {40,140,40, 5,20}, {30,60,30, -6,-20}, {0,160,0, 0,0},
    {30,80,30, 4,0}, {0,60,0, 0,0}, END };
static const Section L_MAINFRAME[] = {
    {0,100,0, 0,0}, {20,60,20, -6,40}, {0,40,0, 0,-40}, {20,40,20, 6,0}, {20,40,20, -6,0},
    {0,120,0, 0,60}, {0,60,0, 0,-60}, {30,140,30, 5,0}, {20,40,20, -6,20}, {20,40,20, 6,-20},
    {0,80,0, 0,0}, {40,160,40, -4,30}, {0,60,0, 0,-30}, {20,60,20, 6,0}, {0,100,0, 0,0}, END };

static const Section *const LAYOUTS[TRACK_COUNT] = {
    L_NEON1, L_CYBERHWY, L_NEON2, L_CANYON, L_MIDNIGHT, L_PINES, L_RUSH, L_MAINFRAME
};

static double ease_in(double a, double b, double p)     { return a + (b - a) * p * p; }
static double ease_out(double a, double b, double p)    { return a + (b - a) * (1 - (1 - p) * (1 - p)); }
static double ease_in_out(double a, double b, double p) { return a + (b - a) * (-cos(p * 3.14159265) / 2 + 0.5); }

static void add_seg(float curve, float y)
{
    Segment *s;
    if (g_nseg >= MAX_SEGS) return;
    s = &g_seg[g_nseg++];
    memset(s, 0, sizeof *s);
    s->curve = curve;
    s->y = y;
    s->spr[0] = s->spr[1] = 0xFF;
}

static uint32_t g_rng;
static uint32_t rnd(void) { g_rng = g_rng * 1103515245u + 12345u; return (g_rng >> 16) & 0x7FFF; }
static double   rndf(void) { return rnd() / 32768.0; }

void track_build(int t)
{
    const TrackInfo *ti = &g_tracks[t];
    const Theme *th = &g_themes[ti->theme];
    const Section *sec;
    double y = 0;
    int i, step;

    g_nseg = 0;
    for (sec = LAYOUTS[ti->layout]; sec->enter >= 0; sec++) {
        int total = sec->enter + sec->hold + sec->leave, n = 0;
        double y0 = y, y1 = y + sec->hill * SEG_LEN;
        for (i = 0; i < sec->enter; i++, n++)
            add_seg((float)ease_in(0, sec->curve, (double)i / sec->enter), (float)ease_in_out(y0, y1, (double)n / total));
        for (i = 0; i < sec->hold; i++, n++)
            add_seg(sec->curve, (float)ease_in_out(y0, y1, (double)n / total));
        for (i = 0; i < sec->leave; i++, n++)
            add_seg((float)ease_out(sec->curve, 0, (double)i / sec->leave), (float)ease_in_out(y0, y1, (double)n / total));
        y = y1;
    }
    g_track_len = g_nseg * SEG_LEN;

    /* scenery: the same for every race on a track */
    g_rng = 0x5EED0000u + (uint32_t)t * 7919u;
    step = th->fog ? 5 : 7;
    for (i = 8; i < g_nseg; i += step) {
        int side;
        for (side = 0; side < 2; side++) {
            int pick;
            if (rnd() % 3 == 0) continue;
            pick = th->scenery[rnd() % 4];
            if (pick == SPR_BILLBOARD && rnd() % 3) pick = th->scenery[0];
            g_seg[i].spr[side] = (uint8_t)pick;
            g_seg[i].off[side] = (float)((side ? 1 : -1) * (1.35 + rndf() * 1.8));
        }
    }
    /* chevron signs on the outside of the sharper bends */
    for (i = 1; i < g_nseg; i++) {
        float c = g_seg[i].curve, pc = g_seg[i - 1].curve;
        if (fabsf(c) >= 3.5f && fabsf(pc) < 3.5f) {
            int k;
            for (k = 0; k < 5; k++) {                       /* five signs leading into it */
                int idx = i - 24 + k * 6;
                Segment *s;
                int side = c > 0 ? 0 : 1;                    /* right bend: signs on the left */
                if (idx < 2 || idx >= g_nseg) continue;
                s = &g_seg[idx];
                s->spr[side] = (uint8_t)(c > 0 ? SPR_SIGN_R : SPR_SIGN_L);
                s->off[side] = side ? 1.25f : -1.25f;
            }
        }
    }
    /* gantries */
    g_seg[0].flags |= SEGF_START;
    g_seg[0].spr[0] = g_seg[0].spr[1] = 0xFF;
    if (ti->kind == KIND_HIGHWAY)
        for (i = 520; i < g_nseg - 100; i += 520) { g_seg[i].flags |= SEGF_CHECK; g_seg[i].spr[0] = g_seg[i].spr[1] = 0xFF; }
}

int track_find(const char *id)
{
    int i;
    for (i = 0; i < TRACK_COUNT; i++) if (!strcmp(g_tracks[i].id, id)) return i;
    return -1;
}

const Segment *seg_at(double z)
{
    long n;
    z = fmod(z, g_track_len);
    if (z < 0) z += g_track_len;
    n = (long)(z / SEG_LEN);
    if (n >= g_nseg) n = g_nseg - 1;
    return &g_seg[n];
}

double track_height(double z)
{
    long n, m;
    double f;
    z = fmod(z, g_track_len);
    if (z < 0) z += g_track_len;
    n = (long)(z / SEG_LEN);
    if (n >= g_nseg) n = g_nseg - 1;
    m = (n + 1) % g_nseg;
    f = (z - n * SEG_LEN) / SEG_LEN;
    return g_seg[n].y + (g_seg[m].y - g_seg[n].y) * f;
}
