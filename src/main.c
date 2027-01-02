/* ANetRACE -- a pseudo-3D racing door for BBS systems.
 * by StingRay - A-Net Online BBS
 *
 * Entry point: OpenDoors set-up and every menu screen.  The race itself is
 * race.c; players and leaderboards are profile.c. */
#include "OpenDoor.h"
#include "term.h"
#include "pad.h"
#include "gfx.h"
#include "track.h"
#include "profile.h"
#include "race.h"
#include "seat.h"
#include "ibbs.h"
#include "caps.h"
#include "snd.h"
#include "pal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <process.h>
#include <io.h>
#define getpid _getpid
#define strcasecmp _stricmp
#else
#include <strings.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include "exepath.h"
#endif

#include "version.h"
#define MENU_IDLE_MS     (5 * 60 * 1000)

static Profile g_prof;
static int     g_have_prof = 0;

/* ------------------------------------------------------------------ */
/*  DOOR32.SYS fix-ups (the same as Ashline's)                         */
/* ------------------------------------------------------------------ */
/* 1. A negative handle (written by some BBSes for "use stdio") becomes a
 *    local/stdio session: lines 1-2 become 0 / 0.
 * 2. On Windows, comm type 0 still carries a baud rate, which makes
 *    OpenDoors try a serial port; line 3 becomes 0.
 * 3. OpenDoors keeps only 59 characters of the drop file's path, so a
 *    longer one was "Unable to read door information (drop) file": it gets
 *    a copy with a short name.
 * A real handle is never touched; OpenDoors gets a copy, not the BBS's file. */
static char g_fixed_drop[128];
#ifndef _WIN32
static char g_drop_dir[64];
#endif

/* the private copy goes as soon as OpenDoors has read it, and on any exit */
static void drop_cleanup(void)
{
    if (g_fixed_drop[0]) { remove(g_fixed_drop); g_fixed_drop[0] = 0; }
#ifndef _WIN32
    if (g_drop_dir[0]) { rmdir(g_drop_dir); g_drop_dir[0] = 0; }
#endif
}

/* Only a file named *door32.sys is ever rewritten: a DOOR.SYS starts with
   "COM0:", which also reads as 0, and turning it into a DOOR32.SYS copy
   made the door quit at once (errorlevel 3) on Windows. */
static int is_door32(const char *path)
{
    size_t n = strlen(path);
    return n >= 10 && strcasecmp(path + n - 10, "door32.sys") == 0;
}

