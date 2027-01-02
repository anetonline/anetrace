/* ANetRACE -- players: profile files, levels, perks, cars, achievements,
 * the daily challenge, and the leaderboards. */
#ifndef ANR_PROFILE_H
#define ANR_PROFILE_H

#include <stdint.h>
#include "track.h"

#define CAR_COUNT 5
typedef struct {
    const char *name;
    uint8_t c_main, c_dark, c_trim;
    int   level_req;
    long  price;
    float top, accel, grip;             /* 1.0 = baseline */
    int   armor, ammo;                  /* added to max damage / ammo */
    const char *blurb;
} CarInfo;
extern const CarInfo g_cars[CAR_COUNT];

enum { PERK_TIRES, PERK_TURBO, PERK_REPAIR, PERK_LUCKY, PERK_STEADY, PERK_WEAPON, PERK_COUNT };
extern const char *const g_perk_name[PERK_COUNT];
extern const char *const g_perk_desc[PERK_COUNT];
#define PERK_MAX 3

typedef struct {
    char  name[40];
    int   level;
    long  xp;
    int   perk_points;
    int   perks[PERK_COUNT];
    long  cash;
    int   car;
    unsigned owned;                     /* bit per car */
    long  races, wins, podiums, career;
    long  shots, hits, passes, wrecks;
    long  best_time[TRACK_COUNT];       /* ms, whole race (circuits) */
    long  best_lap[TRACK_COUNT];        /* ms */
    long  best_score[TRACK_COUNT];      /* highway runs */
    unsigned raced;                     /* bit per track */
    unsigned achieved;                  /* bit per achievement */
    long  daily_done;                   /* yyyymmdd */
    int   detail;                       /* 1 = full scenery and weather */
    int   colors;                       /* caps.h COLOR_*: 0 auto, 1 16, 2 256, 3 24-bit, 4 HD */
    int   sound, engine, music;         /* 1 on: effects, the engine note, music */
    int   imported;                     /* came over from the JavaScript game */
} Profile;

int  profile_load(const char *name, long user_num, Profile *p);   /* creates one if needed; 0: there but unreadable */
void profile_save(const Profile *p);
long xp_for_level(int level);                       /* the JS game's curve */
int  award_xp(Profile *p, long xp);                 /* returns levels gained */
int  max_damage(const Profile *p);
int  ammo_capacity(const Profile *p);
int  track_unlocked(const Profile *p, int t);
int  car_available(const Profile *p, int c);        /* level reached */
unsigned ach_check(Profile *p, int track, int mode, const void *result, int beat_ghost);  /* new bits */

/* achievements */
#define ACH_COUNT 14
typedef struct { const char *name, *desc; long reward_xp; } AchInfo;
extern const AchInfo g_ach[ACH_COUNT];

/* the daily challenge: the same for everyone on a given day */
typedef struct {
    int  track, mode;
    int  goal;                          /* GOAL_* */
    long target;
    char text[80];
    long reward_xp, reward_cash;
    long day;                           /* yyyymmdd */
} Daily;
enum { GOAL_TOP3, GOAL_WIN, GOAL_NODAMAGE, GOAL_HITS, GOAL_PASSES, GOAL_SCORE };
void daily_get(Daily *d);
long today(void);                       /* yyyymmdd, local time */

/* leaderboards: best race time per circuit, best score per highway */
typedef struct { char name[40]; long value; int car; long date; } BoardEntry;
#define BOARD_MAX 10
int  board_load(int track, BoardEntry *e);          /* returns count, best first */
int  board_submit(int track, const char *name, long value, int car);  /* rank or 0 */
void board_write_bulletin(void);                    /* data/anetrace-scores.ans */
int  is_lower_better(int track);                    /* times: lower is better */

/* ghost of a player's best time trial */
#define GHOST_MAX 6000
int  ghost_load(int track, const char *name, float *dist, float *x, int max);
void ghost_save(int track, const char *name, const float *dist, const float *x, int n);

#endif
