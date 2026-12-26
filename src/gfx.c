/* ANetRACE -- pixel layer. See gfx.h. */
#include "gfx.h"
#include "term.h"
#include "pal.h"
#include "hd.h"
#include <string.h>
#include <stdlib.h>

Color g_px[PX_H][PX_W];

/* HD bookkeeping.  Every pixel written gets a stamp: how many HD sprites
 * had been placed when it was written.  A sprite placed at layer L that has
 * a pixel stamped later than L under its opaque part was drawn over by
 * something nearer, and can't simply be pasted on top: gfx_hd_settle()
 * makes that draw call fall back to half blocks, and the frame is drawn
 * again.  Draw calls are numbered in order (deterministic for a frame). */
typedef struct { int dx, dy, sx, sy, sw, sh, zoom, flip, ord, layer; } HdBlit;   /* dx, dy: race-view screen pixels */
#define MAXHD 120
#define MAXORD 512
static int g_hd = 0, g_nhb = 0, g_ord = 0, g_layer = 0, g_all_text = 0;
static HdBlit g_hb[MAXHD];
static unsigned short g_stamp[PX_H][PX_W];
static unsigned char g_force[MAXORD];
#ifdef ANR_TESTING
char g_dbg_tag = '?';
static char g_tagbuf[PX_H][PX_W];
long g_dbg_cover[128];                               /* what covered an HD sprite, by tag */
#define PUT(y, x, c) (g_px[y][x] = (c), g_stamp[y][x] = (unsigned short)g_layer, g_tagbuf[y][x] = g_dbg_tag)
#else
#define PUT(y, x, c) (g_px[y][x] = (c), g_stamp[y][x] = (unsigned short)g_layer)
#endif
static Color g_haze_to;
static int   g_haze = 0;
void gfx_set_haze(Color to, int amount) { g_haze_to = to; g_haze = term_256() && amount > 0 ? (amount > 256 ? 256 : amount) : 0; }
/* In 256 / 24-bit color the sprites' DOS colors become a softer, richer
 * version of the same 16 (the full-strength VGA ones look harsh next to a
 * smooth sky); each stays clearly itself, so cars are still told apart. */
static const Color SOFT[16] = {
    TC(8,8,12),     TC(36,64,176),  TC(40,140,62),  TC(32,150,162), TC(184,42,40),  TC(160,52,160), TC(152,92,42),  TC(176,178,186),
    TC(82,84,92),   TC(96,146,255), TC(104,214,104),TC(104,228,240),TC(255,96,84),  TC(240,104,230),TC(255,224,84), TC(246,246,250),
};
static Color soft(Color c) { return term_256() && c < 16 ? SOFT[c] : c; }
static Color hazed(Color c) { c = soft(c); return g_haze ? pal_mix(c, g_haze_to, g_haze) : c; }

void gfx_clear(Color c)
{
    int x, y;
    for (y = 0; y < PX_H; y++) for (x = 0; x < PX_W; x++) g_px[y][x] = c;
    memset(g_stamp, 0, sizeof g_stamp);
    g_nhb = g_ord = g_layer = 0;
}

void gfx_plot(int x, int y, Color c)
{
    if (x >= 0 && x < PX_W && y >= 0 && y < PX_H) PUT(y, x, c);
}

void gfx_hline(int y, int x0, int x1, Color c)
{
    if (y < 0 || y >= PX_H) return;
    if (x0 < 0) x0 = 0;
    if (x1 >= PX_W) x1 = PX_W - 1;
    if (x0 > x1) return;
    for (; x0 <= x1; x0++) PUT(y, x0, c);
}

void gfx_rect(int x, int y, int w, int h, Color c)
{
    int j;
    for (j = 0; j < h; j++) gfx_hline(y + j, x, x + w - 1, c);
}

/* Two pixels per cell.  In 256 / 24-bit color either half can be any
 * color.  In 16 colors a cell's background is one of the 8 dark colors
 * (all 16 with SyncTERM's bright backgrounds), so a bright lower pixel goes
 * in the foreground of a lower half block instead; when both are bright
 * and there are no bright backgrounds the lower one is darkened. */
