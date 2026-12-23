/* ANetRACE -- pixel layer. See gfx.h. */
#include "gfx.h"
#include "term.h"
#include "pal.h"
#include <string.h>
#include <stdlib.h>

Color g_px[PX_H][PX_W];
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
}

void gfx_plot(int x, int y, Color c)
{
    if (x >= 0 && x < PX_W && y >= 0 && y < PX_H) g_px[y][x] = c;
}

void gfx_hline(int y, int x0, int x1, Color c)
{
    if (y < 0 || y >= PX_H) return;
    if (x0 < 0) x0 = 0;
    if (x1 >= PX_W) x1 = PX_W - 1;
    if (x0 > x1) return;
    for (; x0 <= x1; x0++) g_px[y][x0] = c;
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
            if (mono) { g_px[y][x] = hazed(a); continue; }
            if (ch == 'C') g_px[y][x] = hazed(a);
            else if (ch == 'D') g_px[y][x] = hazed(b);
            else if (ch == 'E') g_px[y][x] = hazed(c);
            else if ((v = hexval(ch)) >= 0) g_px[y][x] = hazed((Color)v);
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
static const char *const car8[]  = { ".D7777D.", "CCCCCCCC", "ccCCCCcc", "D0DDDD0D" };
static const char *const car10[] = { "..DDDDDD..", ".D777777D.", "CCCCCCCCCC", "CccCCCCccC", "DDDDDDDDDD" };
static const char *const car12[] = { "...DDDDDD...", "..D777777D..", ".CCCCCCCCCC.", "CccCCCCCCccC", "DDDDDDDDDDDD", ".00......00." };
static const char *const trk5[]  = { "EEEEE", "ECCCE", "cDDDc" };
static const char *const trk8[]  = { "EEEEEEEE", "ECCCCCCE", "ECCCCCCE", "ECCCCCCE", "cDDDDDDc" };
static const char *const trk11[] = { "EEEEEEEEEEE", "ECCCCDCCCCE", "ECCCCDCCCCE", "ECCCCDCCCCE", "ECCCCDCCCCE", "EcCCCDCCCcE", "DDDDDDDDDDD" };
static const Sprite LOD_CAR[] = { { 4, 2, car4 }, { 6, 3, car6 }, { 8, 4, car8 }, { 10, 5, car10 }, { 12, 6, car12 } };
static const Sprite LOD_TRK[] = { { 5, 3, trk5 }, { 8, 5, trk8 }, { 11, 7, trk11 } };

void gfx_vehicle(int truck, int cx, int bottom_y, int dest_w, int clip_y,
                 Color main_c, Color dark_c, Color trim_c, int mono, Color mono_c)
{
    const Sprite *big = &g_sprites[truck ? SPR_TRUCK_REAR : SPR_CAR_REAR], *s = big;
    const Sprite *lod = truck ? LOD_TRK : LOD_CAR;
    int n = truck ? 3 : 5, i, w = dest_w;
    if (dest_w < 2) return;
    if (dest_w < gfx_sprite_w(big) - 2) {
        s = &lod[0];
        for (i = 1; i < n; i++)                       /* the nearest hand-made size */
            if (abs(lod[i].w - dest_w) <= abs(s->w - dest_w)) s = &lod[i];
        w = s->w;
    }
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
    ".00..........00.",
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
    ".000..........000.",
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

void gfx_player_car(int cx, int bottom_y, int lean, Color main_c, Color dark_c,
                    Color trim_c, int brake_lights, int nitro_flame, int smoke, int frame)
{
    int x0 = cx - PLAYER_W / 2, y0 = bottom_y - PLAYER_H + 1, r, i;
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
        const Sprite *s = &g_sprites[SPR_SMOKE];
        int sx = cx + ((frame / 2) % 2 ? -6 : 5);
        gfx_sprite(s, sx, y0 + 2 - (frame % 3), 8, PX_H, 0, 0, 0);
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
