/* ANetRACE -- players, progression, leaderboards, ghosts. See profile.h. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif
#include "profile.h"
#include "race.h"
#include "seat.h"
#include "files.h"
#include "term.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <process.h>
#define getpid _getpid
#define MKDIR(p) _mkdir(p)
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#define MKDIR(p) mkdir((p), 0755)
#endif

const CarInfo g_cars[CAR_COUNT] = {
    { "Blue Racer",    LBLUE,  BLUE,  WHITE,     1,     0, 1.00f, 1.00f, 1.00f,  0, 0,
      "Balanced and forgiving. Everyone starts here." },
    { "Red Fury",      LRED,   RED,   YELLOW,    3,  2500, 1.04f, 1.08f, 0.95f,  0, 0,
      "Explodes off the line. Twitchy in the bends." },
    { "Green Machine", LGREEN, GREEN, WHITE,     5,  6000, 1.03f, 0.98f, 1.14f, 10, 0,
      "Glued to the road and built to take a hit." },
    { "Black Phantom", DGRAY,  BLACK, LMAGENTA,  8, 12000, 1.08f, 1.04f, 1.03f,  0, 5,
      "Stealth tuning and a bigger magazine." },
    { "Gold Vector",   YELLOW, BROWN, WHITE,    12, 20000, 1.12f, 1.10f, 1.06f, 10, 5,
      "The fastest thing on any grid. Earn it." },
};

const char *const g_perk_name[PERK_COUNT] = {
    "Reinforced Tires", "Turbo Boost", "Quick Repair", "Lucky Pass", "Steady Hands", "Weapon Upgrade"
};
const char *const g_perk_desc[PERK_COUNT] = {
    "+10 damage before a wreck, per level",
    "+15% nitro top speed, per level",
    "Slowly repairs damage while you drive",
    "+5 points for every car you pass, per level",
    "Sharper steering, less slide in the bends",
    "+5 rounds of blaster ammo, per level",
};

const AchInfo g_ach[ACH_COUNT] = {
    { "First Finish",   "Finish your first race",                         100 },
    { "Podium",         "Finish a Grand Prix in the top 3",               150 },
    { "Champion",       "Win a Grand Prix",                               250 },
    { "Perfect Drive",  "Finish a race without a scratch",                200 },
    { "Sharpshooter",   "Hit 10 targets in one race",                     150 },
    { "Pass Master",    "Pass 25 cars in one Highway Run",                200 },
    { "Survivor",       "Finish a race with over 90% damage",             150 },
    { "Road Warrior",   "Score 50,000 in a Highway Run",                  300 },
    { "Nitro Junkie",   "Fire the nitro 8 times in one race",             100 },
    { "Veteran Racer",  "Reach level 10",                                 500 },
    { "Track Master",   "Race on every track",                            400 },
    { "Ghost Buster",   "Beat your own Time Trial ghost",                 150 },
    { "Sysop Slayer",   "Beat The Sysop on The Mainframe",                750 },
    { "Collector",      "Own every car",                                  500 },
};

/* ------------------------------------------------------------------ */
/*  Files                                                              */
/* ------------------------------------------------------------------ */
static unsigned hash_name(const char *s)
{
    unsigned h = 2166136261u;
    for (; *s; s++) { h ^= (unsigned char)tolower((unsigned char)*s); h *= 16777619u; }
    return h;
}

static void ensure_dirs(void)
{
    MKDIR("data");
    MKDIR("data/players");
    MKDIR("data/ghosts");
}

/* write via a temp file, so a dropped call can't leave half a file */
static FILE *open_tmp(const char *path, char *tmp, size_t n)
{
    snprintf(tmp, n, "%s.%d.tmp", path, (int)getpid());
    return fopen(tmp, "w");
}
static void commit_tmp(FILE *f, const char *tmp, const char *path)
{
    if (fclose(f) != 0) { remove(tmp); return; }
    replace_file(tmp, path);
}

