/* ANetRACE -- pixel layer.
 *
 * The race view is an 80x42 pixel buffer: every text cell holds two
 * pixels, drawn with the CP437 half blocks (0xDF upper, 0xDC lower).
 * gfx_resolve() turns the pixels into cells in term.c's back buffer, so
 * only the cells that changed go out over the wire. */
#ifndef ANR_GFX_H
#define ANR_GFX_H

#include <stdint.h>
#include "term.h"

#define PX_W 80
#define PX_H 42
#define PX_NONE 0xFF                 /* transparent in sprites */

extern Color g_px[PX_H][PX_W];         /* any Color (term.h); PX_NONE is transparent */

void gfx_clear(Color c);
void gfx_hline(int y, int x0, int x1, Color c);      /* inclusive, clipped */
void gfx_rect(int x, int y, int w, int h, Color c);
void gfx_plot(int x, int y, Color c);
/* cells for pixel rows 0..PX_H-1 go to text rows first_row.. */
void gfx_resolve(int first_row);
/* 24-bit haze: while amount (0-256) is set, every sprite pixel is mixed that
 * far toward `to` (distance fog, the horizon's color).  0 turns it off. */
void gfx_set_haze(Color to, int amount);

/* Sprites: rows of characters, '.' transparent, '0'-'9' 'a'-'f' a DOS
 * color, 'C' / 'D' / 'E' the three recolorable shades (main, dark, trim). */
typedef struct {
    int w, h;
    const char *const *rows;
} Sprite;

/* Draw `s` scaled to dest_w pixels wide (height keeps the aspect),
 * centered on cx with its bottom row on bottom_y.  Rows at or below
 * clip_y are not drawn (they are hidden behind nearer road). */
void gfx_sprite(const Sprite *s, int cx, int bottom_y, int dest_w, int clip_y,
                Color main_c, Color dark_c, Color trim_c);
/* the same, with every opaque pixel in one color (ghost car, fog) */
void gfx_sprite_mono(const Sprite *s, int cx, int bottom_y, int dest_w, int clip_y, Color c);

/* a car or truck seen from behind, dest_w pixels wide: hand-made small
 * sprites below full size, a dark outline from 6 pixels up; mono draws it
 * all in mono_c (ghost, fog) */
void gfx_vehicle(int truck, int cx, int bottom_y, int dest_w, int clip_y,
                 Color main_c, Color dark_c, Color trim_c, int mono, Color mono_c);

/* 5x7 pixel font (A-Z 0-9 and a few signs), scaled by `scale`.  Returns
 * the width drawn.  gfx_text_w() measures without drawing. */
int  gfx_text(int x, int y, const char *s, int scale, Color c, Color shadow);
int  gfx_text_w(const char *s, int scale);
void gfx_text_center(int y, const char *s, int scale, Color c, Color shadow);
/* separate horizontal / vertical scale (pixels are square, cells are 1x2) */
int  gfx_text2(int x, int y, const char *s, int sx, int sy, Color c, Color shadow);
int  gfx_text_w2(const char *s, int sx);
void gfx_text_center2(int y, const char *s, int sx, int sy, Color c, Color shadow);

/* sprite library */
enum {
    SPR_CAR_REAR,        /* the cars (player, rivals, traffic) */
    SPR_TRUCK_REAR,
    SPR_PALM, SPR_PINE, SPR_CACTUS, SPR_ROCK, SPR_TOWER, SPR_PYLON,
    SPR_BILLBOARD, SPR_SIGN_L, SPR_SIGN_R, SPR_POST, SPR_LAMP, SPR_DATAPOST,
    SPR_AMMO, SPR_NITRO, SPR_REPAIR, SPR_CASH,
    SPR_CONE, SPR_BARREL, SPR_OIL,
    SPR_BOLT, SPR_SPARK, SPR_SMOKE,
    SPR_COUNT
};
extern const Sprite g_sprites[SPR_COUNT];
int gfx_sprite_w(const Sprite *s);

/* the player's car, drawn at a fixed size; lean -1/0/+1 for steering.
 * body: which car (0-4; 5 burnt out) for its HD sprite, -1 half blocks only */
void gfx_player_car(int body, int cx, int bottom_y, int lean, Color main_c, Color dark_c,
                    Color trim_c, int brake_lights, int nitro_flame, int smoke, int frame);

/* sparks, smoke, a shot: dest_w pixels wide, like a sprite */
enum { FX_SPARK, FX_SMOKE, FX_BOLT };
void gfx_effect(int kind, int cx, int bottom_y, int dest_w, int clip_y, int frame);

/* HD (caps.c turns it on): the cars and effects become SyncTERM pixel
 * sprites, pasted by gfx_resolve() through term.c.  If something nearer is
 * drawn over one in half blocks, gfx_hd_settle() returns 1: draw the frame
 * again (same random numbers), with those calls as half blocks.  Call it
 * after drawing, before gfx_resolve(); pass counts from 0. */
void gfx_set_hd(int on);
int  gfx_hd(void);
int  gfx_hd_settle(int pass);

#endif