void gfx_resolve(int first_row)
{
    int x, r, ice = scr_ice_ok();
    for (r = 0; r < PX_H / 2; r++) {
        for (x = 0; x < PX_W; x++) {
            Color tc = g_px[r * 2][x], bc = g_px[r * 2 + 1][x];
            uint8_t t, b;
            if (term_256()) {
                if (tc == bc) scr_putc2(x + 1, first_row + r, ' ', GRAY, tc);
                else scr_putc2(x + 1, first_row + r, 0xDF, tc, bc);
                continue;
            }
            t = term_dos_of(term_x256_of(tc)); b = term_dos_of(term_x256_of(bc));
            if (ice && t != b) { scr_putc(x + 1, first_row + r, 0xDF, ATTR(t, b)); continue; }
            if (t == b) {
                if (t < 8) scr_putc(x + 1, first_row + r, ' ', ATTR(GRAY, t));
                else       scr_putc(x + 1, first_row + r, 0xDB, ATTR(t, BLACK));
            } else if (b < 8) {
                scr_putc(x + 1, first_row + r, 0xDF, ATTR(t, b));
            } else if (t < 8) {
                scr_putc(x + 1, first_row + r, 0xDC, ATTR(b, t));
            } else {
                scr_putc(x + 1, first_row + r, 0xDF, ATTR(t, b - 8));
            }
        }
    }
    term_blit_clear();                               /* this frame's sprites, over the cells just drawn */
    if (g_hd && !g_all_text) {
        int i;
        for (i = 0; i < g_nhb; i++) {
            const HdBlit *h = &g_hb[i];
            if (h->ord < MAXORD && g_force[h->ord]) continue;
            scr_blit(h->dx, h->dy + (first_row - 1) * g_hds->ch, h->sx, h->sy, h->sw, h->sh, h->zoom, h->flip);
        }
    }
    memset(g_force, 0, sizeof g_force);
    g_all_text = 0;
}

/* ------------------------------------------------------------------ */
/*  HD sprites                                                         */
/* ------------------------------------------------------------------ */
void gfx_set_hd(int on) { g_hd = !!on; memset(g_force, 0, sizeof g_force); g_all_text = 0; }
int  gfx_hd(void) { return g_hd; }

/* a race pixel (half a character cell) in screen pixels */
#define HPW (g_hds->cw)
#define HPH (g_hds->ch / 2)

static int hd_ok(int ord) { return g_hd && !g_all_text && (ord >= MAXORD || !g_force[ord]) && g_nhb < MAXHD; }

/* sprite `id` with its frame's top left at view pixel (X, Y), `zoom` times,
 * mirrored if `flip`; nothing at or below view pixel row `limit` */
static void hd_add(int id, int X, int Y, int zoom, int flip, int limit, int ord)
{
    const HdRect *r = &g_hd_rect[id];
    HdBlit h;
    int k;
    if (g_nhb >= MAXHD) return;
    h.sx = r->x; h.sy = r->y; h.sw = r->w; h.sh = r->h; h.zoom = zoom; h.flip = flip; h.ord = ord;
    h.dx = X + (flip ? r->fw - r->ox - r->w : r->ox) * zoom;
    h.dy = Y + r->oy * zoom;
    if (limit > PX_H * HPH) limit = PX_H * HPH;
    if (h.dy < 0) { k = (-h.dy + zoom - 1) / zoom; h.sy += k; h.sh -= k; h.dy += k * zoom; }   /* never over the HUD */
    if (h.dy + h.sh * zoom > limit) h.sh = (limit - h.dy) / zoom;
    if (h.sh <= 0 || h.dx >= PX_W * HPW || h.dx + h.sw * zoom <= 0) return;
    h.layer = g_layer++;
    g_hb[g_nhb++] = h;
}

/* the mask (the PBM in hd_data.c): is sheet pixel (x, y) part of a sprite? */
static int mask_bit(int x, int y)
{
    static const unsigned char *bits = NULL;
    static int w = 0, h = 0;
    if (!bits) {                                       /* "P4\n<w> <h>\n" then the rows */
        const unsigned char *p = g_hds->pbm + 3, *end = g_hds->pbm + g_hds->pbm_size;
        while (p < end && *p >= '0' && *p <= '9') w = w * 10 + (*p++ - '0');
        if (p < end) p++;
        while (p < end && *p >= '0' && *p <= '9') h = h * 10 + (*p++ - '0');
        if (p < end) p++;
        if (w <= 0 || h <= 0 || (long)(end - p) < (long)h * ((w + 7) / 8)) return 1;
        bits = p;
    }
    if (x < 0 || y < 0 || x >= w || y >= h) return 0;
    return (bits[y * ((w + 7) / 8) + x / 8] >> (7 - x % 8)) & 1;
}