static void player_path(const char *name, char *out, size_t n)
{
    snprintf(out, n, "data/players/%08x.txt", hash_name(name));
}

/* UTC, like PUMPKO: every BBS on the hub gets the same daily challenge */
long today(void)
{
    time_t t = time(NULL);
    struct tm *tm = gmtime(&t);
    return tm ? (tm->tm_year + 1900) * 10000L + (tm->tm_mon + 1) * 100L + tm->tm_mday : 20260101L;
}

/* ------------------------------------------------------------------ */
/*  Import from the JavaScript game                                    */
/* ------------------------------------------------------------------ */
static long json_num(const char *buf, const char *key, long dflt)
{
    char pat[48];
    const char *p;
    snprintf(pat, sizeof pat, "\"%s\"", key);
    p = strstr(buf, pat);
    if (!p) return dflt;
    p += strlen(pat);
    while (*p == ' ' || *p == '\t' || *p == ':' || *p == '\r' || *p == '\n') p++;
    if (*p != '-' && !isdigit((unsigned char)*p)) return dflt;
    return strtol(p, NULL, 10);
}
static int json_str(const char *buf, const char *key, char *out, size_t n)
{
    char pat[48];
    const char *p;
    size_t i = 0;
    snprintf(pat, sizeof pat, "\"%s\"", key);
    p = strstr(buf, pat);
    if (!p) return 0;
    p += strlen(pat);
    while (*p == ' ' || *p == ':') p++;
    if (*p++ != '"') return 0;
    while (*p && *p != '"' && i + 1 < n) out[i++] = *p++;
    out[i] = 0;
    return 1;
}

