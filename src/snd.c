/* ANetRACE -- sound.  See snd.h.  Every string here was checked against
 * SyncTERM's docs/cterm.adoc (Audio APCs, "ANSI" Music). */
#include "snd.h"
#include "caps.h"
#include "term.h"
#include "music.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SndPrefs g_snd = { 1, 1, 1 };

#define APC "\x1b_SyncTERM:"
#define ST  "\x1b\\"

static int s_started = 0, s_synth = 0, s_ansi = 0, s_midi = 0;
static int s_track = MUS_NONE, s_uploaded[MUS_COUNT], s_seen_events = 0, s_music_vol = 100;
static uint64_t s_flushed_at = 0;        /* our own Flush: its "went idle" is expected */
static uint64_t s_next_due = 0;           /* when the copy playing now ends: queue another then */
static int s_chan = 0, s_temp = 0;
static int s_eng = -1;                    /* the engine note playing (-1 none) */
static uint64_t s_eng_at = 0;

/* Audio APCs arrived in SyncTERM 1.10, CTerm revision 1.329; 2.0 is 2.x.
 * Like every APC they need SyncTERM's cache to work. */
static int has_audio_apc(void)
{
    return g_caps.cterm && caps_cache_ok() && (g_caps.rev_major >= 2 || (g_caps.rev_major == 1 && g_caps.rev_minor >= 329));
}

int snd_kind(void) { return !g_snd.sound ? 0 : s_synth ? 2 : s_ansi ? 1 : 0; }
int snd_music_ok(void) { return s_midi; }

const char *snd_describe(void)
{
    if (s_synth) return s_midi ? "synthesized sound, engine, MIDI music" : "synthesized sound and engine (no MIDI here)";
    if (s_ansi) return "ANSI music beeps";
    return "none on this terminal";
}

/* ------------------------------------------------------------------ */
/*  Effects                                                            */
/* ------------------------------------------------------------------ */
/* Slots 1..SFX_COUNT hold the masters; a sound plays a copy (Queue empties
 * the slot it plays) from slots 100-163, on channels 2-9 in turn so short
 * sounds overlap instead of waiting in one channel's queue.  Channel 10:
 * jingles; 15: the engine. */
typedef struct { const char *wave; int hz, ms, vol; } Patch;
static const Patch PATCHES[SFX_COUNT] = {
    { "SIN",           1319,  25, 25 },   /* click */
    { "SQ",             440, 160, 32 },   /* countdown beep */
    { "SQ",             880, 480, 36 },   /* go */
    { "SINE_SAW_CHORD",  55, 520, 75 },   /* crash */
    { "SQ",             110, 110, 40 },   /* bump */
    { "SINE_HARM",      988, 150, 40 },   /* pickup */
    { "SINE_HARM",     1568, 130, 40 },   /* cash */
    { "SINE_SAW",       165, 520, 42 },   /* nitro */
    { "SQ",            1760,  55, 26 },   /* fire */
    { "SINE_SAW_CHORD", 196, 180, 50 },   /* hit a rival */
    { "SQ",              82, 260, 50 },   /* hit */
    { "SINE_HARM",     1047, 260, 45 },   /* lap */
    { "SINE_HARM",      784, 170, 38 },   /* checkpoint */
    { "SAW",            330, 120, 16 },   /* skid */
    { "SINE_SAW_HARM", 1047, 240, 45 },   /* buy */
    { "SINE_HARM",      523, 300, 40 },   /* repair */
};
#define ENGINE_SLOT 200
#define ENGINE_N 12
#define ENGINE_CHAN 15

static void synth(int slot, const char *wave, int hz, const char *dur)
{
    char b[160];
    snprintf(b, sizeof b, APC "A;Synth;S=%d;W=%s;F=%d;T=%s" ST, slot, wave, hz, dur);
    term_ctl(b);
}

static void play_slot(int slot, int vol)
{
    char b[220];
    int temp = 100 + (s_temp++ % 64), chan = 2 + (s_chan++ % 8);
    snprintf(b, sizeof b, APC "A;Copy;S=%d;D=%d" ST APC "A;Queue;C=%d;S=%d;I=3;O=25;V=%d" ST, slot, temp, chan, temp, vol);
    term_ctl(b);
}

/* "ANSI" music: CSI | <music> SO, then SI to undo SO on terminals that
 * don't play it (the CTerm manual's own advice).  MB: background. */
static void ansi_music(const char *tune)
{
    char b[200];
    snprintf(b, sizeof b, "\x1b[|MB%s\x0e\x0f", tune);
    term_ctl(b);
}

void snd_sfx(int id)
{
    if (!s_started || !g_snd.sound || id < 0 || id >= SFX_COUNT) return;
    if (s_synth) { play_slot(1 + id, PATCHES[id].vol); return; }
    if (s_ansi) {                             /* beeps for the moments that matter */
        if (id == SFX_BEEP) ansi_music("T200L16O4A");
        else if (id == SFX_GO) ansi_music("T200L8O5A");
        else if (id == SFX_LAP) ansi_music("T200L32O5CEG");
    }
}