static void fix_drop_file(int argc, char *argv[])
{
    int i;
    for (i = 1; i < argc - 1; i++) {
        if (strcasecmp(argv[i], "-D") == 0 || strcasecmp(argv[i], "-DROPFILE") == 0) {
            FILE *in = fopen(argv[i + 1], "r"), *out;
            char line[256], l1[64] = "", l2[64] = "", l3[64] = "";
            int n = 0, neg, local_win = 0, no_speed, ok;
            int too_long = strlen(argv[i + 1]) >= sizeof od_control.info_path;
            if (!in) return;
            if (!is_door32(argv[i + 1])) { fclose(in); return; }
            if (!fgets(l1, sizeof l1, in) || !fgets(l2, sizeof l2, in)) { fclose(in); return; }
            if (!fgets(l3, sizeof l3, in)) l3[0] = 0;
            neg = atoi(l2) < 0;
            /* a caller on a socket whose speed is 0: OpenDoors would take that for
             * a local session, and the caller would see nothing */
            no_speed = atoi(l1) == 2 && atoi(l2) > 0 && atoi(l3) == 0;
#ifdef _WIN32
            local_win = neg || atoi(l1) == 0;
#endif
            if (!neg && !local_win && !too_long && !no_speed) { fclose(in); return; }
            rewind(in);
#ifdef _WIN32
            snprintf(g_fixed_drop, sizeof g_fixed_drop, "od%ddoor32.sys", (int)getpid());
            out = fopen(g_fixed_drop, "w");
#else
            /* a private folder and a file that must not exist yet: nothing
             * another account put in /tmp can be followed or read */
            strcpy(g_drop_dir, "/tmp/anetrace-drop-XXXXXX");
            if (!mkdtemp(g_drop_dir)) { fclose(in); g_drop_dir[0] = 0; return; }
            snprintf(g_fixed_drop, sizeof g_fixed_drop, "%s/door32.sys", g_drop_dir);
            {
                int fd = open(g_fixed_drop, O_WRONLY | O_CREAT | O_EXCL, 0600);
                out = fd < 0 ? NULL : fdopen(fd, "w");
                if (fd >= 0 && !out) close(fd);
            }
#endif
            atexit(drop_cleanup);
            if (!out) { fclose(in); drop_cleanup(); return; }
            while (fgets(line, sizeof line, in)) {
                n++;
                if (n <= 2) fputs(neg ? "0\n" : line, out);
                else if (n == 3 && local_win) fputs("0\n", out);
                else if (n == 3 && no_speed) fputs("38400\n", out);
                else fputs(line, out);
            }
            ok = !ferror(in) && !ferror(out);
            fclose(in);
            if (fclose(out)) ok = 0;
            if (!ok) { drop_cleanup(); return; }
            argv[i + 1] = g_fixed_drop;
            return;
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Start in the door's own folder                                     */
/* ------------------------------------------------------------------ */
/* Every file the door keeps (data/, hub/sync.json) is relative to the
 * working directory.  Synchronet starts a door in its own folder, but Mystic
 * and some others start it in the BBS's folder.  Unless the working folder
 * already holds the door's files (data/players, hub/sync.json) or its
 * program, move to the program's folder, first making the drop-file path
 * (and OpenDoors' DOORDROP_INI / BBSDEV_DRP) absolute so they still point at
 * the right files. */
static int exists(const char *p)
{
#ifdef _WIN32
    return _access(p, 0) == 0;
#else
    return access(p, F_OK) == 0;
#endif
}

static char g_abs_path[3][1100];

static const char *absolute(const char *path, int slot)
{
#ifdef _WIN32
    if (!_fullpath(g_abs_path[slot], path, sizeof g_abs_path[slot])) return path;
    return g_abs_path[slot];
#else
    char cwd[512];
    if (path[0] == '/' || !getcwd(cwd, sizeof cwd) || strlen(cwd) + strlen(path) + 2 > sizeof g_abs_path[slot]) return path;
    snprintf(g_abs_path[slot], sizeof g_abs_path[slot], "%s/%s", cwd, path);
    return g_abs_path[slot];
#endif
}

static void absolute_env(const char *var, int slot)
{
    const char *v = getenv(var);
    if (!v || !*v) return;
    v = absolute(v, slot);
#ifdef _WIN32
    {
        static char kv[2][1200];
        snprintf(kv[slot - 1], sizeof kv[0], "%s=%s", var, v);
        _putenv(kv[slot - 1]);
    }
#else
    setenv(var, v, 1);
#endif
}

static void go_home(int argc, char *argv[])
{
    char exe[1024], *slash;
    int i;
    if (exists("hub/sync.json") || exists("data/players")) return;
#ifdef _WIN32
    {
        DWORD n = GetModuleFileNameA(NULL, exe, sizeof exe);
        if (n == 0 || n >= sizeof exe) return;
        slash = strrchr(exe, '\\');
        if (!slash) slash = strrchr(exe, '/');
    }
#else
    {
        ssize_t n = anr_exe_path(exe, sizeof exe);
        if (n <= 0) return;
        exe[n] = 0;
        slash = strrchr(exe, '/');
    }
#endif
    if (!slash || exists(slash + 1)) return;           /* already in the program's folder */
    slash[slash == exe ? 1 : 0] = 0;
    for (i = 1; i < argc - 1; i++)
        if (strcasecmp(argv[i], "-D") == 0 || strcasecmp(argv[i], "-DROPFILE") == 0) { argv[i + 1] = (char *)absolute(argv[i + 1], 0); break; }
    absolute_env("DOORDROP_INI", 1);
    absolute_env("BBSDEV_DRP", 2);
#ifdef _WIN32
    if (_chdir(exe) != 0) return;
#else
    if (chdir(exe) != 0) return;
#endif
}

/* ------------------------------------------------------------------ */
/*  Helpers                                                            */
/* ------------------------------------------------------------------ */
static int wait_key(int ms)
{
    uint64_t end = term_now() + (uint64_t)ms;
    for (;;) {
        int k;
        int64_t left = (int64_t)(end - term_now());
        if (left <= 0 || !term_online()) return KEY_NONE;
        snd_poll();                                   /* keeps the music going round */
        k = term_key(left > 500 ? 500 : (int)left);
        if (k != KEY_NONE) return k;
    }
}

static void fmt_time(long ms, char *out, size_t n)
{
    if (ms <= 0) { snprintf(out, n, "--"); return; }
    snprintf(out, n, "%ld:%02ld.%01ld", ms / 60000, (ms / 1000) % 60, (ms / 100) % 10);
}

static void fmt_money(long v, char *out, size_t n)
{
    char t[32];
    int len, i, j = 0;
    snprintf(t, sizeof t, "%ld", v < 0 ? -v : v);
    len = (int)strlen(t);
    if (n < 2) return;
    out[j++] = '$';
    for (i = 0; i < len && j + 2 < (int)n; i++) {
        out[j++] = t[i];
        if ((len - i - 1) % 3 == 0 && i < len - 1) out[j++] = ',';
    }
    out[j] = 0;
}

/* the screen header used by every menu page */
static void frame(const char *title)
{
    int x;
    scr_clear(ATTR(GRAY, BLACK));
    for (x = 1; x <= SCR_W; x++) scr_putc(x, 1, ' ', ATTR(WHITE, MAGENTA));
    scr_put(2, 1, "\xFE ANETRACE", ATTR(YELLOW, MAGENTA));
    if (title) scr_printf(SCR_W - (int)strlen(title) - 2, 1, ATTR(WHITE, MAGENTA), "%s", title);
    for (x = 1; x <= SCR_W; x++) scr_putc(x, 2, 0xDF, ATTR(MAGENTA, BLACK));
}

static void footer(const char *keys)
{
    scr_fill(1, 24, 79, 1, ' ', ATTR(GRAY, BLACK));
    scr_put(2, 24, keys, ATTR(DGRAY, BLACK));
}

/* keys shown as  [X] word  with the letter highlighted */
static void key_label(int x, int y, const char *s, int selected)
{
    uint8_t base = selected ? ATTR(BLACK, CYAN) : ATTR(GRAY, BLACK);
    uint8_t hot = selected ? ATTR(BLUE, CYAN) : ATTR(YELLOW, BLACK);
    int i;
    for (i = 0; s[i]; i++) scr_putc(x + i, y, (unsigned char)s[i], (s[i] != '[' && s[i] != ']' && i > 0 && s[i - 1] == '[') ? hot : base);
}

static void bar_cells(int x, int y, int width, double frac, uint8_t on, uint8_t off)
{
    int i, n = (int)(frac * width + 0.5);
    if (n < 0) n = 0;
    if (n > width) n = width;
    for (i = 0; i < width; i++) scr_putc(x + i, y, i < n ? 0xDB : 0xB0, i < n ? on : off);
}

/* ------------------------------------------------------------------ */
/*  Title screen                                                       */
/* ------------------------------------------------------------------ */
enum { M_RACE, M_GARAGE, M_PERKS, M_BOARDS, M_ACH, M_DAILY, M_HELP, M_OPTS, M_QUIT, M_COUNT };
static const char *const MENU[M_COUNT] = {
    "[R]ace", "[G]arage", "[P]erks", "[L]eaders", "[A]wards", "[D]aily", "[H]elp", "[O]ptions", "[Q]uit"
};

static const char *s_title_note;        /* shown once instead of the bottom line */

static void draw_title(int sel)
{
    char money[24], line[90];
    int i, x;
    const Daily *dp;
    Daily d;
    race_preview(0, 40 * SEG_LEN, 1);
    gfx_text_center2(1, "ANETRACE", 1, 2, YELLOW, RED);
    gfx_resolve(1);
    scr_center(9, " pseudo-3D BBS racing ", ATTR(LCYAN, BLACK));
    scr_fill(1, 22, 80, 1, ' ', ATTR(GRAY, BLACK));
    fmt_money(g_prof.cash, money, sizeof money);
    snprintf(line, sizeof line, "%s   Level %d   %s   %s", g_prof.name, g_prof.level, money, g_cars[g_prof.car].name);
    {                                   /* and what the screen is showing, with the key to change it */
        char disp[40];
        int dw = snprintf(disp, sizeof disp, "Display: %s [V]", caps_display_name()), lw = (int)strlen(line);
        if (lw + 3 + dw > 78) dw = snprintf(disp, sizeof disp, "%s [V]", caps_display_name());
        if (lw + 3 + dw > 78) { line[78 - 3 - dw] = 0; lw = (int)strlen(line); }
        x = (80 - (lw + 3 + dw)) / 2 + 1;
        scr_put(x, 22, line, ATTR(LCYAN, BLACK));
        scr_put(x + lw + 3, 22, disp, ATTR(YELLOW, BLACK));
    }
    scr_fill(1, 23, 80, 1, ' ', ATTR(GRAY, BLACK));
    for (i = 0, x = 3; i < M_COUNT; i++) { key_label(x, 23, MENU[i], i == sel); x += (int)strlen(MENU[i]) + 1; }
    daily_get(&d);
    dp = &d;
    scr_fill(1, 24, 79, 1, ' ', ATTR(GRAY, BLACK));
    if (s_title_note) {
        scr_put((80 - (int)strlen(s_title_note)) / 2, 24, s_title_note, ATTR(YELLOW, BLACK));
        s_title_note = NULL;
        return;
    }
    if (g_prof.perk_points > 0) snprintf(line, sizeof line, "You have %d perk point%s to spend - press P", g_prof.perk_points, g_prof.perk_points == 1 ? "" : "s");
    else if (g_prof.daily_done != dp->day) snprintf(line, sizeof line, "Today's challenge: %s", dp->text);
    else snprintf(line, sizeof line, "ANetRACE v%s  -  by StingRay, A-Net Online BBS", ANETRACE_VERSION);
    scr_put((80 - (int)strlen(line)) / 2, 24, line, ATTR(DGRAY, BLACK));
}

/* ------------------------------------------------------------------ */
/*  Help                                                               */
/* ------------------------------------------------------------------ */
static const char *const HELP[] = {
    "\x01THE DRIVING",
    "Your car accelerates on its own. You steer, brake, fire and boost.",
    "",
    "  \x02Left / Right\x03 or \x02" "A / D\x03    steer (tap, or hold)",
    "  \x02" "Down\x03 or \x02S\x03                brake",
    "  \x02Space\x03                    nitro boost (blue bar)",
    "  \x02Up\x03 or \x02W\x03                  off the brake (you speed up on your own)",
    "  \x02" "F\x03                        fire the blaster (yellow ammo count)",
    "  \x02P\x03 pause    \x02Q\x03 quit the race    \x02V\x03 switch the display (16/256/24-bit/HD)",
    "  \x02Gamepad\x03 (SyncTERM 2.0): stick, LT brake, RT nitro, A fire, START pause",
    "  \x02O\x03 on the title screen: Options - display, detail, sound, engine, music",
    "",
    "Bends throw the car to the outside: steer against them. The grass slows",
    "you right down, and roadside objects stop you dead and cost damage.",
    "When the damage bar fills you wreck and lose a few seconds.",
    "",
    "\x01THE MODES",
    "  \x02Grand Prix\x03   3 laps against 7 rivals. Start last, finish first.",
    "  \x02Time Trial\x03   3 laps alone against the ghost of your best run.",
    "  \x02Highway Run\x03  Beat the clock through traffic. Checkpoints add time;",
    "               passing cars back to back builds a combo up to x8.",
    "",
    "\x01ON THE ROAD",
    "  \x04Yellow box\x03 ammo  \x05" "Blue can\x03 nitro  \x06Green cross\x03 repair  \x07$\x03 cash",
    "  Cones and barrels hurt; shoot them first. Oil sends you sliding.",
    "  A blaster hit sends any car spinning and slows it down.",
    "",
    "\x01GETTING BETTER",
    "Races earn XP and cash. Every level gives a perk point; new levels unlock",
    "tracks and cars. Buy cars in the Garage, spend perk points in Perks.",
    "Each day brings one challenge with a big reward. Leaders keeps the best",
    "time on every circuit and the best score on every highway.",
    "",
    "Options (\x02O\x03 on the title screen): detail, colors - 16, 256, 24-bit or",
    "HD - and sound, engine and music.  \x02V\x03 switches colors on the title",
    "screen and during a race.  HD (SyncTERM 1.10+) draws the cars as real pixel",
    "sprites; sound and music play in SyncTERM.  Slow connection? Low detail",
    "and 16 colors send the least.",
};

static void show_help(void)
{
    int n = (int)(sizeof HELP / sizeof HELP[0]), first = 0, per = 20;
    for (;;) {
        int i, k, y = 3;
        frame("Help");
        for (i = first; i < n && i < first + per; i++, y++) {
            const char *s = HELP[i];
            int x = 3;
            uint8_t a = ATTR(GRAY, BLACK);
            if (*s == 1) { scr_put(3, y, s + 1, ATTR(YELLOW, BLACK)); continue; }
            for (; *s; s++) {
                switch (*s) {
                    case 2: a = ATTR(WHITE, BLACK); continue;
                    case 3: a = ATTR(GRAY, BLACK); continue;
                    case 4: a = ATTR(YELLOW, BLACK); continue;
                    case 5: a = ATTR(LCYAN, BLACK); continue;
                    case 6: a = ATTR(LGREEN, BLACK); continue;
                    case 7: a = ATTR(YELLOW, BLACK); continue;
                }
                scr_putc(x++, y, (unsigned char)*s, a);
            }
        }
        footer(n > per ? (first ? "Up: previous page   any other key: back" : "Down / Space: more   any other key: back") : "Any key: back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE) return;
        if ((k == KEY_DOWN || k == ' ' || k == KEY_ENTER) && first + per < n) { first += per; continue; }
        if (k == KEY_UP && first) { first = 0; continue; }
        return;
    }
}

/* ------------------------------------------------------------------ */
/*  Garage and perks                                                   */
/* ------------------------------------------------------------------ */
static void show_garage(void)
{
    int sel = g_prof.car, frame_n = 0;
    for (;;) {
        const CarInfo *c = &g_cars[sel];
        char money[24], price[24], line[90];
        int owned = (g_prof.owned >> sel) & 1, avail = car_available(&g_prof, sel), i, k;
        frame("Garage");
        /* the car in a showroom: 16 pixel rows, text rows 3-10 */
        gfx_clear(BLACK);
        if (term_256()) {
            int x, y;
            for (y = 0; y < 14; y++)                       /* the back wall, under two spotlights */
                for (x = 0; x < PX_W; x++) {
                    int d1 = abs(x - 22) * 3 - y * 2, d2 = abs(x - 58) * 3 - y * 2, d = d1 < d2 ? d1 : d2;
                    Color wall = pal_mix(TC(16, 14, 34), TC(46, 26, 72), y * 256 / 13);
                    gfx_plot(x, y, d < 30 ? pal_mix(wall, TC(120, 110, 150), (30 - (d < 0 ? 0 : d)) * 4) : wall);
                }
            for (x = 0; x < PX_W; x++) {                   /* a polished floor, lit in the middle */
                int c = 256 - abs(x - 40) * 6;
                if (c < 0) c = 0;
                gfx_plot(x, 14, pal_mix(TC(58, 60, 72), TC(150, 150, 168), c / 2));
                gfx_plot(x, 15, pal_mix(TC(34, 36, 46), TC(84, 86, 100), c / 2));
            }
        } else {
            gfx_rect(0, 0, PX_W, 4, BLUE);
            for (i = 0; i < 10; i++) gfx_hline(4 + i, 0, PX_W - 1, i < 5 ? BLUE : BLACK);
            gfx_rect(0, 14, PX_W, 2, DGRAY);
        }
        race_draw_car(sel, 40, 15, frame_n);
        gfx_resolve(3);
        scr_fill(1, 11, 80, 14, ' ', ATTR(GRAY, BLACK));
        if (!owned && !avail) scr_center(3, " LOCKED ", ATTR(WHITE, RED));   /* above the car, never under its sprite */
        for (i = 0; i < CAR_COUNT; i++) {
            int o = (g_prof.owned >> i) & 1;
            uint8_t a = i == sel ? ATTR(BLACK, CYAN) : ATTR(o ? WHITE : (car_available(&g_prof, i) ? GRAY : DGRAY), BLACK);
            scr_printf(3, 12 + i, a, " %-14s ", g_cars[i].name);
            scr_put(20, 12 + i, i == g_prof.car ? "\x10 driving" : o ? "  owned" : car_available(&g_prof, i) ? "  for sale" : "  locked", ATTR(i == g_prof.car ? LGREEN : DGRAY, BLACK));
        }
        scr_printf(34, 12, ATTR(YELLOW, BLACK), "%s", c->name);
        scr_put(34, 13, c->blurb, ATTR(GRAY, BLACK));
        scr_put(34, 15, "Top speed", ATTR(DGRAY, BLACK)); bar_cells(46, 15, 20, (c->top - 0.9) / 0.25, ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        scr_put(34, 16, "Accel",     ATTR(DGRAY, BLACK)); bar_cells(46, 16, 20, (c->accel - 0.9) / 0.25, ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        scr_put(34, 17, "Grip",      ATTR(DGRAY, BLACK)); bar_cells(46, 17, 20, (c->grip - 0.9) / 0.25, ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        scr_put(34, 18, "Armor",     ATTR(DGRAY, BLACK)); bar_cells(46, 18, 20, (c->armor + 5) / 20.0, ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        scr_put(34, 19, "Ammo",      ATTR(DGRAY, BLACK)); bar_cells(46, 19, 20, (c->ammo + 5) / 15.0, ATTR(LGREEN, BLACK), ATTR(DGRAY, BLACK));
        fmt_money(g_prof.cash, money, sizeof money);
        fmt_money(c->price, price, sizeof price);
        if (owned) snprintf(line, sizeof line, sel == g_prof.car ? "You're driving this one." : "ENTER: drive this car");
        else if (!avail) snprintf(line, sizeof line, "Unlocks at level %d.  Price %s", c->level_req, price);
        else snprintf(line, sizeof line, "ENTER: buy for %s  (you have %s)", price, money);
        scr_put(34, 21, line, ATTR(owned || avail ? WHITE : DGRAY, BLACK));
        footer("Up/Down choose car   ENTER drive / buy   Q back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        frame_n++;
        if (k == KEY_NONE || k == 'Q' || k == KEY_ESC) return;
        if (term_dir(k) == KEY_UP) sel = (sel + CAR_COUNT - 1) % CAR_COUNT;
        else if (term_dir(k) == KEY_DOWN) sel = (sel + 1) % CAR_COUNT;
        else if (k == KEY_ENTER || k == ' ') {
            if (owned) { g_prof.car = sel; profile_save(&g_prof); }
            else if (avail && g_prof.cash >= c->price) {
                g_prof.cash -= c->price;
                g_prof.owned |= 1u << sel;
                snd_sfx(SFX_BUY);
                g_prof.car = sel;
                {
                    RaceResult none;
                    memset(&none, 0, sizeof none);
                    (void)ach_check(&g_prof, 0, MODE_TT, &none, 0);   /* Collector */
                }
                profile_save(&g_prof);
            }
        }
    }
}

static void show_perks(void)
{
    int sel = 0;
    for (;;) {
        int i, k;
        char line[80];
        frame("Perks");
        scr_printf(3, 4, ATTR(WHITE, BLACK), "Level %d", g_prof.level);
        scr_printf(14, 4, g_prof.perk_points ? ATTR(YELLOW, BLACK) : ATTR(DGRAY, BLACK), "Perk points to spend: %d", g_prof.perk_points);
        scr_put(3, 5, "You get one point every level. Each perk goes up to 3.", ATTR(DGRAY, BLACK));
        for (i = 0; i < PERK_COUNT; i++) {
            int y = 7 + i * 2, j;
            uint8_t a = i == sel ? ATTR(BLACK, CYAN) : ATTR(WHITE, BLACK);
            scr_printf(3, y, a, " %d %-18s ", i + 1, g_perk_name[i]);
            for (j = 0; j < PERK_MAX; j++) scr_putc(27 + j * 2, y, 0xFE, j < g_prof.perks[i] ? ATTR(LGREEN, BLACK) : ATTR(DGRAY, BLACK));
            scr_put(35, y, g_perk_desc[i], ATTR(GRAY, BLACK));
        }
        snprintf(line, sizeof line, "Max damage %d   Ammo %d", max_damage(&g_prof), ammo_capacity(&g_prof));
        scr_put(3, 20, line, ATTR(LCYAN, BLACK));
        footer("Up/Down choose   ENTER or 1-6 spend a point   Q back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE || k == 'Q' || k == KEY_ESC) return;
        if (term_dir(k) == KEY_UP) sel = (sel + PERK_COUNT - 1) % PERK_COUNT;
        else if (term_dir(k) == KEY_DOWN) sel = (sel + 1) % PERK_COUNT;
        else {
            int pick = -1;
            if (k == KEY_ENTER || k == ' ') pick = sel;
            else if (k >= '1' && k <= '6') pick = k - '1';
            if (pick >= 0) {
                sel = pick;
                if (g_prof.perk_points > 0 && g_prof.perks[pick] < PERK_MAX) {
                    g_prof.perks[pick]++;
                    g_prof.perk_points--;
                    profile_save(&g_prof);
                }
            }
        }
    }
}

/* ------------------------------------------------------------------ */
/*  Leaderboards and awards                                            */
/* ------------------------------------------------------------------ */
static void show_interbbs(void);

static void show_boards(int t)
{
    for (;;) {
        BoardEntry e[BOARD_MAX];
        int n = board_load(t, e), i, k;
        char v[24], mine[24];
        frame("Leaders");
        scr_printf(3, 4, ATTR(YELLOW, BLACK), "%s", g_tracks[t].name);
        scr_printf(3 + (int)strlen(g_tracks[t].name) + 2, 4, ATTR(DGRAY, BLACK), "%s  -  %s",
                   g_tracks[t].kind == KIND_HIGHWAY ? "Highway Run" : "Circuit", is_lower_better(t) ? "fastest 3 laps" : "highest score");
        scr_put(5, 6, "RANK  RACER                     CAR             RESULT      DATE", ATTR(DGRAY, BLACK));
        for (i = 0; i < n; i++) {
            uint8_t a = !strcmp(e[i].name, g_prof.name) ? ATTR(LCYAN, BLACK) : ATTR(WHITE, BLACK);
            if (is_lower_better(t)) fmt_time(e[i].value, v, sizeof v); else snprintf(v, sizeof v, "%ld", e[i].value);
            scr_printf(5, 7 + i, i == 0 ? ATTR(YELLOW, BLACK) : a, "%3d.  %-25.25s %-15s %-10s  %04ld-%02ld-%02ld",
                       i + 1, e[i].name, g_cars[e[i].car].name, v, e[i].date / 10000, (e[i].date / 100) % 100, e[i].date % 100);
        }
        if (!n) scr_put(11, 9, "Nobody has a result here yet. Be the first!", ATTR(DGRAY, BLACK));
        if (is_lower_better(t)) fmt_time(g_prof.best_time[t], mine, sizeof mine);
        else snprintf(mine, sizeof mine, "%ld", g_prof.best_score[t]);
        scr_printf(5, 19, ATTR(GRAY, BLACK), "Your best here: %s", (is_lower_better(t) ? g_prof.best_time[t] : g_prof.best_score[t]) ? mine : "none yet");
        if (is_lower_better(t) && g_prof.best_lap[t]) { fmt_time(g_prof.best_lap[t], mine, sizeof mine); scr_printf(40, 19, ATTR(GRAY, BLACK), "Best lap: %s", mine); }
        footer(ibbs_enabled() ? "Left/Right other tracks   I InterBBS   Q back" : "Left/Right other tracks   Q back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE || k == 'Q' || k == KEY_ESC || k == KEY_ENTER) return;
        if (k == 'I' && ibbs_enabled()) { show_interbbs(); continue; }
        if (term_dir(k) == KEY_LEFT || term_dir(k) == KEY_UP) t = (t + TRACK_COUNT - 1) % TRACK_COUNT;
        else if (term_dir(k) == KEY_RIGHT || term_dir(k) == KEY_DOWN || k == ' ') t = (t + 1) % TRACK_COUNT;
    }
}

/* InterBBS boards, laid out like PUMPKO's: a combined first view (so an
 * empty board never hides the other), then a full view of either one. */
static int ibbs_rows(const char *board, int y, int limit, long *age)
{
    IbbsRow rows[20];
    long a;
    int n = ibbs_board(board, rows, limit, &a), i;
    if (a >= 0 && (*age < 0 || a < *age)) *age = a;
    if (a < 0) { scr_put(5, y, "Not synchronized yet.", ATTR(DGRAY, BLACK)); return 0; }
    if (!n) { scr_put(5, y, "No scores on this board yet.", ATTR(DGRAY, BLACK)); return 0; }
    for (i = 0; i < n; i++) {
        int me = !strcmp(rows[i].player, g_prof.name);
        uint8_t at = i == 0 ? ATTR(YELLOW, BLACK) : me ? ATTR(LCYAN, BLACK) : ATTR(WHITE, BLACK);
        scr_printf(3, y + i, at, "%2d.", i + 1);
        scr_printf(7, y + i, ATTR(LMAGENTA, BLACK), "%-20.20s", rows[i].bbs);
        scr_printf(29, y + i, at, "%-20.20s", rows[i].player);
        scr_printf(51, y + i, ATTR(LGREEN, BLACK), "%9ld", rows[i].score);
    }
    return n;
}

static void show_interbbs(void)
{
    int view = 0;                                 /* 0 both, 1 career, 2 highway */
    for (;;) {
        long age = -1;
        int k;
        frame(view == 1 ? "InterBBS - Career" : view == 2 ? "InterBBS - Highway" : "InterBBS");
        scr_put(3, 3, "Racers on every BBS sharing scores through the A-Net Score Hub", ATTR(GRAY, BLACK));
        if (view == 0) {
            scr_put(3, 5, "CAREER POINTS", ATTR(YELLOW, BLACK));
            ibbs_rows(IBBS_CAREER, 6, 6, &age);
            scr_put(3, 13, "HIGHWAY RUN HIGH SCORE", ATTR(YELLOW, BLACK));
            ibbs_rows(IBBS_HIGHWAY, 14, 6, &age);
        } else {
            scr_put(3, 5, view == 1 ? "CAREER POINTS" : "HIGHWAY RUN HIGH SCORE", ATTR(YELLOW, BLACK));
            ibbs_rows(view == 1 ? IBBS_CAREER : IBBS_HIGHWAY, 6, 15, &age);
        }
        if (age >= 0 && age < 120) scr_put(3, 22, "Updated a moment ago.", ATTR(DGRAY, BLACK));
        else if (age >= 0) scr_printf(3, 22, ATTR(DGRAY, BLACK), "Updated %ld minutes ago.", age / 60 > 99999 ? 99999 : age / 60);
        else scr_put(3, 22, "Scores go out in the background; the boards fill in after a sync.", ATTR(DGRAY, BLACK));
        footer("[A] both   [C] career   [H] highway   [Q] back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == 'A') view = 0;
        else if (k == 'C') view = 1;
        else if (k == 'H') view = 2;
        else if (term_dir(k) == KEY_LEFT || term_dir(k) == KEY_RIGHT) view = (view + (term_dir(k) == KEY_RIGHT ? 1 : 2)) % 3;
        else return;
    }
}

static void show_awards(void)
{
    int i, got = 0;
    char line[90];
    frame("Awards");
    for (i = 0; i < ACH_COUNT; i++) {
        int have = (g_prof.achieved >> i) & 1;
        got += have;
        scr_putc(4, 4 + i, have ? 0xFB : 0xFA, have ? ATTR(LGREEN, BLACK) : ATTR(DGRAY, BLACK));
        scr_printf(6, 4 + i, have ? ATTR(YELLOW, BLACK) : ATTR(GRAY, BLACK), "%-16s", g_ach[i].name);
        scr_printf(23, 4 + i, have ? ATTR(WHITE, BLACK) : ATTR(DGRAY, BLACK), "%-44s", g_ach[i].desc);
        scr_printf(68, 4 + i, ATTR(DGRAY, BLACK), "%4ld XP", g_ach[i].reward_xp);
    }
    snprintf(line, sizeof line, "%d of %d earned.   Races %ld   Wins %ld   Podiums %ld   Blaster hits %ld",
             got, ACH_COUNT, g_prof.races, g_prof.wins, g_prof.podiums, g_prof.hits);
    scr_put(4, 20, line, ATTR(LCYAN, BLACK));
    if (g_prof.imported) scr_put(4, 21, "Level, XP and perks carried over from ANetRACE 1.x.", ATTR(DGRAY, BLACK));
    footer("Any key: back");
    scr_flush();
    (void)wait_key(MENU_IDLE_MS);
}

/* ------------------------------------------------------------------ */
/*  After a race                                                       */
/* ------------------------------------------------------------------ */
static const long GP_CASH[8] = { 2000, 1400, 1000, 700, 500, 350, 250, 150 };

static int s_track, s_mode;                                 /* the race being driven */
static void after_race(int t, int mode, const RaceResult *r, int show)      /* show 0: only the books */
{
    const TrackInfo *ti = &g_tracks[t];
    long xp = 0, cash = r->cash, rank = 0;
    int levels, i, y, beat_ghost = 0, daily_won = 0;
    unsigned ach;
    char b[90], money[24];
    Daily d;
    long prev_best = mode == MODE_HIGHWAY ? g_prof.best_score[t] : g_prof.best_time[t];
    long prev_career = g_prof.career, prev_hwy = 0;
    for (i = 0; i < TRACK_COUNT; i++) if (g_prof.best_score[i] > prev_hwy) prev_hwy = g_prof.best_score[i];
    if (!seat_mine()) return;                              /* title_loop says so */

    g_prof.races++;
    g_prof.raced |= 1u << t;
    g_prof.shots += r->shots; g_prof.hits += r->hits; g_prof.passes += r->passes; g_prof.wrecks += r->wrecks;

    if (r->finished) {
        if (mode == MODE_GP) {
            xp = 60 + (9 - r->position) * 15 + r->hits * 5 + r->passes * 5 - (r->damage_taken / 2 > 40 ? 40 : r->damage_taken / 2);
            cash += (long)(GP_CASH[r->position - 1 < 8 ? r->position - 1 : 7] * (0.6 + ti->difficulty));
            if (r->position == 1) g_prof.wins++;
            if (r->position <= 3) g_prof.podiums++;
        } else if (mode == MODE_TT) {
            xp = 50 + r->hits * 3;
            cash += 300;
            beat_ghost = prev_best && r->time_ms < prev_best;
        } else {
            xp = r->score / 200;
            cash += r->score / 25;
        }
        if (xp < 10) xp = 10;
        xp = (long)(xp * (1 + ti->difficulty));
        if (mode == MODE_HIGHWAY) {
            if (r->score > g_prof.best_score[t]) g_prof.best_score[t] = r->score;
            if (r->score > 0) rank = board_submit(t, g_prof.name, r->score, g_prof.car);
        } else {
            if (!g_prof.best_time[t] || r->time_ms < g_prof.best_time[t]) g_prof.best_time[t] = r->time_ms;
            if (r->best_lap_ms && (!g_prof.best_lap[t] || r->best_lap_ms < g_prof.best_lap[t])) g_prof.best_lap[t] = r->best_lap_ms;
            rank = board_submit(t, g_prof.name, r->time_ms, g_prof.car);
        }
        /* career points: about the same for a good Grand Prix as for a good highway run */
        if (mode == MODE_GP) g_prof.career += (9 - r->position) * 250 + (r->position == 1 ? 500 : 0);
        else if (mode == MODE_TT) g_prof.career += 300;
        else g_prof.career += r->score / 10;
    }
    daily_get(&d);
    if (r->finished && g_prof.daily_done != d.day && t == d.track && mode == d.mode) {
        switch (d.goal) {
            case GOAL_TOP3:     daily_won = r->position <= 3; break;
            case GOAL_WIN:      daily_won = r->position == 1; break;
            case GOAL_NODAMAGE: daily_won = r->damage_taken < d.target; break;
            case GOAL_HITS:     daily_won = r->hits >= d.target; break;
            case GOAL_PASSES:   daily_won = r->passes >= d.target; break;
            case GOAL_SCORE:    daily_won = r->score >= d.target; break;
        }
        if (daily_won) { g_prof.daily_done = d.day; xp += d.reward_xp; cash += d.reward_cash; }
    }
    g_prof.cash += cash;
    levels = award_xp(&g_prof, xp);
    ach = ach_check(&g_prof, t, mode, r, beat_ghost);
    for (i = 0; i < ACH_COUNT; i++) if (ach & (1u << i)) levels += award_xp(&g_prof, g_ach[i].reward_xp);
    profile_save(&g_prof);
    if (g_prof.career > prev_career) ibbs_queue(g_prof.name, g_prof.career, IBBS_CAREER);
    if (mode == MODE_HIGHWAY && r->finished && r->score > prev_hwy) ibbs_queue(g_prof.name, r->score, IBBS_HIGHWAY);

    if (!show) return;

    /* the screen */
    frame(g_mode_name[mode]);
    if (!r->finished) snprintf(b, sizeof b, "%s - race abandoned", ti->name);
    else if (mode == MODE_GP) snprintf(b, sizeof b, r->position == 1 ? "VICTORY at %s!" : "%s - finished P%d of 8", ti->name, r->position);
    else if (mode == MODE_TT) snprintf(b, sizeof b, "%s - time trial complete", ti->name);
    else snprintf(b, sizeof b, "%s - time's up!", ti->name);
    if (mode == MODE_GP && r->finished && r->position == 1) snprintf(b, sizeof b, "VICTORY at %s!", ti->name);
    scr_put(3, 4, b, r->finished ? ATTR(YELLOW, BLACK) : ATTR(LRED, BLACK));

    y = 6;
    if (mode != MODE_HIGHWAY) {
        char t1[16], t2[16];
        fmt_time(r->time_ms, t1, sizeof t1);
        fmt_time(r->best_lap_ms, t2, sizeof t2);
        scr_printf(3, y++, ATTR(WHITE, BLACK), "Race time  %-10s  Best lap  %s", r->finished ? t1 : "--", t2);
    } else {
        scr_printf(3, y++, ATTR(WHITE, BLACK), "Score  %-8ld  Distance  %ld.%ld km   Cars passed  %d", r->score, r->distance_m / 1000, (r->distance_m / 100) % 10, r->passes);
    }
    scr_printf(3, y++, ATTR(GRAY, BLACK), "Blaster  %d/%d hits   Pickups %d   Crashes %d   Wrecks %d   Nitro %d",
               r->hits, r->shots, r->pickups, r->crashes, r->wrecks, r->boosts);
    y++;
    if (mode == MODE_GP) {
        char names[10][24];
        unsigned char col[10];
        int n = race_standings(names, col, 8);
        scr_put(3, y, r->finished ? "FINAL ORDER" : "RUNNING ORDER", ATTR(DGRAY, BLACK));
        for (i = 0; i < n; i++) {
            int yy = y + 1 + (i % 4), xx = 3 + (i / 4) * 26;
            scr_printf(xx, yy, ATTR(DGRAY, BLACK), "%d.", i + 1);
            scr_putc(xx + 3, yy, 0xFE, ATTR(col[i], BLACK));
            scr_printf(xx + 5, yy, !strcmp(names[i], "YOU") ? ATTR(LCYAN, BLACK) : ATTR(GRAY, BLACK), "%s", names[i]);
        }
        y += 6;
    }
    if (r->finished) {
        fmt_money(cash, money, sizeof money);
        scr_printf(3, y++, ATTR(LGREEN, BLACK), "+%ld XP    +%s", xp, money);
        if (rank) scr_printf(3, y++, ATTR(LMAGENTA, BLACK), "Leaderboard: #%ld on %s!", rank, ti->name);
        if (beat_ghost) scr_put(3, y++, "You beat your ghost - new personal best.", ATTR(LCYAN, BLACK));
        else if (mode == MODE_TT && !prev_best) scr_put(3, y++, "Your ghost is saved: race it next time.", ATTR(LCYAN, BLACK));
        if (daily_won) scr_put(3, y++, "DAILY CHALLENGE COMPLETE!", ATTR(YELLOW, BLACK));
    }
    for (i = 0; i < ACH_COUNT && y < 21; i++)
        if (ach & (1u << i)) { scr_printf(3, y++, ATTR(YELLOW, BLACK), "\xFB Award: %s  (+%ld XP)", g_ach[i].name, g_ach[i].reward_xp); }
    if (levels > 0 && y < 22) {
        scr_printf(3, y++, ATTR(WHITE, RED), " LEVEL UP!  You are now level %d.  +%d perk point%s ", g_prof.level, levels, levels == 1 ? "" : "s");
        for (i = 0; i < TRACK_COUNT && y < 23; i++)
            if (g_tracks[i].level_req > g_prof.level - levels && g_tracks[i].level_req <= g_prof.level)
                scr_printf(3, y++, ATTR(LGREEN, BLACK), "Track unlocked: %s", g_tracks[i].name);
        for (i = 0; i < CAR_COUNT && y < 23; i++)
            if (g_cars[i].level_req > g_prof.level - levels && g_cars[i].level_req <= g_prof.level)
                scr_printf(3, y++, ATTR(LGREEN, BLACK), "New car for sale in the Garage: %s", g_cars[i].name);
    }
    footer("Press ENTER");
    scr_flush();
    for (;;) {
        int k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE || k == KEY_ENTER || k == ' ' || k == 'Q' || k == KEY_ESC) break;
    }
}

/* ------------------------------------------------------------------ */
/*  Track and mode picker                                              */
/* ------------------------------------------------------------------ */
static void race_menu(int t, int force_mode)
{
    int mode = force_mode >= 0 ? force_mode : MODE_GP;
    for (;;) {
        const TrackInfo *ti = &g_tracks[t];
        int open = track_unlocked(&g_prof, t), k;
        char line[90], best[24];
        if (ti->kind == KIND_HIGHWAY) mode = MODE_HIGHWAY;
        else if (mode == MODE_HIGHWAY) mode = MODE_GP;
        snd_music(MUS_TITLE);

        race_preview(t, 25 * SEG_LEN, ti->kind == KIND_CIRCUIT && open);   /* (no cars to hide the lock) */
        if (!open) {
            char lk[24];
            snprintf(lk, sizeof lk, "LEVEL %d", ti->level_req);
            gfx_text_center2(4, "LOCKED", 2, 2, LRED, BLACK);
            gfx_text_center2(20, lk, 1, 2, WHITE, BLACK);
        }
        gfx_resolve(1);
        /* info panel over the bottom of the picture */
        scr_fill(1, 17, 80, 8, ' ', ATTR(GRAY, BLACK));
        scr_putc(2, 17, 0x11, ATTR(YELLOW, BLACK));
        scr_printf(4, 17, ATTR(YELLOW, BLACK), "%s", ti->name);
        scr_putc(5 + (int)strlen(ti->name), 17, 0x10, ATTR(YELLOW, BLACK));
        scr_printf(52, 17, ATTR(DGRAY, BLACK), "track %d of %d", t + 1, TRACK_COUNT);
        scr_put(4, 18, ti->blurb, ATTR(GRAY, BLACK));
        snprintf(line, sizeof line, "%s   %d lanes   %s   difficulty %d/10   %s",
                 ti->kind == KIND_HIGHWAY ? "Highway" : "Circuit", ti->lanes,
                 ti->kind == KIND_HIGHWAY ? "checkpoints" : "3 laps", (int)(ti->difficulty * 10 + 0.5),
                 g_themes[ti->theme].rain ? "RAIN" : g_themes[ti->theme].fog ? "FOG" : "");
        scr_put(4, 19, line, ATTR(LCYAN, BLACK));
        if (ti->kind == KIND_HIGHWAY) snprintf(best, sizeof best, "%ld", g_prof.best_score[t]);
        else fmt_time(g_prof.best_time[t], best, sizeof best);
        scr_printf(4, 20, ATTR(GRAY, BLACK), "Your best: %s", (ti->kind == KIND_HIGHWAY ? g_prof.best_score[t] : g_prof.best_time[t]) ? best : "none yet");
        {
            BoardEntry e[BOARD_MAX];
            int n = board_load(t, e);
            if (n) {
                if (ti->kind == KIND_HIGHWAY) snprintf(best, sizeof best, "%ld", e[0].value);
                else fmt_time(e[0].value, best, sizeof best);
                scr_printf(36, 20, ATTR(GRAY, BLACK), "Record: %s by %.20s", best, e[0].name);
            }
        }
        if (ti->kind == KIND_CIRCUIT) {
            key_label(4, 22, "[1] Grand Prix", mode == MODE_GP);
            key_label(21, 22, "[2] Time Trial", mode == MODE_TT);
        } else key_label(4, 22, "[1] Highway Run", 1);
        if (open) scr_put(40, 22, "ENTER: start your engine!", ATTR(LGREEN, BLACK));
        else scr_printf(40, 22, ATTR(LRED, BLACK), "Reach level %d to race here.", ti->level_req);
        footer("Left/Right track   Up/Down or 1/2 mode   ENTER race   Q back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE || k == 'Q' || k == KEY_ESC) return;
        if (term_dir(k) == KEY_LEFT) t = (t + TRACK_COUNT - 1) % TRACK_COUNT;
        else if (term_dir(k) == KEY_RIGHT) t = (t + 1) % TRACK_COUNT;
        else if (term_dir(k) == KEY_UP || term_dir(k) == KEY_DOWN) { if (ti->kind == KIND_CIRCUIT) mode = mode == MODE_GP ? MODE_TT : MODE_GP; }
        else if (k == '1') mode = ti->kind == KIND_CIRCUIT ? MODE_GP : MODE_HIGHWAY;
        else if (k == '2' && ti->kind == KIND_CIRCUIT) mode = MODE_TT;
        else if ((k == KEY_ENTER || k == ' ') && open) {
            RaceResult r;
            s_track = t; s_mode = mode;
            if (!race_run(t, mode, &g_prof, &r)) { if (r.finished) after_race(t, mode, &r, 0); return; }      /* hung up */
            scr_invalidate();
            if (r.quit && r.time_ms < 3000) continue;              /* backed out on the grid */
            snd_music(MUS_RESULTS);
            after_race(t, mode, &r, 1);
            return;
        }
    }
}

static void show_daily(void)
{
    Daily d;
    char money[24];
    int k;
    daily_get(&d);
    frame("Daily challenge");
    scr_printf(3, 5, ATTR(YELLOW, BLACK), "Today (UTC), %04ld-%02ld-%02ld", d.day / 10000, (d.day / 100) % 100, d.day % 100);
    scr_put(3, 7, d.text, ATTR(WHITE, BLACK));
    fmt_money(d.reward_cash, money, sizeof money);
    scr_printf(3, 9, ATTR(LGREEN, BLACK), "Reward: %ld XP and %s", d.reward_xp, money);
    if (g_prof.daily_done == d.day) scr_put(3, 11, "\xFB Done for today. A new one arrives tomorrow.", ATTR(LGREEN, BLACK));
    else if (!track_unlocked(&g_prof, d.track)) scr_printf(3, 11, ATTR(LRED, BLACK), "%s opens at level %d - maybe tomorrow's is for you.", g_tracks[d.track].name, g_tracks[d.track].level_req);
    else scr_put(3, 11, "ENTER: race it now", ATTR(WHITE, BLACK));
    scr_put(3, 14, "Every racer, on every BBS, gets the same challenge each day (UTC).", ATTR(DGRAY, BLACK));
    footer("ENTER race   any other key back");
    scr_flush();
    k = wait_key(MENU_IDLE_MS);
    if ((k == KEY_ENTER || k == ' ') && g_prof.daily_done != d.day && track_unlocked(&g_prof, d.track))
        race_menu(d.track, d.mode);
}

/* ------------------------------------------------------------------ */
/*  Options                                                            */
/* ------------------------------------------------------------------ */
static void show_options(void)
{
    for (;;) {
        int k;
        frame("Options");
        scr_put(3, 4, "Your terminal:", ATTR(DGRAY, BLACK));
        scr_printf(18, 4, ATTR(LCYAN, BLACK), "%.60s", caps_describe());
        key_label(5, 7, "[D]etail", 0);
        scr_printf(20, 7, ATTR(WHITE, BLACK), "%s", g_prof.detail ? "FULL scenery and weather" : "LOW (less data, for slow links)");
        key_label(5, 9, "[C]olors", 0);
        scr_printf(20, 9, ATTR(WHITE, BLACK), "%s", caps_color_name(g_prof.colors));
        if (term_24bit()) {                               /* a taste of it */
            int i;
            for (i = 0; i < 24; i++) scr_putc2(46 + i, 9, 0xDD, pal_hsv(i * 15, 220, 255), pal_hsv(i * 15 + 7, 220, 255));
        } else if (term_256()) {
            int i;
            for (i = 0; i < 24; i++) scr_putc2(46 + i, 9, 0xDB, PAL_HUE[i], BLACK);
        }
        if (caps_hd_why_not()) scr_put(20, 10, caps_hd_why_not(), ATTR(YELLOW, BLACK));
        key_label(5, 11, "[S]ound", 0);
        scr_printf(20, 11, ATTR(WHITE, BLACK), "%s", g_prof.sound ? "ON" : "OFF");
        key_label(5, 12, "[E]ngine", 0);
        scr_printf(20, 12, ATTR(WHITE, BLACK), "%s", g_prof.engine ? "ON" : "OFF");
        key_label(5, 13, "[M]usic", 0);
        scr_printf(20, 13, ATTR(WHITE, BLACK), "%s", g_prof.music ? "ON" : "OFF");
        scr_printf(30, 12, ATTR(DGRAY, BLACK), "(%s)", snd_describe());
        scr_put(5, 16, "Colors: Auto uses the most your terminal says it can show.", ATTR(DGRAY, BLACK));
        scr_put(5, 17, "256 and 24-bit give smooth skies, real fog and distance haze;", ATTR(DGRAY, BLACK));
        scr_put(5, 18, "HD (SyncTERM 1.10+) makes every car a detailed pixel sprite.", ATTR(DGRAY, BLACK));
        scr_put(5, 19, "V switches 16 / 256 / 24-bit / HD on the title screen and in a race.", ATTR(DGRAY, BLACK));
        scr_put(5, 21, "On a slow connection, LOW detail and 16 colors send the least.", ATTR(DGRAY, BLACK));
        footer("[D] detail   [C] colors   [S] sound   [E] engine   [M] music   [Q] back");
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == 'D') g_prof.detail = !g_prof.detail;
        else if (k == 'C') { g_prof.colors = (g_prof.colors + 1) % NCOLOR_PREFS; caps_set_color(g_prof.colors); }
        else if (k == 'V') { g_prof.colors = caps_next_color(); caps_set_color(g_prof.colors); }
        else if (k == 'S' || k == 'E' || k == 'M') {
            if (k == 'S') g_prof.sound = !g_prof.sound;
            else if (k == 'E') g_prof.engine = !g_prof.engine;
            else g_prof.music = !g_prof.music;
            g_snd.sound = g_prof.sound; g_snd.engine = g_prof.engine; g_snd.music = g_prof.music;
            snd_apply();
            if (k == 'M' && g_prof.music) snd_music(MUS_TITLE);
            snd_sfx(SFX_CLICK);
        }
        else break;
    }
    profile_save(&g_prof);
}

/* ------------------------------------------------------------------ */
/*  Main loop                                                          */
/* ------------------------------------------------------------------ */
/* this caller came in again and the newer session has the progress: 1, and this one is over */
static int elsewhere(void)
{
    if (seat_mine()) return 0;
    frame("On another node");
    scr_center(10, "You came in again, so this visit ends here.", ATTR(YELLOW, BLACK));
    scr_center(12, "Nothing is lost: go on in your newer call.", ATTR(GRAY, BLACK));
    footer("Any key");
    scr_flush();
    (void)wait_key(15000);
    return 1;
}
static void title_loop(void)
{
    int sel = 0;
    for (;;) {
        int k, pick = -1;
        if (elsewhere()) return;
        snd_music(MUS_TITLE);
        draw_title(sel);
        scr_flush();
        k = wait_key(MENU_IDLE_MS);
        if (k == KEY_NONE) return;
        if (term_dir(k) == KEY_LEFT) { sel = (sel + M_COUNT - 1) % M_COUNT; snd_sfx(SFX_CLICK); continue; }
        if (term_dir(k) == KEY_RIGHT) { sel = (sel + 1) % M_COUNT; snd_sfx(SFX_CLICK); continue; }
        switch (k) {
            case KEY_ENTER: case ' ': pick = sel; break;
            case 'R': pick = M_RACE; break;
            case 'G': pick = M_GARAGE; break;
            case 'P': pick = M_PERKS; break;
            case 'L': pick = M_BOARDS; break;
            case 'A': pick = M_ACH; break;
            case 'D': pick = M_DAILY; break;
            case 'H': case '?': pick = M_HELP; break;
            case 'Q': case KEY_ESC: pick = M_QUIT; break;
            case 'O': pick = M_OPTS; break;
            case 'V':                                     /* the next color depth */
                if (term_24bit() && caps_next_color() == COLOR_16) s_title_note = caps_hd_why_not();      /* HD would have been next */
                g_prof.colors = caps_next_color();
                caps_set_color(g_prof.colors);
                profile_save(&g_prof);
                snd_sfx(SFX_CLICK);
                continue;
        }
        if (pick < 0) continue;
        sel = pick;
        if (pick != M_QUIT && elsewhere()) return;
        switch (pick) {
            case M_RACE: {
                int t, last = 0;
                for (t = 0; t < TRACK_COUNT; t++) if (track_unlocked(&g_prof, t)) last = t;
                race_menu(last >= 0 ? 0 : 0, -1);
                break;
            }
            case M_GARAGE: show_garage(); break;
            case M_PERKS:  show_perks(); break;
            case M_BOARDS: show_boards(0); break;
            case M_ACH:    show_awards(); break;
            case M_DAILY:  show_daily(); break;
            case M_HELP:   show_help(); break;
            case M_OPTS:   show_options(); break;
            case M_QUIT:   return;
        }
        if (!term_online()) return;
    }
}

static void goodbye(void)
{
    frame(NULL);
    gfx_clear(BLACK);
    gfx_text_center2(4, "SEE YOU", 1, 2, YELLOW, RED);
    gfx_text_center2(22, "ON THE GRID", 1, 2, LCYAN, BLACK);
    gfx_resolve(3);
    scr_center(22, "ANetRACE - A-Net Online BBS", ATTR(DGRAY, BLACK));
    scr_flush();
    term_sleep(1200);
}

/* OpenDoors calls this on every exit, a dropped line included */
static void before_exit(void)
{
    RaceResult r;
    if (race_cut(&r)) after_race(s_track, s_mode, &r, 0);      /* gone while rolling to a stop: it still counts */
    if (g_have_prof) profile_save(&g_prof);
    ibbs_spawn_sync();                      /* send this visit's scores */
    pad_stop();
    snd_stop();
    caps_stop();
    term_shutdown();
}

int main(int argc, char *argv[])
{
    char name[40] = "Racer";
    go_home(argc, argv);
#ifndef _WIN32
    /* A caller hanging up must read as lost carrier, not kill the door: two of
     * OpenDoors' socket sends (ODCom.c, the would-block retry and the one-byte
     * send) don't pass MSG_NOSIGNAL, so a frame big enough to fill the socket
     * buffer at the wrong moment raised SIGPIPE and skipped every cleanup. */
    signal(SIGPIPE, SIG_IGN);
#endif
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
    if (argc == 2 && (!strcmp(argv[1], "--version") || !strcmp(argv[1], "-V"))) {
        printf("ANetRACE v%s\n", ANETRACE_VERSION);
        return 0;
    }
    {
        int rc = ibbs_cli(argc, argv);       /* --enroll / --sync / --interbbs-test */
        if (rc >= 0) return rc;
    }
    fix_drop_file(argc, argv);
    od_parse_cmd_line(argc, argv);
    od_control.od_disable |= DIS_NAME_PROMPT | DIS_BPS_SETTING;
    snprintf(od_control.od_prog_name, sizeof od_control.od_prog_name, "ANetRACE");
    od_init();
    drop_cleanup();
    od_control.od_page_pausing = FALSE;
    od_set_statusline(STATUS_NONE);
    od_control.od_before_exit = before_exit;

    if (od_control.user_handle[0]) snprintf(name, sizeof name, "%s", od_control.user_handle);
    else if (od_control.user_name[0]) snprintf(name, sizeof name, "%s", od_control.user_name);

    if (!od_control.user_ansi && !od_control.user_avatar && !od_control.user_rip) {
        od_disp_str("\r\nANetRACE needs an ANSI terminal (80x24).\r\n"
                    "Press C to try anyway, any other key to go back.\r\n");
        if ((od_get_key(TRUE) | 0x20) != 'c') od_exit(0, FALSE);
    }

    if (!profile_load(name, (long)od_control.user_num, &g_prof)) { od_disp_str("\r\nYour racer can't be opened right now; it's safe. Please try again in a moment.\r\n"); od_exit(0, FALSE); return 0; }
    g_have_prof = 1;
    ibbs_spawn_sync();                      /* fresh InterBBS boards for this visit */
    term_init();
    caps_detect();
    caps_start();
    pad_start();
    if (g_prof.colors < 0 || g_prof.colors >= NCOLOR_PREFS) g_prof.colors = COLOR_AUTO;
    caps_set_color(g_prof.colors);
    g_snd.sound = g_prof.sound; g_snd.engine = g_prof.engine; g_snd.music = g_prof.music;
    snd_start();
    title_loop();
    if (term_online()) goodbye();
    od_exit(0, FALSE);
    return 0;
}