/* anetrace_data/players/player-<user number>.json, if the alias matches */
static int import_js(Profile *p, long user_num)              /* -1: there but unreadable */
{
    int bad;
    static const char *const PERK_KEYS[PERK_COUNT] = {
        "reinforcedTires", "turboBoost", "quickRepair", "luckyPass", "steadyHands", "weaponUpgrade"
    };
    char path[96], alias[64], *buf;
    FILE *f;
    long len;
    int i;
    if (user_num <= 0) return 0;
    snprintf(path, sizeof path, "anetrace_data/players/player-%ld.json", user_num);
    f = open_kept_as(path, "rb", &bad);
    if (!f) return bad ? -1 : 0;
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (len <= 0 || len > 1 << 20 || !(buf = malloc((size_t)len + 1))) { fclose(f); return 0; }
    len = (long)fread(buf, 1, (size_t)len, f);
    fclose(f);
    buf[len] = 0;
    if (json_str(buf, "alias", alias, sizeof alias)) {
        const char *a = alias, *b = p->name;
        while (*a && *b && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { a++; b++; }
        if (*a || *b) { free(buf); return 0; }          /* a different person on that number now */
    }
    p->level = (int)json_num(buf, "level", 1);
    if (p->level < 1) p->level = 1;
    if (p->level > 40) p->level = 40;
    p->xp = json_num(buf, "xp", 0);
    p->perk_points = (int)json_num(buf, "perkPoints", 0);
    if (p->perk_points < 0) p->perk_points = 0;           /* the 1.x game could overspend */
    if (p->perk_points > 99) p->perk_points = 99;
    for (i = 0; i < PERK_COUNT; i++) {
        long v = json_num(buf, PERK_KEYS[i], 0);
        p->perks[i] = (int)(v < 0 ? 0 : v > PERK_MAX ? PERK_MAX : v);
    }
    p->races = json_num(buf, "totalRaces", 0);
    p->wins = json_num(buf, "totalWins", 0);
    p->career = json_num(buf, "careerScore", 0);
    p->cash = 1000 + p->level * 500;                    /* a starting purse for the garage */
    p->imported = 1;
    free(buf);
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Profiles                                                           */
/* ------------------------------------------------------------------ */
int profile_load(const char *name, long user_num, Profile *p)      /* 0: there but unreadable */
{
    int bad;
    char path[96], line[256];
    FILE *f;
    memset(p, 0, sizeof *p);
    snprintf(p->name, sizeof p->name, "%s", name);
    p->level = 1;
    p->owned = 1;
    p->detail = 1;
    p->sound = p->engine = p->music = 1;
    ensure_dirs();
    player_path(name, path, sizeof path);
    seat_take(path);
    f = open_kept(path, &bad);
    if (!f) {
        if (bad || import_js(p, user_num) < 0) return 0;
        profile_save(p);
        return 1;
    }
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '='), *v;
        int i;
        if (!eq) continue;
        *eq = 0;
        v = eq + 1;
        v[strcspn(v, "\r\n")] = 0;
        if (!strcmp(line, "level")) p->level = atoi(v);
        else if (!strcmp(line, "xp")) p->xp = atol(v);
        else if (!strcmp(line, "perk_points")) p->perk_points = atoi(v);
        else if (!strcmp(line, "perks")) sscanf(v, "%d %d %d %d %d %d", &p->perks[0], &p->perks[1], &p->perks[2], &p->perks[3], &p->perks[4], &p->perks[5]);
        else if (!strcmp(line, "cash")) p->cash = atol(v);
        else if (!strcmp(line, "car")) p->car = atoi(v);
        else if (!strcmp(line, "owned")) p->owned = (unsigned)strtoul(v, NULL, 10);
        else if (!strcmp(line, "races")) p->races = atol(v);
        else if (!strcmp(line, "wins")) p->wins = atol(v);
        else if (!strcmp(line, "podiums")) p->podiums = atol(v);
        else if (!strcmp(line, "career")) p->career = atol(v);
        else if (!strcmp(line, "shots")) p->shots = atol(v);
        else if (!strcmp(line, "hits")) p->hits = atol(v);
        else if (!strcmp(line, "passes")) p->passes = atol(v);
        else if (!strcmp(line, "wrecks")) p->wrecks = atol(v);
        else if (!strcmp(line, "raced")) p->raced = (unsigned)strtoul(v, NULL, 10);
        else if (!strcmp(line, "achieved")) p->achieved = (unsigned)strtoul(v, NULL, 10);
        else if (!strcmp(line, "daily_done")) p->daily_done = atol(v);
        else if (!strcmp(line, "detail")) p->detail = atoi(v);
        else if (!strcmp(line, "colors")) p->colors = atoi(v);
        else if (!strcmp(line, "sound")) p->sound = atoi(v) != 0;
        else if (!strcmp(line, "engine")) p->engine = atoi(v) != 0;
        else if (!strcmp(line, "music")) p->music = atoi(v) != 0;
        else if (!strcmp(line, "imported")) p->imported = atoi(v);
        else if (!strncmp(line, "best.", 5)) {
            int t = track_find(line + 5);
            if (t >= 0) sscanf(v, "%ld %ld %ld", &p->best_time[t], &p->best_lap[t], &p->best_score[t]);
        }
        (void)i;
    }
    fclose(f);
    if (p->level < 1) p->level = 1;
    if (p->car < 0 || p->car >= CAR_COUNT || !(p->owned & (1u << p->car))) p->car = 0;
    p->owned |= 1;
    {
        int i;
        for (i = 0; i < PERK_COUNT; i++) if (p->perks[i] < 0 || p->perks[i] > PERK_MAX) p->perks[i] = 0;
    }
    return 1;
}

