/* ANetRACE -- sound effects, the engine, and music.  Like everything else
 * here, only for a terminal that says it can:
 *
 *   SyncTERM, cache working, audio APCs   synthesized effects, and an engine
 *   (SyncTERM 1.10 and later)             note that loops and follows the
 *                                         car's speed
 *   SyncTERM 2.0 with MIDI                + music (menus, two race tracks,
 *                                         results)
 *   any other SyncTERM                    "ANSI music" beeps: countdown,
 *                                         laps, win / lose tunes
 *
 * Every other terminal is sent none of it.  SyncTERM reference: docs/cterm.adoc
 * (Audio APCs, "ANSI" Music). */
#ifndef ANR_SND_H
#define ANR_SND_H

enum {
    SFX_CLICK, SFX_BEEP, SFX_GO, SFX_CRASH, SFX_BUMP, SFX_PICKUP, SFX_CASH, SFX_NITRO,
    SFX_FIRE, SFX_HIT, SFX_HURT, SFX_LAP, SFX_CHECK, SFX_SKID, SFX_BUY, SFX_REPAIR, SFX_COUNT
};
enum { MUS_NONE, MUS_TITLE, MUS_RACE_A, MUS_RACE_B, MUS_RESULTS, MUS_COUNT };

typedef struct { int sound, engine, music; } SndPrefs;
extern SndPrefs g_snd;           /* the player's settings (profile) */

void snd_start(void);            /* after caps_detect(): load the patches */
void snd_stop(void);             /* fade out, put the terminal back */
void snd_apply(void);            /* after a setting changed */
int  snd_kind(void);             /* 0 none, 1 ANSI music beeps, 2 synthesized */
int  snd_music_ok(void);         /* the terminal can play the music */
void snd_sfx(int id);
void snd_jingle(int win);        /* a short tune: win / lose */
void snd_music(int track);       /* MUS_*; MUS_NONE stops; the same track keeps playing */
void snd_music_volume(int pct);  /* quieter under the engine while racing */
void snd_engine(double load);    /* 0 idle .. 1 flat out (1.35 boosting); < 0 off */
void snd_poll(void);             /* between frames: loops the music */
const char *snd_describe(void);  /* for the options screen */

#endif