/* is any of race pixel (gx, gy) covered by sprite h's opaque pixels? */
static int hd_covers(const HdBlit *h, int gx, int gy)
{
    int x0 = gx * HPW, y0 = gy * HPH, x, y;
    for (y = y0; y < y0 + HPH; y++) {
        int i = y - h->dy;
        if (i < 0 || i >= h->sh * h->zoom) continue;
        for (x = x0; x < x0 + HPW; x++) {
            int j = x - h->dx;
            if (j < 0 || j >= h->sw * h->zoom) continue;
            j /= h->zoom;
            if (mask_bit(h->sx + (h->flip ? h->sw - 1 - j : j), h->sy + i / h->zoom)) return 1;
        }
    }
    return 0;
}

int gfx_hd_settle(int pass)
{
    int i, any = 0;
    if (!g_hd || g_all_text) return 0;
    for (i = 0; i < g_nhb; i++) {
        const HdBlit *h = &g_hb[i];
        int gx0 = h->dx / HPW, gx1 = (h->dx + h->sw * h->zoom - 1) / HPW, gy0 = h->dy / HPH, gy1 = (h->dy + h->sh * h->zoom - 1) / HPH, gx, gy, hit = 0;
        if (h->ord < MAXORD && g_force[h->ord]) continue;
        if (gx0 < 0) gx0 = 0;
        if (gy0 < 0) gy0 = 0;
        if (gx1 >= PX_W) gx1 = PX_W - 1;
        if (gy1 >= PX_H) gy1 = PX_H - 1;
        for (gy = gy0; gy <= gy1 && !hit; gy++)
            for (gx = gx0; gx <= gx1 && !hit; gx++)
                if (g_stamp[gy][gx] > h->layer && hd_covers(h, gx, gy)) {
                    hit = 1;
#ifdef ANR_TESTING
                    g_dbg_cover[g_tagbuf[gy][gx] & 127]++;
#endif
                }
        if (hit) { any = 1; if (h->ord < MAXORD) g_force[h->ord] = 1; else g_all_text = 1; }
    }
    if (any && pass >= 2) g_all_text = 1;              /* still tangled: half blocks this frame */
    return any;
}

/* the size from a ladder of base widths, zoomed 1-8 times, nearest to
 * `want` -- a few percent off is worth it for a sharper, less zoomed one */
static int pick_size(const short *ladder, int n, int want, int *zoom)
{
    int i, z, best = -1, bz = 1, berr = 1 << 30;
    if (want < 1) want = 1;
    for (z = 1; z <= 8; z++)
        for (i = 0; i < n; i++) {
            int err = abs(ladder[i] * z - want) * 100 / want + z * 2;
            if (err < berr) { berr = err; best = i; bz = z; }
        }
    *zoom = bz;
    return best;
}

static int scheme(const unsigned char (*t)[3], int n, Color a, Color b, Color c)
{
    int i;
    for (i = 0; i < n; i++) if (t[i][0] == a && t[i][1] == b && t[i][2] == c) return i;
    return -1;
}

/* a car or truck as an HD sprite: 1 done, 0 not possible (draw half blocks) */
static int hd_vehicle(int truck, int cx, int bottom_y, int dest_w, int clip_y, Color m, Color d, Color t, int ord)
{
    int s, z, size, id, fw, fh;
    if (!hd_ok(ord) || g_haze > 110) return 0;        /* deep in the haze: half blocks fade with it */
    if (dest_w * HPW < 10) return 0;
    if (truck) {
        if ((s = scheme(g_hd_traffic_scheme, HD_TRAFFIC_SCHEMES, m, d, t)) < 0) return 0;
        size = pick_size(g_hd_truck_w, HD_TRUCK_SIZES, dest_w * HPW, &z);
        id = HD_TRUCK(s, size);
    } else if ((s = scheme(g_hd_rival_scheme, HD_RIVAL_SCHEMES, m, d, t)) >= 0) {
        size = pick_size(g_hd_car_w, HD_CAR_SIZES, dest_w * HPW, &z);
        id = HD_SPORT(s, size);
    } else if ((s = scheme(g_hd_traffic_scheme, HD_TRAFFIC_SCHEMES, m, d, t)) >= 0) {
        size = pick_size(g_hd_car_w, HD_CAR_SIZES, dest_w * HPW, &z);
        id = HD_SEDAN(s, size);
    } else return 0;
    fw = g_hd_rect[id].fw * z; fh = g_hd_rect[id].fh * z;
    hd_add(id, cx * HPW - fw / 2, (bottom_y + 1) * HPH - fh, z, 0, clip_y * HPH, ord);
    return 1;
}

