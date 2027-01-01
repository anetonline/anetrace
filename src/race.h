/* ANetRACE -- the race itself: physics, rivals, traffic, weapons and the
 * pseudo-3D view. */
#ifndef ANR_RACE_H
#define ANR_RACE_H

#include "profile.h"

enum { MODE_GP, MODE_TT, MODE_HIGHWAY };

typedef struct {
    int  finished;                      /* crossed the line / survived to time-up */
    int  quit, hungup;
    int  position, cars;                /* Grand Prix */
    long time_ms, best_lap_ms;
    long score;                         /* highway: points; others: style points */
    int  passes, shots, hits, pickups;
    int  damage_taken, crashes, wrecks, boosts;
    long cash;                          /* picked up during the race */
    long distance_m;
} RaceResult;

/* Runs one race.  Returns 0 if the caller hung up. */
int race_run(int track, int mode, Profile *p, RaceResult *r);
int race_cut(RaceResult *res);                       /* the line dropped after the finish: 1, and how it went */

/* one still frame of a track for menus (title screen, track picker) */
void race_preview(int track, double z, int with_cars);

extern const char *const g_mode_name[3];

/* Grand Prix finishing order after race_run(): names (the player is "YOU")
 * and car colors, best first.  Returns the count. */
int race_standings(char names[][24], unsigned char colors[], int max);

/* draw one car (garage / results), pixel buffer coordinates */
void race_draw_car(int car, int cx, int bottom_y, int frame);

#endif