void snd_jingle(int win)
{
    if (!s_started || !g_snd.sound) return;
    if (s_synth) {
        static const int up[5] = { 523, 659, 784, 1047, 1319 }, down[4] = { 392, 330, 262, 196 };
        int i;
        char b[200], dur[16];
        for (i = 0; i < (win ? 5 : 4); i++) {      /* queued on one channel, so the notes follow each other */
            snprintf(dur, sizeof dur, "%d", win ? (i == 4 ? 520 : 130) : 230);
            synth(170 + i, win ? "SINE_HARM" : "SINE_SAW", win ? up[i] : down[i], dur);
            snprintf(b, sizeof b, APC "A;Queue;C=10;S=%d;I=3;O=30;V=%d" ST, 170 + i, win ? 45 : 40);
            term_ctl(b);
        }
    } else if (s_ansi) ansi_music(win ? "T180L16O4CEG>C8.<G>C2" : "T120L8O3GE-C<G2");
}

/* ------------------------------------------------------------------ */
/*  The engine                                                         */
/* ------------------------------------------------------------------ */
/* Twelve notes from idle to redline, each a whole number of periods long so
 * it loops without a click.  A new note crossfades in (X) and ends the
 * previous loop; nothing is sent while the note stays the same. */
static int engine_hz(int k) { return 46 + k * 9; }

void snd_engine(double load)
{
    char b[260];
    int k;
    if (!s_started || !s_synth) return;
    if (load < 0 || !g_snd.sound || !g_snd.engine) {
        if (s_eng >= 0) { term_ctl(APC "A;Flush;C=15;O=180" ST); s_eng = -1; }
        return;
    }
    k = (int)(load / 1.35 * (ENGINE_N - 1) + 0.5);       /* flat out is 8 of 11; boost goes higher */
    if (k < 0) k = 0;
    if (k >= ENGINE_N) k = ENGINE_N - 1;
    if (k == s_eng) return;
    if (s_eng >= 0 && term_now() - s_eng_at < 90 && abs(k - s_eng) < 3) return;   /* not every frame */
    {
        int temp = 230 + (s_temp % 20);
        s_temp++;
        snprintf(b, sizeof b, APC "A;Copy;S=%d;D=%d" ST APC "A;Queue;C=%d;S=%d;L;X;I=%d;V=%d" ST,
                 ENGINE_SLOT + k, temp, ENGINE_CHAN, temp, s_eng < 0 ? 120 : 70, 14 + k);
        term_ctl(b);
    }
    s_eng = k;
    s_eng_at = term_now();
}

/* ------------------------------------------------------------------ */
/*  Music (SyncTERM 2.0 MIDI)                                          */
/* ------------------------------------------------------------------ */
static void b64(const unsigned char *in, size_t n, char *out)
{
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    size_t i, o = 0;
    for (i = 0; i + 2 < n; i += 3) {
        out[o++] = T[in[i] >> 2]; out[o++] = T[((in[i] & 3) << 4) | (in[i + 1] >> 4)];
        out[o++] = T[((in[i + 1] & 15) << 2) | (in[i + 2] >> 6)]; out[o++] = T[in[i + 2] & 63];
    }
    if (n - i == 1) { out[o++] = T[in[i] >> 2]; out[o++] = T[(in[i] & 3) << 4]; out[o++] = '='; out[o++] = '='; }
    else if (n - i == 2) { out[o++] = T[in[i] >> 2]; out[o++] = T[((in[i] & 3) << 4) | (in[i + 1] >> 4)]; out[o++] = T[(in[i + 1] & 15) << 2]; out[o++] = '='; }
    out[o] = 0;
}

/* Channel 0 is a FIFO and SyncTERM starts the next file the moment one
 * ends, so the loop has no gap as long as the next copy is already queued:
 * `copies` go in now, and snd_poll() adds one each time a copy should have
 * finished.  (QueueMIDI has no crossfade -- that's for PCM channels.) */
static void queue_track(int track, int copies)
{
    const MusicTrack *m = music_track(track);
    char b[200];
    int i;
    if (!m) return;
    if (!s_uploaded[track]) {                 /* into this BBS's SyncTERM cache, once */
        size_t n = strlen(APC "C;S;") + strlen(m->file) + 1 + (m->size + 2) / 3 * 4 + strlen(ST) + 1;
        char *s = malloc(n);
        if (!s) return;
        snprintf(s, n, APC "C;S;%s;", m->file);
        b64(m->data, m->size, s + strlen(s));
        strcat(s, ST);
        term_ctl(s);
        free(s);
        s_uploaded[track] = 1;
    }
    for (i = 0; i < copies; i++) {
        snprintf(b, sizeof b, APC "A;QueueMIDI;%s" ST, m->file);
        term_ctl(b);
    }
    term_ctl(APC "A;Update;C=0" ST);              /* a safety net: told if it ever runs dry */
    s_next_due = term_now() + (uint64_t)m->ms;
}

