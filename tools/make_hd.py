#!/usr/bin/env python3
"""ANetRACE HD sprites: writes src/hd_data.c and src/hd.h -- one sprite sheet
for SyncTERM's pixel APCs, as a lossless JPEG XL (for SyncTERM builds that
decode JXL) and as a PPM (for the rest), with a PBM mask for both: SyncTERM
ignores a JXL's alpha.
Needs Pillow and cjxl (libjxl-tools).

  python3 tools/make_hd.py [--png sheet.png]

Sheet pixels are screen pixels: an 8x16 text cell is 8 x 16 of them, and one
pixel of the race view (a half block) is 8 x 8.  There is a sheet like
that for each size of cell SyncTERM's screen modes have (CELLS): the same art,
sampled so that it covers the same cells.  The player's car is drawn at
half size and pasted with ZX=2 ZY=2; the other cars come in a ladder of base
sizes that the game zooms by whole numbers, so every distance has a size within
about 12% of the true one.

Everything is drawn at 8x and shrunk, so edges are smooth.  Edge pixels are
blended over road gray and the mask keeps alpha >= 50%.  PPM samples are
BT.709-encoded (SyncTERM decodes them so), the JXL is sRGB.

The art is original: rear views of five player bodies, rival sports cars,
traffic sedans and box trucks, and the effects (brake lights, nitro, smoke,
sparks, shots)."""
import hashlib, math, pathlib, subprocess, sys, tempfile
from PIL import Image, ImageDraw, ImageFilter

S = 8                      # supersampling
SHEET_W = 512
CELLS = [(8, 16),          # 80x25, LCD 80x25, 80x30, 132x37 and others
         (9, 16),          # VGA 80x25
         (8, 14),          # EGA 80x25, 80x28, 132x28, 132x34
         (8, 8)]           # 80x43, 80x50, 80x60, CGA 80x25, 132x50 ...
