/* ANetRACE -- tracks, themes and the segment list the renderer projects. */
#ifndef ANR_TRACK_H
#define ANR_TRACK_H

#include <stdint.h>

#define SEG_LEN     200.0               /* world units per segment */
#define ROAD_W      900.0               /* half the road width, world units */
#define MAX_SEGS    4800

enum { KIND_CIRCUIT, KIND_HIGHWAY };
enum { SKY_NONE, SKY_SUN, SKY_MOON };
enum { LINE_NONE, LINE_CITY, LINE_MESAS, LINE_PINES, LINE_HILLS, LINE_GRID };

typedef struct {
    const char *name;
    uint8_t sky[4];                     /* top .. horizon */
    int     sky_obj;                    /* SKY_* */
    uint8_t sun_hi, sun_lo;             /* sun / moon colors */
    int     skyline;                    /* LINE_* */
    uint8_t line_c, line_lit;           /* skyline color, lit windows */
    uint8_t ground[2], road[2], rumble[2], lane;
    int     fog;                        /* segments of clear view; 0 = none */
    uint8_t fog_c;
    int     rain;
    uint8_t scenery[4];                 /* SPR_* used beside the road */
} Theme;

typedef struct {
    float   curve;                      /* sideways bend per segment */
    float   y;                          /* height at the near edge */
    uint8_t spr[2];                     /* scenery left/right, 0xFF none */
    float   off[2];                     /* their x, in road half-widths */
    uint8_t flags;
} Segment;
#define SEGF_START     1                /* start / finish gantry */
#define SEGF_CHECK     2                /* highway checkpoint gantry */

typedef struct {
    const char *id;                     /* file names; the old JS game's ids are kept */
    const char *name;
    const char *blurb;
    int  theme;
    int  kind;
    int  lanes;
    int  level_req;
    float difficulty;                   /* 0.3 easy .. 1.0 hardest */
    int  laps;                          /* circuits */
    int  layout;                        /* index into the section tables */
} TrackInfo;

#define TRACK_COUNT 8
extern const TrackInfo g_tracks[TRACK_COUNT];
extern const Theme     g_themes[];

/* the built track */
extern Segment g_seg[MAX_SEGS];
extern int     g_nseg;
extern double  g_track_len;             /* g_nseg * SEG_LEN */

void   track_build(int track);
int    track_find(const char *id);      /* -1 if unknown */
const Segment *seg_at(double z);        /* wraps */
double track_height(double z);          /* interpolated road height */

#endif