void gfx_effect(int kind, int cx, int bottom_y, int dest_w, int clip_y, int frame)
{
    static const int SPR[3] = { SPR_SPARK, SPR_SMOKE, SPR_BOLT };
    int ord = g_ord++;
    if (kind < 0 || kind > FX_BOLT) return;
    if (hd_ok(ord) && g_haze <= 110) {
        int id = kind == FX_SPARK ? HD_SPARK_0 + frame % 3 : kind == FX_SMOKE ? HD_SMOKE_0 + frame % 3 : HD_BOLT_0 + frame % 2;
        int base = g_hd_rect[id].fw, z = (dest_w * HPW + base / 2) / base;
        if (z >= 1) {
            int fw, fh;
            if (z > 4) z = 4;                          /* a bigger burst only gets blockier */
            fw = g_hd_rect[id].fw * z; fh = g_hd_rect[id].fh * z;
            hd_add(id, cx * HPW - fw / 2, (bottom_y + 1) * HPH - fh, z, 0, clip_y * HPH, ord);
            return;
        }
    }
    gfx_sprite(&g_sprites[SPR[kind]], cx, bottom_y, dest_w, clip_y, 0, 0, 0);
}

/* ------------------------------------------------------------------ */
/*  Sprites                                                            */
/* ------------------------------------------------------------------ */
int gfx_sprite_w(const Sprite *s) { return s->w ? s->w : (int)strlen(s->rows[0]); }

static int hexval(char ch)
{
    if (ch >= '0' && ch <= '9') return ch - '0';
    if (ch >= 'a' && ch <= 'f') return ch - 'a' + 10;
    return -1;
}

static void sprite_draw(const Sprite *s, int cx, int bottom_y, int dest_w, int clip_y,
                        int mono, Color a, Color b, Color c)
{
    int dest_h, dx, dy, x0, y0, sw = gfx_sprite_w(s);
    if (dest_w < 1) return;
    if (dest_w > 4 * PX_W) dest_w = 4 * PX_W;
    dest_h = (s->h * dest_w + sw / 2) / sw;
    if (dest_h < 1) dest_h = 1;
    x0 = cx - dest_w / 2;
    y0 = bottom_y - dest_h + 1;
    if (clip_y > PX_H) clip_y = PX_H;
    for (dy = 0; dy < dest_h; dy++) {
        int y = y0 + dy, sy;
        const char *row;
        if (y < 0) continue;
        if (y >= clip_y) break;
        sy = dy * s->h / dest_h;
        row = s->rows[sy];
        for (dx = 0; dx < dest_w; dx++) {
            int x = x0 + dx, v;
            char ch;
            if (x < 0 || x >= PX_W) continue;
            ch = row[dx * sw / dest_w];
            if (ch == '.') continue;
            if (mono) { PUT(y, x, hazed(a)); continue; }
            if (ch == 'C') PUT(y, x, hazed(a));
            else if (ch == 'D') PUT(y, x, hazed(b));
            else if (ch == 'E') PUT(y, x, hazed(c));
            else if (ch == 'T') PUT(y, x, hazed(TC(62, 62, 68)));   /* tires: lighter than the shadow */
            else if ((v = hexval(ch)) >= 0) PUT(y, x, hazed((Color)v));
        }
    }
}

void gfx_sprite(const Sprite *s, int cx, int bottom_y, int dest_w, int clip_y,
                Color main_c, Color dark_c, Color trim_c)
{
    sprite_draw(s, cx, bottom_y, dest_w, clip_y, 0, main_c, dark_c, trim_c);
}

void gfx_sprite_mono(const Sprite *s, int cx, int bottom_y, int dest_w, int clip_y, Color c)
{
    sprite_draw(s, cx, bottom_y, dest_w, clip_y, 1, c, c, c);
}

/* Small vehicles are drawn from hand-made pixel sprites at their own size
 * instead of shrinking the big one (which drops columns at random and turns
 * a car ahead into a shimmering smear): every size keeps a roof, a body and
 * two tail lights. */
static const char *const car4[]  = { ".DD.", "CccC" };
static const char *const car6[]  = { ".D77D.", "CCCCCC", "cDDDDc" };
static const char *const car8[]  = { ".D7777D.", "CCCCCCCC", "ccCCCCcc", "DTDDDDTD" };
static const char *const car10[] = { "..DDDDDD..", ".D777777D.", "CCCCCCCCCC", "CccCCCCccC", "DDDDDDDDDD" };
static const char *const car12[] = { "...DDDDDD...", "..D777777D..", ".CCCCCCCCCC.", "CccCCCCCCccC", "DDDDDDDDDDDD", ".TT......TT." };
static const char *const trk5[]  = { "EEEEE", "ECCCE", "cDDDc" };
static const char *const trk8[]  = { "EEEEEEEE", "ECCCCCCE", "ECCCCCCE", "ECCCCCCE", "cDDDDDDc" };
static const char *const trk11[] = { "EEEEEEEEEEE", "ECCCCDCCCCE", "ECCCCDCCCCE", "ECCCCDCCCCE", "ECCCCDCCCCE", "EcCCCDCCCcE", "DDDDDDDDDDD" };
static const Sprite LOD_CAR[] = { { 4, 2, car4 }, { 6, 3, car6 }, { 8, 4, car8 }, { 10, 5, car10 }, { 12, 6, car12 } };
static const Sprite LOD_TRK[] = { { 5, 3, trk5 }, { 8, 5, trk8 }, { 11, 7, trk11 } };