CELL_W, CELL_H = CELLS[0]  # the one being drawn
def X(w): return max(1, (w * CELL_W * 2 + 8) // 16)      # a width in its pixels
def Y(h): return max(1, (h * CELL_H * 2 + 16) // 32)     # and a height
ROAD = (74, 76, 84)        # what PPM edge pixels are blended over

# DOS color -> paint (the game's 24-bit "soft" palette, gfx.c SOFT[])
SOFT = [(8, 8, 12), (36, 64, 176), (40, 140, 62), (32, 150, 162), (184, 42, 40), (160, 52, 160), (152, 92, 42), (176, 178, 186),
        (82, 84, 92), (96, 146, 255), (104, 214, 104), (104, 228, 240), (255, 96, 84), (240, 104, 230), (255, 224, 84), (246, 246, 250)]
BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, GRAY, DGRAY, LBLUE, LGREEN, LCYAN, LRED, LMAGENTA, YELLOW, WHITE = range(16)

# must match race.c: RIVALS[] (then the boss), TRAFFIC_COLORS[]; profile.c g_cars[]
RIVAL_SCHEMES = [(LBLUE, BLUE, WHITE), (YELLOW, BROWN, WHITE), (WHITE, GRAY, LRED), (LGREEN, GREEN, WHITE),
                 (LRED, RED, YELLOW), (LMAGENTA, MAGENTA, WHITE), (LCYAN, CYAN, WHITE), (DGRAY, BLACK, LRED)]
TRAFFIC_SCHEMES = [(GRAY, DGRAY, WHITE), (BROWN, RED, YELLOW), (CYAN, BLUE, WHITE), (WHITE, GRAY, DGRAY),
                   (GREEN, DGRAY, LGREEN), (MAGENTA, BLUE, LMAGENTA), (YELLOW, BROWN, WHITE), (RED, BLACK, LRED)]
PLAYER_CARS = [(LBLUE, BLUE, WHITE), (LRED, RED, YELLOW), (LGREEN, GREEN, WHITE), (DGRAY, BLACK, LMAGENTA), (YELLOW, BROWN, WHITE)]

CAR_SIZES = [12, 16, 20, 24, 28, 32, 40, 48, 64, 96]  # widths; height w/2
TRUCK_SIZES = [16, 24, 32, 40, 48, 64]               # height w*11/18
PLAYER_W, PLAYER_H = 112, 48                          # pasted at 2x: 28 x 12 race pixels


# ------------------------------------------------------------------ drawing
def lerp(a, b, t): return tuple(round(a[i] + (b[i] - a[i]) * t) for i in range(3))
def shade(c, k): return lerp(c, (255, 255, 255), k) if k >= 0 else lerp(c, (0, 0, 0), -k)
def rgba(c, a=255): return (c[0], c[1], c[2], a)


class Canvas:
    """normalized coordinates: u across (0 left, 1 right), v down (0 top, 1 bottom)"""
    def __init__(s, w, h):
        s.w, s.h = w * S, h * S
        s.im = Image.new('RGBA', (s.w, s.h), (0, 0, 0, 0))
        s.d = ImageDraw.Draw(s.im)

    def P(s, pts): return [(u * s.w, v * s.h) for u, v in pts]

    def poly(s, pts, col, a=255): s.d.polygon(s.P(pts), fill=rgba(col, a))
    def rect(s, u0, v0, u1, v1, col, a=255, r=0):
        box = [u0 * s.w, v0 * s.h, u1 * s.w, v1 * s.h]
        rad = min(r * s.h, (box[2] - box[0]) / 2 - 1, (box[3] - box[1]) / 2 - 1)
        if rad >= 1: s.d.rounded_rectangle(box, radius=int(rad), fill=rgba(col, a))
        else: s.d.rectangle(box, fill=rgba(col, a))
    def ellipse(s, u0, v0, u1, v1, col, a=255): s.d.ellipse([u0 * s.w, v0 * s.h, u1 * s.w, v1 * s.h], fill=rgba(col, a))
    def line(s, pts, col, width, a=255): s.d.line(s.P(pts), fill=rgba(col, a), width=max(1, round(width * s.h)))

    def grad(s, pts, top, bottom, v0=None, v1=None, alpha=255):
        """a polygon filled with a vertical gradient"""
        m = Image.new('L', (s.w, s.h), 0)
        ImageDraw.Draw(m).polygon(s.P(pts), fill=alpha)
        vs = [p[1] for p in pts]
        a, b = (min(vs) if v0 is None else v0) * s.h, (max(vs) if v1 is None else v1) * s.h
        g = Image.new('RGBA', (s.w, s.h))
        gd = ImageDraw.Draw(g)
        for y in range(s.h):
            t = 0 if b <= a else min(1, max(0, (y - a) / (b - a)))
            gd.line([(0, y), (s.w, y)], fill=rgba(lerp(top, bottom, t)))
        s.im.paste(g, (0, 0), m)

    def glow(s, u, v, ru, rv, col, a=160):
        """a soft light halo"""
        g = Image.new('RGBA', (s.w, s.h), (0, 0, 0, 0))
        ImageDraw.Draw(g).ellipse([(u - ru) * s.w, (v - rv) * s.h, (u + ru) * s.w, (v + rv) * s.h], fill=rgba(col, a))
        g = g.filter(ImageFilter.GaussianBlur(radius=max(1, min(ru * s.w, rv * s.h) * 0.45)))
        s.im.alpha_composite(g)

    def outline(s, width=0.035, col=(10, 10, 14)):
        """a dark rim around everything drawn so far, so the car lifts off the road"""
        a = s.im.split()[3]
        grown = a.filter(ImageFilter.MaxFilter(max(3, round(width * s.h) | 1)))
        rim = Image.new('RGBA', (s.w, s.h), rgba(col))
        rim.putalpha(grown)
        rim.alpha_composite(s.im)
        s.im = rim
        s.d = ImageDraw.Draw(s.im)

    def done(s, w, h):
        return s.im.resize((w, h), Image.LANCZOS)


# ------------------------------------------------------------------ cars (rear views)
GLASS_TOP, GLASS_BOT = (40, 52, 74), (120, 146, 176)

def tires(c, u0, u1, v0, inner=0.16):
    tire, tread = (18, 18, 22), (58, 58, 66)
    for a, b in ((u0, u0 + inner), (u1 - inner, u1)):
        c.rect(a, v0, b, 1.0, tire, r=0.08)
        for k in range(3):
            y = v0 + (1 - v0) * (0.25 + 0.25 * k)
            c.line([(a + 0.02, y), (b - 0.02, y)], tread, 0.025)

def shadow(c, a=110):
    c.ellipse(0.0, 0.84, 1.0, 1.04, (0, 0, 0), a)

def tail_lights(c, boxes, lit=False):
    for u0, v0, u1, v1 in boxes:
        if lit:
            c.glow((u0 + u1) / 2, (v0 + v1) / 2, (u1 - u0) * 0.95, (v1 - v0) * 1.6, (255, 40, 30), 170)
            c.rect(u0, v0, u1, v1, (255, 70, 56), r=0.03)
            c.rect(u0 + (u1 - u0) * 0.15, v0 + (v1 - v0) * 0.25, u1 - (u1 - u0) * 0.15, v1 - (v1 - v0) * 0.3, (255, 210, 190), r=0.02)
        else:
            c.rect(u0, v0, u1, v1, (120, 18, 20), r=0.03)
            c.rect(u0 + (u1 - u0) * 0.08, v0 + (v1 - v0) * 0.2, u1 - (u1 - u0) * 0.08, v0 + (v1 - v0) * 0.45, (190, 46, 44), r=0.02)

def plate(c, u0, v0, u1, v1):
    c.rect(u0, v0, u1, v1, (214, 216, 206), r=0.02)
    c.rect(u0 + 0.01, v0 + (v1 - v0) * 0.35, u1 - 0.01, v0 + (v1 - v0) * 0.62, (60, 70, 120))

def pipe(c, u, v, r):
    c.ellipse(u - r, v - r * 1.6, u + r, v + r * 1.6, (150, 150, 158))
    c.ellipse(u - r * 0.6, v - r, u + r * 0.6, v + r, (14, 14, 16))

def glass(c, pts, lean=0.0):
    c.grad(pts, GLASS_TOP, GLASS_BOT)
    vs = [p[1] for p in pts]; us = [p[0] for p in pts]
    v0, v1, u0, u1 = min(vs), max(vs), min(us), max(us)
    k = u0 + (u1 - u0) * (0.25 + lean)               # a streak of sky across it
    c.poly([(k, v0), (k + (u1 - u0) * 0.12, v0), (k - (u1 - u0) * 0.04, v1), (k - (u1 - u0) * 0.16, v1)], (220, 232, 246), 70)

def body_grad(c, pts, main, v0=None, v1=None):
    c.grad(pts, shade(main, 0.28), shade(main, -0.35), v0, v1)

def sheen(c, u0, u1, v):
    c.poly([(u0, v), (u1, v), (u1 - 0.02, v + 0.035), (u0 + 0.02, v + 0.035)], (255, 255, 255), 90)


# Each body returns the info the game needs: tail light boxes (for the brake
# overlay) and exhaust positions (for nitro flames), in normalized units.

def body_coupe(c, main, dark, trim, lean=0.0, lit=False, wrecked=False, spoiler=True):
    L = lean * 0.085
    shadow(c)
    tires(c, 0.04, 0.96, 0.66)
    body = [(0.10, 0.36), (0.90, 0.36), (1.0, 0.56), (1.0, 0.84), (0.0, 0.84), (0.0, 0.56)]
    body_grad(c, body, main)
    c.grad([(0.0, 0.70), (1.0, 0.70), (0.98, 0.88), (0.02, 0.88)], shade(dark, 0.1), shade(dark, -0.4))   # bumper
    cab = [(0.30 + L, 0.06), (0.70 + L, 0.06), (0.84 + L * 0.5, 0.38), (0.16 + L * 0.5, 0.38)]
    body_grad(c, cab, shade(main, -0.08), 0.06, 0.40)
    glass(c, [(0.33 + L, 0.11), (0.67 + L, 0.11), (0.77 + L * 0.5, 0.34), (0.23 + L * 0.5, 0.34)], lean * 0.1)
    sheen(c, 0.12, 0.88, 0.40)
    for k in (-0.035, 0.035):                          # racing stripes over the boot
        c.poly([(0.5 + k - 0.025 + L * 0.5, 0.36), (0.5 + k + 0.025 + L * 0.5, 0.36), (0.5 + k + 0.03, 0.70), (0.5 + k - 0.03, 0.70)], SOFT[trim], 220)
    lights = [(0.04, 0.47, 0.30, 0.58), (0.70, 0.47, 0.96, 0.58)]
    tail_lights(c, lights, lit)
    plate(c, 0.40, 0.60, 0.60, 0.70)
    pipes = [(0.28, 0.80), (0.72, 0.80)]
    for u, v in pipes: pipe(c, u, v, 0.03)
    if spoiler:
        c.rect(0.06, 0.345, 0.94, 0.395, shade(SOFT[trim], -0.1), r=0.02)     # a lip spoiler on the boot
        c.rect(0.06, 0.345, 0.94, 0.36, shade(SOFT[trim], 0.3))
    if wrecked: scorch(c)
    return lights, pipes

def body_wedge(c, main, dark, trim, lean=0.0, lit=False):
    """Red Fury: a low wedge under a tall rear wing"""
    L = lean * 0.085
    shadow(c)
    tires(c, 0.03, 0.97, 0.64, 0.17)
    body = [(0.06, 0.44), (0.94, 0.44), (1.0, 0.60), (1.0, 0.84), (0.0, 0.84), (0.0, 0.60)]
    body_grad(c, body, main)
    cab = [(0.34 + L, 0.22), (0.66 + L, 0.22), (0.80 + L * 0.5, 0.46), (0.20 + L * 0.5, 0.46)]
    body_grad(c, cab, shade(main, -0.1), 0.2, 0.46)
    glass(c, [(0.37 + L, 0.26), (0.63 + L, 0.26), (0.73 + L * 0.5, 0.43), (0.27 + L * 0.5, 0.43)], lean * 0.1)
    c.grad([(0.0, 0.72), (1.0, 0.72), (0.96, 0.90), (0.04, 0.90)], (40, 40, 46), (12, 12, 14))       # diffuser
    for u in (0.30, 0.42, 0.58, 0.70): c.rect(u - 0.006, 0.74, u + 0.006, 0.89, (70, 70, 78))
    sheen(c, 0.08, 0.92, 0.47)
    lights = [(0.05, 0.52, 0.34, 0.60), (0.66, 0.52, 0.95, 0.60)]
    tail_lights(c, lights, lit)
    plate(c, 0.41, 0.62, 0.59, 0.71)
    for u in (0.24 + L * 0.3, 0.76 + L * 0.3):        # the wing's posts and the wing
        c.rect(u - 0.018, 0.10, u + 0.018, 0.46, (26, 26, 30))
    c.grad([(0.0, 0.03), (1.0, 0.03), (1.0, 0.13), (0.0, 0.13)], shade(SOFT[trim], 0.25), shade(SOFT[trim], -0.35))
    c.rect(0.0, 0.0, 0.04, 0.16, (26, 26, 30)); c.rect(0.96, 0.0, 1.0, 0.16, (26, 26, 30))
    pipes = [(0.44, 0.82), (0.56, 0.82)]
    for u, v in pipes: pipe(c, u, v, 0.028)
    return lights, pipes

def body_muscle(c, main, dark, trim, lean=0.0, lit=False):
    """Green Machine: wide and square, armor plates and a roll bar"""
    L = lean * 0.075
    shadow(c, 130)
    tires(c, 0.02, 0.98, 0.62, 0.2)
    body = [(0.06, 0.34), (0.94, 0.34), (1.0, 0.44), (1.0, 0.86), (0.0, 0.86), (0.0, 0.44)]
    body_grad(c, body, main)
    cab = [(0.24 + L, 0.06), (0.76 + L, 0.06), (0.86 + L * 0.5, 0.36), (0.14 + L * 0.5, 0.36)]
    body_grad(c, cab, shade(main, -0.12), 0.06, 0.36)
    glass(c, [(0.28 + L, 0.11), (0.72 + L, 0.11), (0.80 + L * 0.5, 0.33), (0.20 + L * 0.5, 0.33)], lean * 0.1)
    for k in range(5):                                 # louvres over the glass
        y = 0.14 + k * 0.04
        c.line([(0.26 + L, y), (0.78 + L * 0.6, y)], (24, 30, 26), 0.018)
    c.line([(0.18 + L * 0.5, 0.38), (0.30 + L, 0.02), (0.70 + L, 0.02), (0.82 + L * 0.5, 0.38)], (50, 52, 56), 0.035)   # roll bar
    c.grad([(0.0, 0.66), (1.0, 0.66), (1.0, 0.88), (0.0, 0.88)], (120, 124, 130), (52, 54, 60))     # steel bumper
    for u in (0.08, 0.30, 0.70, 0.92): c.ellipse(u - 0.015, 0.75, u + 0.015, 0.79, (200, 204, 210))  # rivets
    c.rect(0.45 + L * 0.5, 0.34, 0.55 + L * 0.5, 0.66, SOFT[trim], 200)
    sheen(c, 0.08, 0.92, 0.38)
    lights = [(0.05, 0.46, 0.26, 0.60), (0.74, 0.46, 0.95, 0.60)]
    tail_lights(c, lights, lit)
    plate(c, 0.38, 0.52, 0.62, 0.63)
    pipes = [(0.20, 0.84), (0.80, 0.84)]
    for u, v in pipes: pipe(c, u, v, 0.034)
    return lights, pipes

def body_stealth(c, main, dark, trim, lean=0.0, lit=False):
    """Black Phantom: faceted panels and a neon light bar"""
    L = lean * 0.085
    shadow(c)
    tires(c, 0.04, 0.96, 0.66)
    body = [(0.14, 0.40), (0.86, 0.40), (1.0, 0.58), (0.96, 0.86), (0.04, 0.86), (0.0, 0.58)]
    body_grad(c, body, (58, 60, 70))
    c.poly([(0.0, 0.58), (0.14, 0.40), (0.32, 0.62), (0.10, 0.86)], (40, 42, 50))        # facets
    c.poly([(1.0, 0.58), (0.86, 0.40), (0.68, 0.62), (0.90, 0.86)], (34, 36, 44))
    cab = [(0.36 + L, 0.12), (0.64 + L, 0.12), (0.84 + L * 0.5, 0.42), (0.16 + L * 0.5, 0.42)]
    c.poly(cab, (30, 31, 38))
    glass(c, [(0.39 + L, 0.17), (0.61 + L, 0.17), (0.74 + L * 0.5, 0.39), (0.26 + L * 0.5, 0.39)], lean * 0.1)
    neon = SOFT[trim]
    c.glow(0.5, 0.53, 0.42, 0.05, neon, 120)
    c.rect(0.10, 0.515, 0.90, 0.545, shade(neon, 0.35))
    sheen(c, 0.16, 0.84, 0.43)
    lights = [(0.06, 0.60, 0.28, 0.68), (0.72, 0.60, 0.94, 0.68)]
    tail_lights(c, lights, lit)
    plate(c, 0.41, 0.64, 0.59, 0.73)
    c.rect(0.04, 0.78, 0.96, 0.86, (16, 16, 20))
    pipes = [(0.36, 0.82), (0.64, 0.82)]
    for u, v in pipes: pipe(c, u, v, 0.026)
    return lights, pipes

def body_super(c, main, dark, trim, lean=0.0, lit=False):
    """Gold Vector: a low supercar, quad round lights, a center exhaust"""
    L = lean * 0.085
    shadow(c)
    tires(c, 0.03, 0.97, 0.66, 0.17)
    body = [(0.08, 0.46), (0.92, 0.46), (1.0, 0.58), (1.0, 0.84), (0.0, 0.84), (0.0, 0.58)]
    body_grad(c, body, main)
    cab = [(0.36 + L, 0.20), (0.64 + L, 0.20), (0.86 + L * 0.5, 0.48), (0.14 + L * 0.5, 0.48)]
    body_grad(c, cab, shade(main, -0.15), 0.2, 0.48)
    glass(c, [(0.39 + L, 0.24), (0.61 + L, 0.24), (0.76 + L * 0.5, 0.45), (0.24 + L * 0.5, 0.45)], lean * 0.1)
    for k in range(4):                                  # engine-cover slats
        y = 0.28 + k * 0.04
        c.line([(0.42 + L, y), (0.58 + L, y)], (30, 26, 10), 0.012)
    c.grad([(0.0, 0.70), (1.0, 0.70), (0.96, 0.90), (0.04, 0.90)], (34, 32, 28), (10, 10, 10))
    for u in (0.2, 0.32, 0.68, 0.8): c.rect(u - 0.006, 0.72, u + 0.006, 0.89, (90, 84, 60))
    c.rect(0.02, 0.43, 0.98, 0.47, shade(SOFT[trim], -0.2), r=0.02)                       # a lip spoiler
    sheen(c, 0.10, 0.90, 0.49)
    lights = [(0.05, 0.52, 0.15, 0.64), (0.17, 0.52, 0.27, 0.64), (0.73, 0.52, 0.83, 0.64), (0.85, 0.52, 0.95, 0.64)]
    if lit:
        for b in lights: tail_lights(c, [b], True)
    else:
        for u0, v0, u1, v1 in lights:
            c.ellipse(u0, v0, u1, v1, (120, 18, 20)); c.ellipse(u0 + 0.02, v0 + 0.02, u1 - 0.02, v1 - 0.03, (196, 46, 42))
    plate(c, 0.40, 0.58, 0.60, 0.67)
    pipes = [(0.46, 0.80), (0.54, 0.80)]
    for u, v in pipes: pipe(c, u, v, 0.03)
    return lights, pipes

def scorch(c):
    """burnt paint, a cracked window"""
    g = Image.new('RGBA', (c.w, c.h), (0, 0, 0, 0))
    d = ImageDraw.Draw(g)
    for k in range(9):
        u, v, r = [(0.2, 0.5, 0.1), (0.7, 0.6, 0.12), (0.5, 0.45, 0.08), (0.85, 0.5, 0.07), (0.1, 0.65, 0.08),
                   (0.4, 0.75, 0.1), (0.62, 0.2, 0.06), (0.35, 0.25, 0.05), (0.55, 0.55, 0.09)][k]
        d.ellipse([(u - r) * c.w, (v - r) * c.h, (u + r) * c.w, (v + r) * c.h], fill=(12, 10, 8, 150))
    g = g.filter(ImageFilter.GaussianBlur(radius=c.h * 0.03))
    a = c.im.split()[3]
    c.im = Image.composite(Image.alpha_composite(c.im, g), c.im, a)
    c.d = ImageDraw.Draw(c.im)
    c.line([(0.40, 0.14), (0.47, 0.22), (0.44, 0.30), (0.52, 0.34)], (230, 234, 240), 0.012)
    c.line([(0.47, 0.22), (0.58, 0.18)], (230, 234, 240), 0.012)

def ai_sport(c, main, dark, trim):
    body_coupe(c, main, dark, trim)

def ai_sedan(c, main, dark, trim):
    shadow(c)
    tires(c, 0.06, 0.94, 0.68, 0.15)
    body = [(0.08, 0.30), (0.92, 0.30), (0.98, 0.50), (0.98, 0.84), (0.02, 0.84), (0.02, 0.50)]
    body_grad(c, body, main)
    cab = [(0.20, 0.02), (0.80, 0.02), (0.90, 0.32), (0.10, 0.32)]
    body_grad(c, cab, shade(main, -0.05), 0.02, 0.32)
    glass(c, [(0.24, 0.07), (0.76, 0.07), (0.84, 0.29), (0.16, 0.29)])
    c.grad([(0.02, 0.68), (0.98, 0.68), (0.98, 0.84), (0.02, 0.84)], (196, 198, 204), (110, 112, 120))   # chrome bumper
    sheen(c, 0.10, 0.90, 0.34)
    c.rect(0.06, 0.46, 0.94, 0.49, SOFT[trim], 180)
    tail_lights(c, [(0.05, 0.40, 0.25, 0.56), (0.75, 0.40, 0.95, 0.56)])
    plate(c, 0.40, 0.55, 0.60, 0.66)
    pipe(c, 0.78, 0.86, 0.025)

def ai_truck(c, main, dark, trim):
    c.ellipse(0.0, 0.90, 1.0, 1.03, (0, 0, 0), 110)
    for u0 in (0.02, 0.14, 0.74, 0.86):                 # dual wheels
        c.rect(u0, 0.80, u0 + 0.12, 1.0, (18, 18, 22), r=0.03)
    box = [(0.0, 0.0), (1.0, 0.0), (1.0, 0.86), (0.0, 0.86)]
    c.grad(box, shade(main, 0.18), shade(main, -0.25))
    edge = SOFT[trim]
    c.rect(0.0, 0.0, 1.0, 0.04, edge); c.rect(0.0, 0.0, 0.04, 0.86, edge); c.rect(0.96, 0.0, 1.0, 0.86, edge)
    c.rect(0.495, 0.04, 0.505, 0.80, shade(main, -0.45))      # the doors' seam
    for u in (0.12, 0.88):                                     # lock bars
        c.rect(u - 0.012, 0.06, u + 0.012, 0.78, (150, 152, 160))
    for u in (0.38, 0.62):
        c.rect(u - 0.01, 0.06, u + 0.01, 0.78, (150, 152, 160))
    c.rect(0.0, 0.78, 1.0, 0.88, SOFT[dark])                   # bumper
    for u in (0.08, 0.30, 0.50, 0.70, 0.92): c.rect(u - 0.03, 0.80, u + 0.03, 0.86, (240, 200, 40) if int(u * 10) % 2 else (30, 30, 30))
    tail_lights(c, [(0.04, 0.70, 0.14, 0.77), (0.86, 0.70, 0.96, 0.77)])
    for u0 in (0.04, 0.86): c.rect(u0, 0.88, u0 + 0.10, 0.98, (20, 20, 22))     # mud flaps


# ------------------------------------------------------------------ effects
def fx_flame(c, k):
    r = [0.42, 0.48, 0.38][k]
    c.glow(0.5, 0.42, r, r * 1.05, (90, 200, 255), 200)
    c.ellipse(0.5 - r * 0.7, 0.42 - r * 0.75, 0.5 + r * 0.7, 0.42 + r * 0.75, (150, 230, 255))
    c.ellipse(0.5 - r * 0.4, 0.42 - r * 0.45, 0.5 + r * 0.4, 0.42 + r * 0.45, (255, 250, 220))
    for j in range(5):                                  # streaks toward the camera
        a = math.pi * (0.25 + 0.125 * j) + k * 0.3
        c.line([(0.5, 0.42), (0.5 + math.cos(a) * (0.4 + 0.1 * ((j + k) % 2)), 0.42 + math.sin(a) * 0.55)], (180, 240, 255), 0.04, 190)

def fx_smoke(c, k):
    import random
    rnd = random.Random(7 + k)
    for j in range(7):
        u, v, r = 0.25 + rnd.random() * 0.5, 0.3 + rnd.random() * 0.45, 0.14 + rnd.random() * 0.12
        g = 70 + rnd.randrange(50)
        c.glow(u, v, r, r * 1.2, (g, g, g + 6), 150 + rnd.randrange(60))

def fx_spark(c, k):
    c.glow(0.5, 0.5, 0.32, 0.32, (255, 190, 60), 200)
    for j in range(8):
        a = j * math.pi / 4 + k * 0.4
        l = 0.46 if j % 2 == 0 else 0.3
        c.line([(0.5, 0.5), (0.5 + math.cos(a) * l, 0.5 + math.sin(a) * l)], (255, 240, 170), 0.07)
    c.ellipse(0.4, 0.4, 0.6, 0.6, (255, 255, 240))

def fx_bolt(c, k):
    c.glow(0.5, 0.5, 0.48, 0.48, (60, 220, 255), 210)
    c.ellipse(0.26, 0.26, 0.74, 0.74, (140, 240, 255))
    c.ellipse(0.38 - 0.04 * k, 0.38 - 0.04 * k, 0.62 + 0.04 * k, 0.62 + 0.04 * k, (255, 255, 255))


# ------------------------------------------------------------------ sheet
def bt709(v):
    s = v / 255
    lin = s / 12.92 if s <= 0.04045 else ((s + 0.055) / 1.055) ** 2.4
    e = 4.5 * lin if lin < 0.018 else 1.099 * lin ** 0.45 - 0.099
    return max(0, min(255, round(e * 255)))

def render(w, h, fn, outline=True):
    c = Canvas(w, h)
    info = fn(c)
    if outline: c.outline()
    return c.done(X(w), Y(h)), info

def make_sheet():
    """the sheet for CELL_W: a dict of everything the C files need"""
    SHEET_W = X(globals()["SHEET_W"])
    sprites = []        # (enum name, image)
    body_info = []      # per player body: lights, pipes (sheet pixels of the 112x48 sprite)
    bodies = [body_coupe, body_wedge, body_muscle, body_stealth, body_super]

    for i, (m, d, t) in enumerate(PLAYER_CARS):
        info = None
        for lean in (0, 1):
            img, inf = render(PLAYER_W, PLAYER_H, lambda c: bodies[i](c, SOFT[m], SOFT[d], t, lean=lean))
            sprites.append((f'HD_PLAYER_{i}_{lean}', img))
            info = info or inf
        lights, pipes = info
        body_info.append((lights, pipes))
    for lean in (0, 1):                                  # the wreck: any car once it's burnt
        img, _ = render(PLAYER_W, PLAYER_H, lambda c: body_coupe(c, (58, 56, 54), (30, 28, 26), DGRAY, lean=lean, wrecked=True, spoiler=False))
        sprites.append((f'HD_PLAYER_5_{lean}', img))
    body_info.append(body_info[0])
    for i in range(5):                                   # brake lights: just the lit lamps, over the car
        lights, _ = body_info[i]
        def lit(c, i=i, lights=lights):
            if i == 4:
                for b in lights: tail_lights(c, [b], True)
            else: tail_lights(c, lights, True)
        img, _ = render(PLAYER_W, PLAYER_H, lit, outline=False)
        sprites.append((f'HD_BRAKE_{i}', img))

    for k in range(3): sprites.append((f'HD_FLAME_{k}', render(16, 20, lambda c: fx_flame(c, k), False)[0]))
    for k in range(3): sprites.append((f'HD_SMOKE_{k}', render(32, 24, lambda c: fx_smoke(c, k), False)[0]))
    for k in range(3): sprites.append((f'HD_SPARK_{k}', render(24, 24, lambda c: fx_spark(c, k), False)[0]))
    for k in range(2): sprites.append((f'HD_BOLT_{k}', render(16, 16, lambda c: fx_bolt(c, k), False)[0]))

    for s, (m, d, t) in enumerate(RIVAL_SCHEMES):
        for z, w in enumerate(CAR_SIZES):
            sprites.append((f'HD_SPORT_{s}_{z}', render(w, w // 2, lambda c: ai_sport(c, SOFT[m], SOFT[d], t))[0]))
    for s, (m, d, t) in enumerate(TRAFFIC_SCHEMES):
        for z, w in enumerate(CAR_SIZES):
            sprites.append((f'HD_SEDAN_{s}_{z}', render(w, w // 2, lambda c: ai_sedan(c, SOFT[m], d, t))[0]))
        for z, w in enumerate(TRUCK_SIZES):
            sprites.append((f'HD_TRUCK_{s}_{z}', render(w, round(w * 11 / 18), lambda c: ai_truck(c, SOFT[m], d, t))[0]))

    # each sprite is cropped to what it draws; (ox, oy) is where that sits in its frame
    frames = []
    for n, (name, img) in enumerate(sprites):
        bb = img.getchannel('A').point(lambda a: 255 if a >= 8 else 0).getbbox() or (0, 0, 1, 1)
        frames.append((bb[0], bb[1], img.width, img.height))
        sprites[n] = (name, img.crop(bb))
    # shelf packing, tallest first, 1 pixel apart (zoom samples never bleed)
    order = sorted(range(len(sprites)), key=lambda i: (-sprites[i][1].height, -sprites[i][1].width))
    pos = {}
    x = y = shelf = 0
    for i in order:
        w, h = sprites[i][1].size
        if x + w > SHEET_W: x, y, shelf = 0, y + shelf + 1, 0
        pos[i] = (x, y); x += w + 1; shelf = max(shelf, h)
    H = y + shelf
    sheet = Image.new('RGBA', (SHEET_W, H), (0, 0, 0, 0))
    for i, (_, img) in enumerate(sprites): sheet.paste(img, pos[i])

    W = SHEET_W
    px = sheet.load()
    ppm = bytearray(f'P6\n{W} {H}\n255\n'.encode())
    bits, solid = [], []
    for yy in range(H):
        row = []
        for xx in range(W):
            r, g, b, a = px[xx, yy]
            on = a >= 128
            row.append(1 if on else 0)
            c = lerp(ROAD, (r, g, b), a / 255) if on else ROAD
            solid.append(tuple(int(round(v)) for v in c))
            ppm += bytes(bt709(v) for v in c)
        bits.append(row)
    pbm = bytearray(f'P4\n{W} {H}\n'.encode())
    for yy in range(H):
        for x0 in range(0, W, 8):
            v = 0
            for k in range(8): v = v << 1 | (bits[yy][x0 + k] if x0 + k < W else 0)
            pbm.append(v)
    def jxl_of(im):                                   # lossless
        with tempfile.TemporaryDirectory() as td:
            png, jxl, back = (pathlib.Path(td) / n for n in ('s.png', 's.jxl', 'b.png'))
            im.save(png)
            subprocess.run(['cjxl', str(png), str(jxl), '-d', '0', '-e', '9', '--quiet'], check=True, capture_output=True)
            subprocess.run(['djxl', str(jxl), str(back), '--quiet'], check=True, capture_output=True)
            if list(Image.open(back).convert(im.mode).getdata()) != list(im.getdata()): sys.exit('JXL round trip changed the pixels')
            return jxl.read_bytes()
    flat = Image.new('RGB', (W, H)); flat.putdata(solid)
    jx = jxl_of(flat)
    # the PPM and PBM keep the names they had when the JXL held the alpha, so
    # that callers who have them needn't get them again
    tag = hashlib.sha256(bytes(ppm) + bytes(pbm) + jxl_of(sheet)).hexdigest()[:10]
    jtag = hashlib.sha256(jx).hexdigest()[:10]
    names = (f'anrhd-{tag}.ppm', f'anrhd-{tag}.pbm', f'anrhd-{jtag}.jxl')

    if '--png' in sys.argv:
        path = pathlib.Path(sys.argv[sys.argv.index('--png') + 1])
        prev = Image.new('RGBA', (W, H), (60, 0, 60, 255)); prev.alpha_composite(sheet)
        prev.resize((W * 2, round(H * 2 * 1.2)), Image.NEAREST).save(path.with_name(f'{path.stem}-{CELL_W}x{CELL_H}{path.suffix}'))

    rect = ',\n'.join(f'    {{ {pos[i][0]}, {pos[i][1]}, {img.width}, {img.height}, {frames[i][0]}, {frames[i][1]}, {frames[i][2]}, {frames[i][3]} }}' for i, (_, img) in enumerate(sprites))
    def ui(v): return str(int(round(v)))
    pipes = ',\n'.join('    { ' + ', '.join(f'{{ {ui(u * X(PLAYER_W))}, {ui(v * Y(PLAYER_H))} }}' for u, v in p) + ' }' for _, p in body_info)
    return dict(cw=CELL_W, ch=CELL_H, W=W, H=H, sprites=sprites, names=names, ppm=ppm, pbm=pbm, jx=jx, rect=rect, pipes=pipes)

def main():
    global CELL_W, CELL_H
    root = pathlib.Path(__file__).resolve().parent.parent
    sheets = []
    for CELL_W, CELL_H in CELLS: sheets.append(make_sheet())
    sprites = sheets[0]['sprites']
    def arr(b): return ',\n'.join(','.join(str(x) for x in b[i:i + 24]) for i in range(0, len(b), 24))
    hdr = ['/* ANetRACE -- the HD sprite sheet (src/hd_data.c).  Generated by tools/make_hd.py: do not edit. */',
           '#ifndef ANR_HD_H', '#define ANR_HD_H', '',
           'typedef struct { short x, y, w, h, ox, oy, fw, fh; } HdRect;   /* in the sheet; offset in, and size of, its frame */', '',
           'enum {']
    hdr += [f'    {n},' for n, _ in sprites] + ['    HD_COUNT', '};', '',

            f'#define HD_CAR_SIZES {len(CAR_SIZES)}', f'#define HD_TRUCK_SIZES {len(TRUCK_SIZES)}',
            f'#define HD_RIVAL_SCHEMES {len(RIVAL_SCHEMES)}', f'#define HD_TRAFFIC_SCHEMES {len(TRAFFIC_SCHEMES)}',
            '#define HD_PLAYER(car, lean)  (HD_PLAYER_0_0 + (car) * 2 + (lean))      /* car 5: the wreck */',
            '#define HD_SPORT(s, z)        (HD_SPORT_0_0 + (s) * HD_CAR_SIZES + (z))',
            '#define HD_SEDAN(s, z)        (HD_SEDAN_0_0 + (s) * (HD_CAR_SIZES + HD_TRUCK_SIZES) + (z))',
            '#define HD_TRUCK(s, z)        (HD_TRUCK_0_0 + (s) * (HD_CAR_SIZES + HD_TRUCK_SIZES) + (z))', '',
            '/* one sheet for each size of SyncTERM character cell */',
            'typedef struct {',
            '    int cw, ch;                                              /* the cell in pixels */',
            '    const HdRect *rect;                                      /* [HD_COUNT] */',
            '    const short *car_w, *truck_w;                            /* the ladders of base widths */',
            '    const short (*pipe)[2][2];                               /* per player body (5 is the wreck): exhaust pipes, in its sprite */',
            '    const char *ppm_file, *pbm_file, *jxl_file;              /* the names in the cache */',
            '    const unsigned char *ppm, *pbm, *jxl;',
            '    unsigned ppm_size, pbm_size, jxl_size;',
            '} HdSheet;',
            '#define HD_SHEETS 4',
            'extern const HdSheet g_hd_sheets[HD_SHEETS];',
            'extern const HdSheet *g_hds;                                 /* the one in use (caps.c) */', '',
            '#define g_hd_rect     (g_hds->rect)',
            '#define g_hd_car_w    (g_hds->car_w)', '#define g_hd_truck_w  (g_hds->truck_w)', '#define g_hd_pipe     (g_hds->pipe)',
            'extern const unsigned char g_hd_rival_scheme[HD_RIVAL_SCHEMES][3], g_hd_traffic_scheme[HD_TRAFFIC_SCHEMES][3];',
'#endif', '']
    sch = lambda L: ', '.join('{ %d, %d, %d }' % s for s in L)
    out = ['/* ANetRACE -- HD sprite sheets.  Generated by tools/make_hd.py: do not edit. */', '#include "hd.h"', '',
           f'const unsigned char g_hd_rival_scheme[HD_RIVAL_SCHEMES][3] = {{ {sch(RIVAL_SCHEMES)} }};',
           f'const unsigned char g_hd_traffic_scheme[HD_TRAFFIC_SCHEMES][3] = {{ {sch(TRAFFIC_SCHEMES)} }};', '']
    table = []
    for sh in sheets:
        CELL_W, CELL_H = sh['cw'], sh['ch']
        n = f'{CELL_W}X{CELL_H}'
        out += [f'static const HdRect RECT{n}[HD_COUNT] = {{\n{sh["rect"]}\n}};']
        out += [f'static const short CARW{n}[HD_CAR_SIZES] = {{ {", ".join(str(X(w)) for w in CAR_SIZES)} }};',
                f'static const short TRUCKW{n}[HD_TRUCK_SIZES] = {{ {", ".join(str(X(w)) for w in TRUCK_SIZES)} }};',
                f'static const short PIPE{n}[6][2][2] = {{\n{sh["pipes"]}\n}};']
        for k, v in (('PPM', sh['ppm']), ('PBM', sh['pbm']), ('JXL', sh['jx'])):
            out += [f'static const unsigned char {k}{n}[{len(v)}] = {{', arr(v), '};']
        a, b, c = sh['names']
        table += [f'    {{ {CELL_W}, {CELL_H}, RECT{n}, CARW{n}, TRUCKW{n}, PIPE{n}, "{a}", "{b}", "{c}",',
                  f'      PPM{n}, PBM{n}, JXL{n}, sizeof PPM{n}, sizeof PBM{n}, sizeof JXL{n} }},']
    out += ['const HdSheet g_hd_sheets[HD_SHEETS] = {'] + table + ['};', 'const HdSheet *g_hds = &g_hd_sheets[0];', '']
    (root / 'src/hd.h').write_text('\n'.join(hdr))
    (root / 'src/hd_data.c').write_text('\n'.join(out))
    for sh in sheets:
        print(f'{sh["cw"]}x{sh["ch"]} cells: {len(sprites)} sprites, sheet {sh["W"]}x{sh["H"]}: PPM {len(sh["ppm"])}, PBM {len(sh["pbm"])}, JXL {len(sh["jx"])} bytes ({sh["names"][2]})')

main()
