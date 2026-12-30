/* Gamepads and joysticks.  See pad.h. */
#include <string.h>
#include "term.h"
#include "pad.h"

#define MAXPAD 4
typedef struct {
    long id;                                         /* 0 = free */
    unsigned char down[1024];
    int lx, ly, hx, hy, lt, rt;                      /* -32767..32767, hats -1..1, triggers 0..32767 */
    int lt_code, rt_code;                            /* which axes are its triggers */
    int nx, ny;                                      /* the stick as arrows, in the menus */
} Pad;

int g_pad_quiet = 0;
static Pad g_pad[MAXPAD];
static int g_on = 0, g_mode = PAD_MENU;
static const PadKey *g_play = NULL;
static int g_q[32], g_nq = 0;
static int g_used = 0;                               /* the pad was the last thing used */

static void press(int key) { if (key && g_nq < 32) g_q[g_nq++] = key; }

static int button_key(int b);
static int leaning(void);

/* a direction held down repeats, as a key does; not one held across a pause */
static int repeat(void)
{
    static uint64_t at, called;
    static int was;
    uint64_t now = term_now();
    int b = leaning(), key = b ? button_key(b) : 0;
    if (!b || b != was || now - called > 300) at = now + 450;
    else if (key && now >= at) { at = now + 140; called = now; return key; }
    was = b;
    called = now;
    return 0;
}

int pad_key(void)
{
    int k;
    if (!g_nq) return g_on ? repeat() : 0;
    k = g_q[0];
    memmove(g_q, g_q + 1, (size_t)--g_nq * sizeof g_q[0]);
    return k;
}

static int button_key(int b)
{
    int i;
    if (g_mode == PAD_PLAY) {
        for (i = 0; g_play && g_play[i].button; i++) if (g_play[i].button == b) return g_play[i].key;
        return 0;
    }
    switch (b) {
        case PAD_UP: return KEY_UP;      case PAD_DOWN: return KEY_DOWN;
        case PAD_LEFT: return KEY_LEFT;  case PAD_RIGHT: return KEY_RIGHT;
        case PAD_A: return g_mode == PAD_ASK ? 'Y' : KEY_ENTER;
        case PAD_B: return g_mode == PAD_ASK ? 'N' : KEY_ESC;
        case PAD_START: return g_mode == PAD_ASK ? 'N' : KEY_ENTER;
        case PAD_SELECT: return g_mode == PAD_ASK ? 'N' : KEY_ESC;
    }
    return 0;
}

static int unzig(long n) { return (int)((n & 1) ? -((n + 1) / 2) : n / 2); }

static Pad *find(long id)
{
    int i;
    for (i = 0; i < MAXPAD; i++) if (g_pad[i].id == id) return &g_pad[i];
    return NULL;
}

/* a direction as an arrow press, once each time it is reached */
static void arrow(int now, int before, int back, int forth)
{
    if (now && now != before) { g_used = 1; press(button_key(now < 0 ? back : forth)); }
}

static int leaned(int v, int was)                    /* -1, 0, 1; a little loose, so an edge can't chatter */
{
    int limit = was ? 12000 : 19000;
    return v < -limit ? -1 : v > limit ? 1 : 0;
}

void pad_report(const long *v, int nv)
{
    Pad *p;
    if (nv < 2 || v[1] <= 0 || !g_on) return;
    if (v[0] == 1) {
        p = find(v[1]);
        if (!p) p = find(0);
        if (p) { memset(p, 0, sizeof *p); p->id = v[1]; p->lt_code = p->rt_code = -1; }
        return;
    }
    p = find(v[1]);
    if (!p) return;
    if (v[0] == 5) { memset(p, 0, sizeof *p); return; }      /* unplugged: nothing stays held */
    if (nv < 5) return;
    if (v[0] == 2 && v[2] == 3 && nv >= 6 && unzig(v[4]) >= 0) {
        /* an axis that only goes one way from rest is a trigger: Z and RZ on
         * most, BRAKE (left) and GAS (right) on some */
        if (v[3] == 2 || v[3] == 10) p->lt_code = (int)v[3];
        if (v[3] == 5 || v[3] == 9) p->rt_code = (int)v[3];
    } else if (v[0] == 3 && v[2] == 1 && v[3] > 0 && v[3] < (long)sizeof p->down) {
        int b = (int)v[3], d = v[4] != 0;
        if (d) g_used = 1;
        if (d && !p->down[b]) press(button_key(b));
        p->down[b] = (unsigned char)d;
    } else if (v[0] == 3 && v[2] == 3) {
        int a = (int)v[3], val = unzig(v[4]);
        if (a == 0 || a == 1) {
            int *n = a ? &p->ny : &p->nx, now = leaned(val, *n);
            if (a) p->ly = val; else p->lx = val;
            arrow(now, *n, a ? PAD_UP : PAD_LEFT, a ? PAD_DOWN : PAD_RIGHT);
            *n = now;
        }
        /* a pad reported as a hat; one that also has pad buttons is left to those */
        else if (a == 16) { if (!p->down[PAD_LEFT] && !p->down[PAD_RIGHT]) arrow(val, p->hx, PAD_LEFT, PAD_RIGHT); p->hx = val; }
        else if (a == 17) { if (!p->down[PAD_UP] && !p->down[PAD_DOWN]) arrow(val, p->hy, PAD_UP, PAD_DOWN); p->hy = val; }
        else if (a == p->lt_code) { if (val > 16000 && p->lt <= 16000 && !p->down[PAD_LT]) press(button_key(PAD_LT)); p->lt = val; }
        else if (a == p->rt_code) { if (val > 16000 && p->rt <= 16000 && !p->down[PAD_RT]) press(button_key(PAD_RT)); p->rt = val; }
    }
}

