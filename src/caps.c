/* ANetRACE -- terminal capabilities and the color setting. See caps.h.
 * The query strings follow SyncTERM's docs/cterm.adoc (Device Attributes,
 * CTerm Device Attributes, APC SyncTERM:VER, XTWINOPS 16, DECSET 33/35/2026). */
#include "caps.h"
#include "term.h"
#include <stdio.h>
#include <string.h>

#define APC "\x1b_SyncTERM:"
#define ST  "\x1b\\"

static int s_ice = 0, s_sync = 0;

static void collect(int ms, const int *flag)
{
    uint64_t end = term_now() + (uint64_t)ms;
    while (term_now() < end && term_online() && !(flag && *flag)) term_key(50);   /* replies land in g_caps */
}

void caps_detect(void)
{
    term_ctl("\x1b[c");                               /* Device Attributes */
    collect(1500, &g_caps.answered);
    if (!g_caps.answered) return;
    if (!g_caps.cterm) {
        /* a modern terminal: its name, then Secondary DA (replies come in
         * order, so when DA2 is in, any XTVERSION reply is too) */
        term_ctl("\x1b[>0q\x1b[>c");
        collect(800, &g_caps.da2);
        return;
    }
    term_ctl("\x1b[<c");                              /* CTerm feature list */
    collect(1200, &g_caps.ctda);
    if (g_caps.ctda) term_ctl(APC "VER" ST "\x1b[16t");   /* SyncTERM 1.1+ ignores an APC it doesn't know */
    collect(300, NULL);
}

void caps_start(void)
{
    if (g_caps.cterm) {
        /* 33: blink means bright background; 35: and the text doesn't
         * blink too (SyncTERM 2.0 treats the two separately) */
        term_ctl("\x1b[?33h\x1b[?35h");
        term_set_ice(1);
        s_ice = 1;
        if (g_caps.rev_major >= 2) { term_set_sync(1); s_sync = 1; }   /* synchronized output: 2.0 */
    }
}

void caps_stop(void)
{
    if (s_ice) term_ctl("\x1b[?35l\x1b[?33l");
    term_set_ice(0);
    term_set_sync(0);
    s_ice = s_sync = 0;
}

/* SyncTERM: CTerm feature 6, which text-mode SyncTERM leaves out.  Other
 * terminals: answering Secondary DA or XTVERSION means a modern emulator,
 * and they all do 256 colors.  Classic BBS terminals answer neither. */
int caps_can_256(void)
{
    if (g_caps.cterm) return g_caps.ext_pal;
    return g_caps.da2 || g_caps.ident[0];
}

/* 24-bit: SyncTERM has done 38;2 since 1.1, alongside the extended palette.
 * Elsewhere only terminals known for it: a few modern ones (macOS Terminal)
 * stop at 256, so Auto stays at 256 for one it doesn't know. */
int caps_can_24bit(void)
{
    static const char *const KNOWN[] = { "kitty", "WezTerm", "iTerm2", "foot", "ghostty", "Ghostty", "Alacritty",
                                         "XTerm", "tmux", "mintty", "Konsole", "contour", "rio", "Windows Terminal" };
    size_t i;
    if (g_caps.cterm) return g_caps.ext_pal;
    for (i = 0; i < sizeof KNOWN / sizeof KNOWN[0]; i++) if (g_caps.ident[0] && strstr(g_caps.ident, KNOWN[i])) return 1;
    if (!g_caps.da2) return 0;
    if (g_caps.da2_kind == 0) return g_caps.da2_ver == 10 || g_caps.da2_ver == 95 || g_caps.da2_ver == 136;
    return g_caps.da2_kind == 41 || g_caps.da2_kind == 65 || g_caps.da2_kind == 77 || g_caps.da2_kind == 84;
}

void caps_set_color(int pref)
{
    int d = DEPTH_16;
    if (pref == COLOR_24BIT || (pref == COLOR_AUTO && caps_can_24bit())) d = DEPTH_24BIT;
    else if (pref == COLOR_256 || (pref == COLOR_AUTO && caps_can_256())) d = DEPTH_256;
    term_set_depth(d);
}

int caps_next_color(void)
{
    return term_24bit() ? COLOR_16 : term_256() ? COLOR_24BIT : COLOR_256;
}

const char *caps_color_name(int pref)
{
    if (pref == COLOR_16) return "16 colors";
    if (pref == COLOR_256) return "256 colors";
    if (pref == COLOR_24BIT) return "24-bit color";
    return caps_can_24bit() ? "Auto (24-bit color)" : caps_can_256() ? "Auto (256 colors)" : "Auto (16 colors)";
}

static const char *da2_name(void)
{
    switch (g_caps.da2_kind) {
        case 0:
            if (g_caps.da2_ver == 10) return "Windows Terminal";
            if (g_caps.da2_ver == 95) return "iTerm2";
            if (g_caps.da2_ver == 136) return "PuTTY";
            return "VT100-class terminal";
        case 1: return "VT220-class terminal";
        case 41: return "xterm";
        case 65: return "VTE terminal";
        case 77: return "mintty";
        case 83: return "GNU screen";
        case 84: return "tmux";
        case 85: return "rxvt-unicode";
    }
    return "ANSI terminal";
}

const char *caps_describe(void)
{
    static char buf[120];
    const char *c = caps_can_24bit() ? ", 24-bit color" : caps_can_256() ? ", 256 colors" : "";
    if (g_caps.cterm)
        snprintf(buf, sizeof buf, "%s (CTerm %d.%d)%s", g_caps.ident[0] ? g_caps.ident : g_caps.ctda ? "SyncTERM" : "CTerm terminal",
                 g_caps.rev_major, g_caps.rev_minor, *c ? c : s_ice ? ", iCE color" : "");
    else if (g_caps.ident[0]) snprintf(buf, sizeof buf, "%s%s", g_caps.ident, c);
    else if (g_caps.da2) snprintf(buf, sizeof buf, "%s%s", da2_name(), c);
    else if (g_caps.answered) snprintf(buf, sizeof buf, "ANSI terminal");
    else snprintf(buf, sizeof buf, "ANSI terminal (no replies)");
    return buf;
}