/* The shadow a vehicle throws on the road: the road under it, darkened, one
 * row deep and a little wider than the car, and a fainter row below that. */
static void road_shadow(int cx, int bottom_y, int w, int clip_y)
{
    int y, x, x0 = cx - w / 2, rows = w >= 8 ? 2 : 1;
    if (clip_y > PX_H) clip_y = PX_H;
    for (y = bottom_y; y < bottom_y + rows; y++) {
        int in = y > bottom_y ? 1 + w / 8 : 0;          /* the lower row is narrower */
        if (y < 0 || y >= clip_y) continue;
        for (x = x0 + in; x < x0 + w - in; x++)
            if (x >= 0 && x < PX_W && g_px[y][x] != PX_NONE)
                PUT(y, x, pal_mix(g_px[y][x], TC(0, 0, 0), (y > bottom_y ? 110 : 170) * (256 - g_haze) / 256));
    }
}

void gfx_vehicle(int truck, int cx, int bottom_y, int dest_w, int clip_y,
                 Color main_c, Color dark_c, Color trim_c, int mono, Color mono_c)
{
    const Sprite *big = &g_sprites[truck ? SPR_TRUCK_REAR : SPR_CAR_REAR], *s = big;
    const Sprite *lod = truck ? LOD_TRK : LOD_CAR;
    int n = truck ? 3 : 5, i, w = dest_w, ord = g_ord++;
    if (dest_w < 2) return;
    if (!mono && hd_vehicle(truck, cx, bottom_y, dest_w, clip_y, main_c, dark_c, trim_c, ord)) return;
    if (dest_w < gfx_sprite_w(big) - 2) {
        s = &lod[0];
        for (i = 1; i < n; i++)                       /* the nearest hand-made size */
            if (abs(lod[i].w - dest_w) <= abs(s->w - dest_w)) s = &lod[i];
        w = s->w;
    }
    if (!mono) road_shadow(cx, bottom_y, w + 2, clip_y); /* without it the car hangs in the air */
    if (w >= 6) {                                      /* a dark outline lifts it off the road */
        sprite_draw(s, cx - 1, bottom_y, w, clip_y, 1, BLACK, BLACK, BLACK);
        sprite_draw(s, cx + 1, bottom_y, w, clip_y, 1, BLACK, BLACK, BLACK);
        sprite_draw(s, cx, bottom_y - 1, w, clip_y, 1, BLACK, BLACK, BLACK);
    }
    if (mono) sprite_draw(s, cx, bottom_y, w, clip_y, 1, mono_c, mono_c, mono_c);
    else      sprite_draw(s, cx, bottom_y, w, clip_y, 0, main_c, dark_c, trim_c);
}

#define SPR(name) static const char *const name[]
/* width 0: measured from the first row when drawn */
#define DEF(name) { 0, (int)(sizeof(name) / sizeof(name[0])), name }