void snd_music(int track)
{
    if (!s_started || !s_midi) return;
    if (!g_snd.music) track = MUS_NONE;
    if (track == s_track) return;
    s_track = MUS_NONE;
    term_ctl(APC "A;Flush;C=0;O=400" ST);
    s_flushed_at = term_now();
    if (track != MUS_NONE) { s_track = track; queue_track(track, 2); }
}

void snd_music_volume(int pct)
{
    char b[80];
    if (!s_started || !s_midi || pct == s_music_vol) return;
    s_music_vol = pct;
    snprintf(b, sizeof b, APC "A;Volume;C=0;V=%d;T=300" ST, pct);
    term_ctl(b);
}

void snd_poll(void)
{
    if (!s_started) return;
    if (s_track == MUS_NONE || !s_midi || !g_snd.music) { s_seen_events = g_caps.audio_events; return; }
    if (g_caps.audio_events != s_seen_events) {
        s_seen_events = g_caps.audio_events;
        /* channel 0 ran dry after all (a stall, a dropped command): start over.
         * Not the stop our own Flush made when the track changed: just arm the
         * report again. */
        if (g_caps.audio_chan == 0 && g_caps.audio_state == 0) {
            if (term_now() - s_flushed_at < 2000) term_ctl(APC "A;Update;C=0" ST);
            else queue_track(s_track, 2);
            return;
        }
    }
    if (term_now() >= s_next_due) {                   /* one copy done: keep one waiting */
        const MusicTrack *m = music_track(s_track);
        char b[120];
        if (!m) return;
        snprintf(b, sizeof b, APC "A;QueueMIDI;%s" ST, m->file);
        term_ctl(b);
        s_next_due += (uint64_t)m->ms;
        if (s_next_due < term_now()) s_next_due = term_now() + (uint64_t)m->ms;   /* the door was busy a long time */
    }
}

/* ------------------------------------------------------------------ */
/*  On / off                                                           */
/* ------------------------------------------------------------------ */
void snd_apply(void)
{
    if (!s_started) return;
    if (!g_snd.music && s_track != MUS_NONE) snd_music(MUS_NONE);
    if ((!g_snd.sound || !g_snd.engine) && s_eng >= 0) snd_engine(-1);
}

/* which tracks this BBS's SyncTERM cache already has (from an earlier call) */
static void music_cached(void)
{
    int before = g_caps.cache_replies, t;
    uint64_t end = term_now() + 2000;
    term_ctl(APC "C;L;anrace-*.mid" ST);
    while (g_caps.cache_replies == before && term_now() < end && term_online()) term_key(50);
    if (g_caps.cache_replies == before) return;
    for (t = 1; t < MUS_COUNT; t++) {
        const MusicTrack *m = music_track(t);
        const char *p = g_caps.cache;
        size_t n = m ? strlen(m->file) : 0;
        while (m && *p) {
            if (!strncmp(p, m->file, n) && (p[n] == '\n' || !p[n])) { s_uploaded[t] = 1; break; }
            if (!(p = strchr(p, '\n'))) break;
            p++;
        }
    }
}

void snd_start(void)
{
    int i;
    s_started = 1;
    s_seen_events = g_caps.audio_events;
    if (!g_caps.cterm) return;
    s_synth = has_audio_apc();
    s_ansi = !s_synth;
    s_midi = s_synth && g_caps.midi == 1;
    if (!s_synth) return;
    if (s_midi) music_cached();
    for (i = 0; i < SFX_COUNT; i++) {
        char dur[16];
        snprintf(dur, sizeof dur, "%d", PATCHES[i].ms);
        synth(1 + i, PATCHES[i].wave, PATCHES[i].hz, dur);
    }
    for (i = 0; i < ENGINE_N; i++) {
        char dur[16];
        snprintf(dur, sizeof dur, "%dp", engine_hz(i) / 2);   /* about half a second, whole periods */
        synth(ENGINE_SLOT + i, "SINE_SAW_HARM", engine_hz(i), dur);
    }
}

void snd_stop(void)
{
    int music;
    if (!s_started) return;
    if (s_eng >= 0) term_ctl(APC "A;Flush;C=15;O=150" ST);
    music = s_midi && s_track != MUS_NONE;
    if (music) term_ctl(APC "A;Flush;C=0;O=300" ST);
    if (s_music_vol != 100 && s_midi) term_ctl(APC "A;Volume;C=0;V=100" ST);
    /* SyncTERM answers the fade with "channel idle" (CSI = 7;0;0 n): read
     * it here, or the BBS's menu gets it as typed keys after the door */
    if (music) term_drain(1500, 1);
    s_track = MUS_NONE;
    s_eng = -1;
    s_started = s_synth = s_ansi = s_midi = 0;
}
