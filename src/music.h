/* ANetRACE -- the soundtrack (src/music_data.c, made by tools/make_music.py) */
#ifndef ANR_MUSIC_H
#define ANR_MUSIC_H

#include <stddef.h>

typedef struct { const char *file; const unsigned char *data; size_t size; long ms; } MusicTrack;   /* ms: one time through */

/* MUS_TITLE, MUS_RACE_A, MUS_RACE_B, MUS_RESULTS (snd.h); NULL for anything else */
const MusicTrack *music_track(int track);

#endif