SPR(s_car) = {
    "....DDDDDDDD....",
    "...D77777777D...",
    "..DCCCCCCCCCCD..",
    ".CCCCCCCCCCCCCC.",
    "CCEECCCCCCCCEECC",
    "CccCCC0000CCCccC",
    "DDDDDDDDDDDDDDDD",
    ".TT..........TT.",
};
SPR(s_truck) = {
    "EEEEEEEEEEEEEEEEEE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "ECCCCCCCCCCCCCCCCE",
    "EccCCCCCCCCCCCCccE",
    "DDDDDDDDDDDDDDDDDD",
    ".TTT..........TTT.",
};
SPR(s_palm) = {
    "...a2.....2a....",
    ".2a222a2.2222a2.",
    "2222a22222a22222",
    "2.2.222a222.2.22",
    "2...2..66..2...2",
    ".......66.......",
    "......66........",
    "......66........",
    "......66........",
    ".......66.......",
    ".......66.......",
    ".......66.......",
    "......666.......",
    "......666.......",
};
SPR(s_pine) = {
    ".....aa.....",
    "....a22a....",
    "...a2222a...",
    "....2222....",
    "...a22222...",
    "..a2222222..",
    "...2222222..",
    "..a22222222.",
    ".a222222222.",
    "a22222222222",
    ".....66.....",
    ".....66.....",
};
SPR(s_cactus) = {
    "....aa....",
    "...a22....",
    "...a22..a.",
    ".a.a22..2.",
    ".2.a22.a2.",
    ".2.a22a22.",
    ".22a222...",
    "...a22....",
    "...a22....",
    "...a22....",
    "..6666....",
};
SPR(s_rock) = {
    "....7777......",
    "..77788877....",
    ".7788888887...",
    "778888888887..",
    "78888888888887",
    "88888888888888",
};
SPR(s_tower) = {
    "..88888888888...",
    ".8888888888888..",
    ".8e88e888e8e88..",
    ".88888888888888.",
    ".8e8e888e888e88.",
    ".88888888888888.",
    ".888e8e888e8e88.",
    ".88888888888888.",
    ".8e88888e8e8888.",
    ".88888888888888.",
    ".88e8e8888e8e88.",
    ".88888888888888.",
    ".8e888e8e888e88.",
    ".88888888888888.",
    ".888e8888e8e888.",
    ".88888888888888.",
    ".8e8e8e888e8888.",
    ".88888888888888.",
    "8888888888888888",
};
SPR(s_pylon) = {
    ".dddd.",
    "dffffd",
    ".dddd.",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    "..88..",
    ".8888.",
};
SPR(s_billboard) = {
    "dddddddddddddddddddddddd",
    "d1111111111111111111111d",
    "d111.f.1f..f1fff1fff111d",
    "d111f.f1ff.f1f..11f1111d",
    "d111fff1f.ff1ff.11f1111d",
    "d111f.f1f..f1f..11f1111d",
    "d111f.f1f..f1fff11f1111d",
    "d1111111111111111111111d",
    "dddddddddddddddddddddddd",
    "....88............88....",
    "....88............88....",
    "....88............88....",
    "....88............88....",
};
SPR(s_sign_l) = {
    "eeeeeeeeeeee",
    "eee00ee00eee",
    "ee00ee00eeee",
    "e00ee00eeeee",
    "ee00ee00eeee",
    "eee00ee00eee",
    "eeeeeeeeeeee",
    ".....88.....",
    ".....88.....",
    ".....88.....",
};
SPR(s_sign_r) = {
    "eeeeeeeeeeee",
    "eee00ee00eee",
    "eeee00ee00ee",
    "eeeee00ee00e",
    "eeee00ee00ee",
    "eee00ee00eee",
    "eeeeeeeeeeee",
    ".....88.....",
    ".....88.....",
    ".....88.....",
};
SPR(s_post) = {
    "ff",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
    "77",
};
SPR(s_lamp) = {
    "7777777.",
    "7....eee",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "7.......",
    "8.......",
    "88......",
};
SPR(s_datapost) = {
    ".2222.",
    "2aaaa2",
    "2a00a2",
    "2aaaa2",
    "222222",
    "2b22b2",
    "222222",
    "2a22a2",
    "222222",
    "2b22b2",
    "222222",
    "222222",
};
SPR(s_ammo) = {
    "666666",
    "6eeee6",
    "6e00e6",
    "6eeee6",
    "666666",
};
SPR(s_nitro) = {
    ".ffff.",
    "bbbbbb",
    "b3bb3b",
    "bbbbbb",
    ".3333.",
};
SPR(s_repair) = {
    "222222",
    "22ff22",
    "2ffff2",
    "22ff22",
    "222222",
};
SPR(s_cash) = {
    ".eeee.",
    "ee6.ee",
    ".eee6.",
    "ee.6ee",
    ".eeee.",
};
SPR(s_cone) = {
    "..66..",
    "..66..",
    ".ffff.",
    ".6666.",
    "666666",
    "888888",
};
SPR(s_barrel) = {
    ".cccc.",
    "cccccc",
    "eeeeee",
    "cccccc",
    "eeeeee",
    "cccccc",
    ".4444.",
};
SPR(s_oil) = {
    "...000000...",
    ".0000110000.",
    "000001100000",
    ".0000000000.",
};
SPR(s_bolt) = {
    ".ff.",
    "bffb",
    ".bb.",
};
SPR(s_spark) = {
    "e..f..e.",
    ".e.c.e..",
    "..ccc...",
    "fcceccf.",
    "..ccc...",
    ".e.c.e..",
};
SPR(s_smoke) = {
    "..77....",
    ".7887...",
    "788877..",
    ".78887..",
    "..777...",
};