static int leaning(void)
{
    int i;
    for (i = 0; i < MAXPAD; i++) {
        const Pad *p = &g_pad[i];
        if (!p->id) continue;
        if (p->ny < 0 || p->hy < 0 || p->down[PAD_UP]) return PAD_UP;
        if (p->ny > 0 || p->hy > 0 || p->down[PAD_DOWN]) return PAD_DOWN;
        if (p->nx < 0 || p->hx < 0 || p->down[PAD_LEFT]) return PAD_LEFT;
        if (p->nx > 0 || p->hx > 0 || p->down[PAD_RIGHT]) return PAD_RIGHT;
    }
    return 0;
}

int pad_mode(int mode) { int old = g_mode; g_mode = mode; return old; }
void pad_play_keys(const PadKey *t) { g_play = t; }

int pad_present(void)
{
    int i;
    if (!g_used) return 0;
    for (i = 0; i < MAXPAD; i++) if (g_pad[i].id) return 1;
    return 0;
}

void pad_keyboard(void) { g_used = 0; }

int pad_letter(int key)
{
    int b = key == 'A' ? PAD_A : key == 'B' ? PAD_B : key == 'X' ? PAD_X : key == 'Y' ? PAD_Y : 0;
    return b && pad_present() && button_key(b) ? button_key(b) : key;
}

#define DEAD 0.16f                                   /* worn sticks don't rest in the middle */
static float axis(int which)
{
    float best = 0;
    int i;
    for (i = 0; i < MAXPAD; i++) {
        const Pad *p = &g_pad[i];
        float v;
        int dir;
        if (!p->id) continue;
        v = (float)(which ? p->ly : p->lx) / 32767.0f;
        v = v > DEAD ? (v - DEAD) / (1 - DEAD) : v < -DEAD ? (v + DEAD) / (1 - DEAD) : 0;
        dir = which ? p->down[PAD_DOWN] - p->down[PAD_UP] : p->down[PAD_RIGHT] - p->down[PAD_LEFT];
        if (!dir) dir = which ? p->hy : p->hx;
        if (dir) v = (float)dir;
        if ((v < 0 ? -v : v) > (best < 0 ? -best : best)) best = v;
    }
    return best < -1 ? -1 : best > 1 ? 1 : best;
}
float pad_x(void) { return axis(0); }
float pad_y(void) { return axis(1); }

static float trigger(int right)
{
    float best = 0;
    int i;
    for (i = 0; i < MAXPAD; i++) {
        const Pad *p = &g_pad[i];
        float v = (float)(right ? p->rt : p->lt) / 32767.0f;
        if (!p->id) continue;
        if (p->down[right ? PAD_RT : PAD_LT] && v < 0.1f) v = 1;      /* triggers that are only buttons */
        if (v > best) best = v;
    }
    return best < 0.1f ? 0 : best > 1 ? 1 : best;
}
float pad_left(void) { return trigger(0); }
float pad_right(void) { return trigger(1); }

int pad_busy(void)
{
    return pad_x() != 0 || pad_y() != 0 || pad_left() > 0 || pad_right() > 0;
}

void pad_start(void)
{
    if (!g_caps.pads || g_on) return;
    memset(g_pad, 0, sizeof g_pad);
    g_nq = 0;
    g_on = 1;
    term_ctl("\x1b[=6h");
}

void pad_stop(void)
{
    uint64_t end = term_now() + 1500;
    if (!g_on) return;
    g_pad_quiet = 0;
    term_ctl("\x1b[=6l\x1b[=6$p");                   /* the answer comes after the last report */
    while (!g_pad_quiet && term_online() && term_now() < end) term_key(50);
    g_on = 0;
    g_nq = 0;
    memset(g_pad, 0, sizeof g_pad);
}