void profile_save(const Profile *p)
{
    char path[96], tmp[112];
    FILE *f;
    int t;
    if (!seat_mine()) return;
    ensure_dirs();
    player_path(p->name, path, sizeof path);
    f = open_tmp(path, tmp, sizeof tmp);
    if (!f) return;
    fprintf(f, "name=%s\nlevel=%d\nxp=%ld\nperk_points=%d\nperks=%d %d %d %d %d %d\ncash=%ld\ncar=%d\nowned=%u\n",
            p->name, p->level, p->xp, p->perk_points, p->perks[0], p->perks[1], p->perks[2], p->perks[3],
            p->perks[4], p->perks[5], p->cash, p->car, p->owned);
    fprintf(f, "races=%ld\nwins=%ld\npodiums=%ld\ncareer=%ld\nshots=%ld\nhits=%ld\npasses=%ld\nwrecks=%ld\n",
            p->races, p->wins, p->podiums, p->career, p->shots, p->hits, p->passes, p->wrecks);
    fprintf(f, "raced=%u\nachieved=%u\ndaily_done=%ld\ndetail=%d\nimported=%d\ncolors=%d\nsound=%d\nengine=%d\nmusic=%d\n",
            p->raced, p->achieved, p->daily_done, p->detail, p->imported, p->colors >= 0 && p->colors <= 4 ? p->colors : 0,
            !!p->sound, !!p->engine, !!p->music);
    for (t = 0; t < TRACK_COUNT; t++)
        if (p->best_time[t] || p->best_lap[t] || p->best_score[t])
            fprintf(f, "best.%s=%ld %ld %ld\n", g_tracks[t].id, p->best_time[t], p->best_lap[t], p->best_score[t]);
    commit_tmp(f, tmp, path);
}

long xp_for_level(int level)
{
    double v = 100;
    int i;
    for (i = 1; i < level && v < 1e12; i++) v *= 1.5;
    return (long)v;
}

int award_xp(Profile *p, long xp)
{
    int gained = 0;
    p->xp += xp;
    while (p->level < 99 && p->xp >= xp_for_level(p->level)) {
        p->xp -= xp_for_level(p->level);
        p->level++;
        p->perk_points++;
        gained++;
    }
    return gained;
}

int max_damage(const Profile *p)    { return 50 + 10 * p->perks[PERK_TIRES] + g_cars[p->car].armor; }
int ammo_capacity(const Profile *p) { return 10 + 5 * p->perks[PERK_WEAPON] + g_cars[p->car].ammo; }
int track_unlocked(const Profile *p, int t) { return p->level >= g_tracks[t].level_req; }
int car_available(const Profile *p, int c)  { return p->level >= g_cars[c].level_req; }

unsigned ach_check(Profile *p, int track, int mode, const void *result, int beat_ghost)
{
    const RaceResult *r = (const RaceResult *)result;
    unsigned got = 0;
    int i, all = 1;
#define GIVE(n) do { if (!(p->achieved & (1u << (n)))) got |= 1u << (n); } while (0)
    if (r->finished) GIVE(0);
    if (mode == MODE_GP && r->finished && r->position <= 3) GIVE(1);
    if (mode == MODE_GP && r->finished && r->position == 1) GIVE(2);
    if (r->finished && mode != MODE_HIGHWAY && r->damage_taken == 0) GIVE(3);
    if (r->hits >= 10) GIVE(4);
    if (mode == MODE_HIGHWAY && r->passes >= 25) GIVE(5);
    if (r->finished && mode != MODE_HIGHWAY && r->wrecks == 0 && r->damage_taken * 10 > max_damage(p) * 9) GIVE(6);
    if (mode == MODE_HIGHWAY && r->score >= 50000) GIVE(7);
    if (r->boosts >= 8) GIVE(8);
    if (p->level >= 10) GIVE(9);
    for (i = 0; i < TRACK_COUNT; i++) if (!(p->raced & (1u << i))) all = 0;
    if (all) GIVE(10);
    if (beat_ghost) GIVE(11);
    if (mode == MODE_GP && r->finished && r->position == 1 && !strcmp(g_tracks[track].id, "the-mainframe")) GIVE(12);
    if (p->owned == (1u << CAR_COUNT) - 1) GIVE(13);
#undef GIVE
    p->achieved |= got;
    return got;
}