const Sprite g_sprites[SPR_COUNT] = {
    DEF(s_car), DEF(s_truck),
    DEF(s_palm), DEF(s_pine), DEF(s_cactus), DEF(s_rock), DEF(s_tower), DEF(s_pylon),
    DEF(s_billboard), DEF(s_sign_l), DEF(s_sign_r), DEF(s_post), DEF(s_lamp), DEF(s_datapost),
    DEF(s_ammo), DEF(s_nitro), DEF(s_repair), DEF(s_cash),
    DEF(s_cone), DEF(s_barrel), DEF(s_oil),
    DEF(s_bolt), DEF(s_spark), DEF(s_smoke),
};

/* ------------------------------------------------------------------ */
/*  The player's car                                                   */
/* ------------------------------------------------------------------ */
SPR(s_player) = {
    ".........DDDDDDDDDD.........",
    "........D7777777777D........",
    ".......D777777777777D.......",
    ".....DDCCCCCCCCCCCCCCDD.....",
    "...DCCCCCCCCCCCCCCCCCCCCD...",
    "..CCEEEECCCCCCCCCCCCEEEECC..",
    ".CCCCCCCCCCCCCCCCCCCCCCCCCC.",
    "CLLLLLCCCC00000000CCCCLLLLLC",
    "CCCCCCCCCC0ffffff0CCCCCCCCCC",
    "DDDDDDDDDDDDDDDDDDDDDDDDDDDD",
    "000000.88..........88.000000",
    "000000................000000",
};
#define PLAYER_W 28
#define PLAYER_H 12

void gfx_player_car(int body, int cx, int bottom_y, int lean, Color main_c, Color dark_c,
                    Color trim_c, int brake_lights, int nitro_flame, int smoke, int frame)
{
    int x0 = cx - PLAYER_W / 2, y0 = bottom_y - PLAYER_H + 1, r, i, ord = g_ord++;
    if (body >= 0 && body <= 5 && hd_ok(ord)) {
        /* the same 28 x 12 race pixels, pasted at 2x (112 x 48 in 8x16 cells);
         * leaning left is leaning right, mirrored */
        const HdRect *pr = &g_hd_rect[HD_PLAYER(body, lean != 0)];
        int fw = pr->fw * 2, fh = pr->fh * 2, X = cx * HPW - fw / 2, Y = (bottom_y + 1) * HPH - fh, flip = lean < 0;
        hd_add(HD_PLAYER(body, lean != 0), X, Y, 2, flip, PX_H * HPH, ord);
        if (brake_lights && body < 5) hd_add(HD_BRAKE_0 + body, X, Y, 2, flip, PX_H * HPH, ord);
        if (nitro_flame)
            for (i = 0; i < 2; i++) {
                int px = g_hd_pipe[body][i][0], py = g_hd_pipe[body][i][1], fl = HD_FLAME_0 + (frame + i) % 3;
                if (flip) px = pr->fw - px;
                hd_add(fl, X + px * 2 - g_hd_rect[fl].fw, Y + py * 2 - 10 * HPH / 8, 2, (frame + i) & 1, PX_H * HPH, ord);
            }
        if (smoke) {
            int sm = HD_SMOKE_0 + (frame / 2) % 3;
            hd_add(sm, X + fw / 2 + ((frame / 2) % 2 ? -11 * HPW : 3 * HPW), Y + HPH - (frame % 3) * HPH, 2, frame & 4, PX_H * HPH, ord);
        }
        return;
    }
    for (r = 0; r < PLAYER_H; r++) {
        int shift = r < 6 ? lean * (r < 3 ? 2 : 1) : 0;    /* the body leans into a turn */
        const char *row = s_player[r];
        for (i = 0; i < PLAYER_W; i++) {
            Color v;
            char ch = row[i];
            if (ch == '.') continue;
            switch (ch) {
                case 'C': v = main_c; break;
                case 'D': v = dark_c; break;
                case 'E': v = trim_c; break;
                case 'L': v = brake_lights ? LRED : RED; break;
                default:  v = (Color)hexval(ch);
            }
            gfx_plot(x0 + i + shift, y0 + r, soft(v));
        }
    }
    if (nitro_flame) {                      /* flames from both pipes */
        static const uint8_t fl[3] = { YELLOW, LRED, LCYAN };
        for (i = 0; i < 2; i++) {
            int px = x0 + (i ? 19 : 7);
            gfx_plot(px, y0 + 10, fl[(frame + i) % 3]);
            gfx_plot(px + 1, y0 + 10, fl[(frame + i + 1) % 3]);
            gfx_plot(px, y0 + 11, fl[(frame + i + 2) % 3]);
            gfx_plot(px + 1, y0 + 11, YELLOW);
        }
    }
    if (smoke) {                            /* heavy damage: smoke off the back */
        int sx = cx + ((frame / 2) % 2 ? -6 : 5);
        gfx_sprite(&g_sprites[SPR_SMOKE], sx, y0 + 2 - (frame % 3), 8, PX_H, 0, 0, 0);
    }
}

/* ------------------------------------------------------------------ */
/*  5x7 font                                                           */
/* ------------------------------------------------------------------ */
static const unsigned char FONT_DIG[10][7] = {
    {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E},
    {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, {0x1F,0x02,0x04,0x02,0x01,0x11,0x0E},
    {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E},
    {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, {0x1F,0x01,0x02,0x04,0x08,0x08,0x08},
    {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C},
};
static const unsigned char FONT_AZ[26][7] = {
    {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E},
    {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, {0x1C,0x12,0x11,0x11,0x11,0x12,0x1C},
    {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10},
    {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}, {0x11,0x11,0x11,0x1F,0x11,0x11,0x11},
    {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}, {0x07,0x02,0x02,0x02,0x02,0x12,0x0C},
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, {0x10,0x10,0x10,0x10,0x10,0x10,0x1F},
    {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, {0x11,0x11,0x19,0x15,0x13,0x11,0x11},
    {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10},
    {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11},
    {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, {0x1F,0x04,0x04,0x04,0x04,0x04,0x04},
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, {0x11,0x11,0x11,0x11,0x11,0x0A,0x04},
    {0x11,0x11,0x11,0x15,0x15,0x15,0x0A}, {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11},
    {0x11,0x11,0x11,0x0A,0x04,0x04,0x04}, {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F},
};

static const unsigned char *glyph(char ch)
{
    static const unsigned char bang[7]  = {0x04,0x04,0x04,0x04,0x04,0x00,0x04};
    static const unsigned char colon[7] = {0x00,0x0C,0x0C,0x00,0x0C,0x0C,0x00};
    static const unsigned char dot[7]   = {0x00,0x00,0x00,0x00,0x00,0x0C,0x0C};
    static const unsigned char dash[7]  = {0x00,0x00,0x00,0x1F,0x00,0x00,0x00};
    static const unsigned char slash[7] = {0x01,0x02,0x02,0x04,0x08,0x08,0x10};
    static const unsigned char blank[7] = {0};
    if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 32);
    if (ch >= '0' && ch <= '9') return FONT_DIG[ch - '0'];
    if (ch >= 'A' && ch <= 'Z') return FONT_AZ[ch - 'A'];
    switch (ch) {
        case '!': return bang;
        case ':': return colon;
        case '.': return dot;
        case '-': return dash;
        case '/': return slash;
    }
    return blank;
}

int gfx_text_w(const char *s, int scale) { return gfx_text_w2(s, scale); }
int gfx_text_w2(const char *s, int sx)
{
    int n = (int)strlen(s);
    return n ? n * 6 * sx - sx : 0;
}

int gfx_text(int x, int y, const char *s, int scale, Color c, Color shadow)
{
    return gfx_text2(x, y, s, scale, scale, c, shadow);
}

int gfx_text2(int x, int y, const char *s, int sx, int sy, Color c, Color shadow)
{
    int x0 = x, pass;
    for (pass = shadow == PX_NONE ? 1 : 0; pass < 2; pass++) {
        const char *p;
        int cx = x;
        for (p = s; *p; p++, cx += 6 * sx) {
            const unsigned char *g = glyph(*p);
            int r, b, i, j;
            for (r = 0; r < 7; r++)
                for (b = 0; b < 5; b++)
                    if (g[r] & (0x10 >> b))
                        for (j = 0; j < sy; j++)
                            for (i = 0; i < sx; i++)
                                gfx_plot(cx + b * sx + i + (pass ? 0 : 1), y + r * sy + j + (pass ? 0 : 1), pass ? c : shadow);
        }
        if (pass) x0 = cx - x0 + x0;
    }
    return (int)strlen(s) * 6 * sx;
}

void gfx_text_center2(int y, const char *s, int sx, int sy, Color c, Color shadow)
{
    gfx_text2((PX_W - gfx_text_w2(s, sx)) / 2, y, s, sx, sy, c, shadow);
}

void gfx_text_center(int y, const char *s, int scale, Color c, Color shadow)
{
    gfx_text((PX_W - gfx_text_w(s, scale)) / 2, y, s, scale, c, shadow);
}