/* ------------------------------------------------------------------ */
/*  Daily challenge                                                    */
/* ------------------------------------------------------------------ */
void daily_get(Daily *d)
{
    uint32_t s;
    static const int POOL[] = { 0, 1, 2, 3, 4, 5 };   /* tracks up to level 7 */
    memset(d, 0, sizeof *d);
    d->day = today();
    s = (uint32_t)d->day * 2654435761u;
    d->track = POOL[(s >> 8) % 6];
    d->reward_xp = 300;
    d->reward_cash = 1500;
    if (g_tracks[d->track].kind == KIND_HIGHWAY) {
        d->mode = MODE_HIGHWAY;
        if ((s >> 4) & 1) { d->goal = GOAL_SCORE; d->target = 15000 + (long)((s >> 12) % 5) * 5000;
                            snprintf(d->text, sizeof d->text, "Score %ld on %s", d->target, g_tracks[d->track].name); }
        else { d->goal = GOAL_PASSES; d->target = 15 + (long)((s >> 12) % 4) * 5;
               snprintf(d->text, sizeof d->text, "Pass %ld cars in one run on %s", d->target, g_tracks[d->track].name); }
    } else {
        d->mode = MODE_GP;
        switch ((s >> 4) % 4) {
            case 0: d->goal = GOAL_TOP3; snprintf(d->text, sizeof d->text, "Finish top 3 in the %s Grand Prix", g_tracks[d->track].name); break;
            case 1: d->goal = GOAL_WIN; d->reward_xp = 450; snprintf(d->text, sizeof d->text, "Win the %s Grand Prix", g_tracks[d->track].name); break;
            case 2: d->goal = GOAL_NODAMAGE; d->target = 5; snprintf(d->text, sizeof d->text, "Finish the %s GP with under 5 damage", g_tracks[d->track].name); break;
            default: d->goal = GOAL_HITS; d->target = 6; snprintf(d->text, sizeof d->text, "Land 6 blaster hits in the %s GP", g_tracks[d->track].name); break;
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Leaderboards                                                       */
/* ------------------------------------------------------------------ */
int is_lower_better(int track) { return g_tracks[track].kind == KIND_CIRCUIT; }

static void board_path(int track, char *out, size_t n) { snprintf(out, n, "data/board-%s.txt", g_tracks[track].id); }

int board_load(int track, BoardEntry *e)
{
    char path[96], line[160];
    FILE *f;
    int n = 0, bad;
    board_path(track, path, sizeof path);
    f = open_kept(path, &bad);
    if (!f) return 0;
    while (n < BOARD_MAX && fgets(line, sizeof line, f)) {
        char *a = strtok(line, "|"), *b = strtok(NULL, "|"), *c = strtok(NULL, "|"), *d = strtok(NULL, "\r\n");
        if (!a || !b || !c || !d) continue;
        e[n].value = atol(a);
        e[n].car = atoi(b);
        e[n].date = atol(c);
        snprintf(e[n].name, sizeof e[n].name, "%s", d);
        if (e[n].car < 0 || e[n].car >= CAR_COUNT) e[n].car = 0;
        n++;
    }
    fclose(f);
    return n;
}

static int better(int track, long a, long b) { return is_lower_better(track) ? a < b : a > b; }

int board_submit(int track, const char *name, long value, int car)
{
    BoardEntry e[BOARD_MAX + 1];
    void *lock = (ensure_dirs(), lock_file("data/boards.lock"));      /* two racers finishing at once both get their line */
    int n = board_load(track, e), i, j, rank = 0;
    char path[96], tmp[112];
    FILE *f;
    for (i = 0; i < n; i++)                                /* one line per racer: their best */
        if (!strcmp(e[i].name, name)) {
            if (!better(track, value, e[i].value)) { unlock_file(lock); return 0; }
            for (j = i; j < n - 1; j++) e[j] = e[j + 1];
            n--;
            break;
        }
    for (i = 0; i < n && !better(track, value, e[i].value); i++) ;
    if (i >= BOARD_MAX) { unlock_file(lock); return 0; }
    for (j = n; j > i; j--) e[j] = e[j - 1];
    snprintf(e[i].name, sizeof e[i].name, "%s", name);
    e[i].value = value; e[i].car = car; e[i].date = today();
    rank = i + 1;
    if (++n > BOARD_MAX) n = BOARD_MAX;
    board_path(track, path, sizeof path);
    f = file_unread(path) ? NULL : open_tmp(path, tmp, sizeof tmp);      /* never over what can't be read */
    if (!f) { unlock_file(lock); return 0; }
    for (i = 0; i < n; i++) {
        char safe[40];
        size_t k;
        snprintf(safe, sizeof safe, "%s", e[i].name);
        for (k = 0; safe[k]; k++) if (safe[k] == '|' || (unsigned char)safe[k] < 32) safe[k] = ' ';
        fprintf(f, "%ld|%d|%ld|%s\n", e[i].value, e[i].car, e[i].date, safe);
    }
    commit_tmp(f, tmp, path);
    board_write_bulletin();
    unlock_file(lock);
    return rank;
}

void board_write_bulletin(void)
{
    char tmp[64];
    FILE *f = open_tmp("data/anetrace-scores.ans", tmp, sizeof tmp);
    int t, i;
    if (!f) return;
    fprintf(f, "\x1b[0m\x1b[2J\x1b[1;36m\xC9");
    for (i = 0; i < 76; i++) fputc(0xCD, f);
    fprintf(f, "\xBB\r\n\xBA\x1b[1;33m                      A N E T R A C E   L E A D E R S                       \x1b[1;36m\xBA\r\n\xC8");
    for (i = 0; i < 76; i++) fputc(0xCD, f);
    fprintf(f, "\xBC\r\n");
    for (t = 0; t < TRACK_COUNT; t++) {
        BoardEntry e[BOARD_MAX];
        int n = board_load(t, e);
        fprintf(f, "\x1b[1;35m %-22s\x1b[0;36m %-11s", g_tracks[t].name, g_tracks[t].kind == KIND_HIGHWAY ? "high score" : "best time");
        for (i = 0; i < 2; i++) {
            if (i < n) {
                char v[24];
                if (is_lower_better(t)) snprintf(v, sizeof v, "%ld:%02ld.%01ld", e[i].value / 60000, (e[i].value / 1000) % 60, (e[i].value / 100) % 10);
                else snprintf(v, sizeof v, "%ld", e[i].value);
                fprintf(f, "\x1b[1;%dm %-9s\x1b[0;37m %-11.11s", i ? 37 : 33, v, e[i].name);
            } else fprintf(f, "\x1b[1;30m %-9s %-11s", "--", "");
        }
        fprintf(f, "\r\n");
    }
    fprintf(f, "\x1b[0m\r\n");
    commit_tmp(f, tmp, "data/anetrace-scores.ans");
}

/* ------------------------------------------------------------------ */
/*  Ghosts                                                             */
/* ------------------------------------------------------------------ */
static void ghost_path(int track, const char *name, char *out, size_t n)
{
    snprintf(out, n, "data/ghosts/%s-%08x.txt", g_tracks[track].id, hash_name(name));
}

int ghost_load(int track, const char *name, float *dist, float *x, int max)
{
    char path[128], line[64];
    FILE *f;
    int n = 0;
    ghost_path(track, name, path, sizeof path);
    f = fopen(path, "r");
    if (!f) return 0;
    if (!fgets(line, sizeof line, f) || strncmp(line, "ANETRACE-GHOST 1", 16)) { fclose(f); return 0; }
    while (n < max && fgets(line, sizeof line, f))
        if (sscanf(line, "%f %f", &dist[n], &x[n]) == 2) n++;
    fclose(f);
    return n;
}

void ghost_save(int track, const char *name, const float *dist, const float *x, int n)
{
    char path[128], tmp[144];
    FILE *f;
    int i;
    ensure_dirs();
    ghost_path(track, name, path, sizeof path);
    f = open_tmp(path, tmp, sizeof tmp);
    if (!f) return;
    fprintf(f, "ANETRACE-GHOST 1\n");
    for (i = 0; i < n; i++) fprintf(f, "%.0f %.3f\n", dist[i], x[i]);
    commit_tmp(f, tmp, path);
}
