// (test 31, two more looks in test 32) The desk page. See desk.h.
#include "desk.h"
#include <stdio.h>
#include <string.h>

#define RGB(r, g, b) ((uint16_t)((((r) >> 3) << 11) | (((g) >> 2) << 5) | ((b) >> 3)))
#define DEG "\x7f"   // the faces' two extra characters
#define DOT "\x80"

// What the page shows. A slot's words are made from what the Mac last said, in the look's own wording.
enum {
    S_CLOCK, S_DATE, S_WX_HEAD, S_WX_LINE, S_WX_LINE2, S_NEXT_HEAD, S_NEXT_LINE, S_PLAYS, S_PLAYS_SUB, S_DL, S_DL_SUB,
    S_MINI, S_LIGHTS,
    S_LAB_PLACE, S_LAB_A, S_LAB_B, S_LAB_UP,   // the names of the place, the two counts and the services: the Mac's to set
    S_N,
    S_LABEL   // words that never change
};
enum { F_CLOCK, F_BIG, F_SMALL, F_FAT };
enum { RIGHT = 1, UPPER = 2 };
#define TRACK(n) ((n) << 4)   // extra pixels between letters

typedef struct {
    uint8_t slot, font;
    int16_t x, y, w;          // the line's box: left, top, width (its height is the face's)
    uint8_t flags;
    uint16_t colour;
    const char *label;
} item_t;

// ---- the three looks ------------------------------------------------------------------------------------------
#define NAVY RGB(31, 45, 80)
static const item_t GNOMES[] = {
    {S_CLOCK, F_CLOCK, 16, -6, 282, 0, NAVY, 0},
    {S_DATE, F_SMALL, 24, 104, 270, 0, NAVY, 0},
    {S_WX_HEAD, F_BIG, 318, 16, 146, 0, NAVY, 0},
    {S_WX_LINE, F_SMALL, 318, 44, 146, 0, NAVY, 0},
    {S_WX_LINE2, F_SMALL, 318, 64, 146, 0, NAVY, 0},
    {S_LABEL, F_SMALL, 29, 177, 80, 0, NAVY, "NEXT"},
    {S_NEXT_HEAD, F_BIG, 29, 196, 80, 0, NAVY, 0},
    {S_NEXT_LINE, F_SMALL, 29, 224, 80, 0, NAVY, 0},
    {S_LAB_A, F_SMALL, 133, 177, 80, UPPER, NAVY, 0},
    {S_PLAYS, F_BIG, 133, 196, 80, 0, NAVY, 0},
    {S_PLAYS_SUB, F_SMALL, 133, 224, 80, 0, NAVY, 0},
    {S_LAB_B, F_SMALL, 237, 177, 80, UPPER, NAVY, 0},
    {S_DL, F_BIG, 237, 196, 80, 0, NAVY, 0},
    {S_DL_SUB, F_SMALL, 237, 224, 80, 0, NAVY, 0},
    {S_LAB_UP, F_SMALL, 30, 273, 40, UPPER, NAVY, 0},
    {S_LIGHTS, 0, 72, 276, 180, 0, 0, 0},
    {S_MINI, F_SMALL, 252, 273, 62, RIGHT, NAVY, 0},
};
#define INK RGB(43, 42, 40)
#define ASH RGB(107, 102, 94)
static const item_t BROCQUY[] = {
    {S_CLOCK, F_CLOCK, 22, -14, 220, 0, INK, 0},
    {S_DATE, F_SMALL, 28, 112, 300, UPPER | TRACK(3), ASH, 0},
    {S_LAB_A, F_SMALL, 252, 22, 74, UPPER | TRACK(2), ASH, 0},
    {S_PLAYS, F_BIG, 252, 38, 74, 0, INK, 0},
    {S_PLAYS_SUB, F_SMALL, 252, 66, 74, 0, INK, 0},
    {S_LAB_B, F_SMALL, 334, 22, 84, UPPER | TRACK(2), ASH, 0},
    {S_DL, F_BIG, 334, 38, 80, 0, INK, 0},
    {S_DL_SUB, F_SMALL, 334, 66, 80, 0, INK, 0},
    {S_LAB_PLACE, F_SMALL, 28, 176, 140, UPPER | TRACK(2), ASH, 0},
    {S_WX_HEAD, F_BIG, 28, 194, 152, 0, INK, 0},
    {S_WX_LINE, F_SMALL, 28, 224, 152, 0, INK, 0},
    {S_LABEL, F_SMALL, 186, 176, 140, UPPER | TRACK(2), ASH, "Next"},
    {S_NEXT_HEAD, F_BIG, 186, 194, 150, 0, INK, 0},
    {S_NEXT_LINE, F_SMALL, 186, 224, 150, 0, INK, 0},
    {S_LAB_UP, F_SMALL, 28, 270, 56, UPPER | TRACK(2), ASH, 0},
    {S_LIGHTS, 0, 90, 272, 92, 0, 0, 0},
    {S_MINI, F_SMALL, 186, 270, 180, 0, INK, 0},
};
#define AMBER RGB(242, 184, 75)
#define LILAC RGB(201, 184, 232)
static const item_t LOFI[] = {
    {S_CLOCK, F_CLOCK, 18, -14, 270, 0, AMBER, 0},
    {S_DATE, F_SMALL, 20, 94, 260, TRACK(2), LILAC, 0},
    {S_WX_HEAD, F_BIG, 27, 124, 114, 0, AMBER, 0},
    {S_WX_LINE, F_SMALL, 27, 154, 114, 0, LILAC, 0},
    {S_NEXT_HEAD, F_BIG, 165, 124, 114, 0, AMBER, 0},
    {S_NEXT_LINE, F_SMALL, 165, 154, 114, 0, LILAC, 0},
    {S_PLAYS, F_BIG, 27, 186, 114, 0, AMBER, 0},
    {S_PLAYS_SUB, F_SMALL, 27, 216, 114, 0, LILAC, 0},
    {S_DL, F_BIG, 165, 186, 114, 0, AMBER, 0},
    {S_DL_SUB, F_SMALL, 165, 216, 114, 0, LILAC, 0},
    {S_LAB_UP, F_SMALL, 27, 253, 40, 0, LILAC, 0},
    {S_LIGHTS, 0, 66, 259, 130, 0, 0, 0},
    {S_MINI, F_SMALL, 200, 253, 78, RIGHT, LILAC, 0},
};
// (test 32) Manga: black on white with one red. The clock is drawn twice, a red one behind the black.
#define BLACK RGB(0, 0, 0)
#define WHITE RGB(255, 255, 255)
#define RED RGB(227, 38, 43)
static const item_t MANGA[] = {
    {S_CLOCK, F_CLOCK, 23, -1, 286, 0, RED, 0},
    {S_CLOCK, F_CLOCK, 18, -6, 286, 0, BLACK, 0},
    {S_DATE, F_SMALL, 34, 127, 130, 0, WHITE, 0},
    {S_WX_HEAD, F_BIG, 326, 22, 126, 0, BLACK, 0},
    {S_WX_LINE, F_SMALL, 320, 54, 138, 0, BLACK, 0},
    {S_WX_LINE2, F_SMALL, 320, 72, 138, 0, BLACK, 0},
    {S_LABEL, F_SMALL, 34, 160, 112, 0, BLACK, "NEXT"},
    {S_NEXT_HEAD, F_BIG, 34, 178, 112, 0, BLACK, 0},
    {S_NEXT_LINE, F_SMALL, 32, 206, 112, 0, BLACK, 0},
    {S_LAB_A, F_SMALL, 182, 160, 112, 0, BLACK, 0},
    {S_PLAYS, F_BIG, 182, 178, 112, 0, BLACK, 0},
    {S_PLAYS_SUB, F_SMALL, 180, 206, 112, 0, RED, 0},
    {S_LAB_B, F_SMALL, 330, 160, 112, 0, BLACK, 0},
    {S_DL, F_BIG, 330, 178, 112, 0, BLACK, 0},
    {S_DL_SUB, F_SMALL, 328, 206, 112, 0, RED, 0},
    {S_LAB_UP, F_SMALL, 34, 245, 44, 0, BLACK, 0},
    {S_LIGHTS, 0, 84, 246, 240, 0, 0, 0},
    {S_MINI, F_SMALL, 330, 245, 126, RIGHT, RED, 0},
};
// (test 32) Sixties: the clock four times over, the fat face in purple and pink behind the yellow.
#define PURPLE RGB(91, 26, 138)
#define PINK RGB(230, 41, 127)
#define YELLOW RGB(255, 243, 107)
static const item_t SIXTIES[] = {
    {S_CLOCK, F_FAT, 20, -16, 300, 0, PURPLE, 0},
    {S_CLOCK, F_FAT, 17, -19, 300, 0, PINK, 0},
    {S_CLOCK, F_FAT, 14, -22, 300, 0, PURPLE, 0},
    {S_CLOCK, F_CLOCK, 18, -18, 300, 0, YELLOW, 0},
    {S_DATE, F_SMALL, 30, 124, 196, 0, YELLOW, 0},
    {S_LABEL, F_SMALL, 32, 156, 112, 0, PINK, "NEXT"},
    {S_NEXT_HEAD, F_BIG, 32, 170, 112, 0, PURPLE, 0},
    {S_NEXT_LINE, F_SMALL, 32, 203, 112, 0, PURPLE, 0},
    {S_LAB_A, F_SMALL, 180, 156, 112, UPPER, YELLOW, 0},
    {S_PLAYS, F_BIG, 180, 170, 112, 0, WHITE, 0},
    {S_PLAYS_SUB, F_SMALL, 180, 203, 112, 0, PURPLE, 0},
    {S_LAB_B, F_SMALL, 326, 156, 80, UPPER, YELLOW, 0},
    {S_DL, F_BIG, 326, 170, 82, 0, WHITE, 0},
    {S_DL_SUB, F_SMALL, 326, 203, 80, 0, YELLOW, 0},
    {S_LAB_UP, F_SMALL, 32, 241, 44, UPPER, YELLOW, 0},
    {S_LIGHTS, 0, 80, 243, 240, 0, 0, 0},
    {S_MINI, F_SMALL, 326, 241, 126, RIGHT, YELLOW, 0},
    {S_WX_HEAD, F_SMALL, 30, 281, 124, 0, PURPLE, 0},
    {S_WX_LINE2, F_SMALL, 190, 281, 262, 0, PURPLE, 0},
};
#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))
// The little lights for the Mini's services: a shape, its size and step, and the colours for up and down.
typedef struct { uint8_t shape, w, h, step; uint16_t up, down; } lights_t;   // shape 0 dot, 1 stroke, 2 block, 3 ring, 4 daisy
static const struct { const item_t *items; int n; bool upper; lights_t lights; } LOOK[DESK_THEMES] = {
    {GNOMES, COUNT(GNOMES), false, {0, 8, 8, 11, RGB(31, 138, 76), RGB(214, 50, 58)}},
    {BROCQUY, COUNT(BROCQUY), false, {1, 2, 13, 7, INK, RGB(184, 67, 47)}},
    {LOFI, COUNT(LOFI), true, {2, 8, 10, 9, RGB(111, 208, 140), RGB(255, 90, 106)}},
    {MANGA, COUNT(MANGA), true, {3, 12, 12, 16, WHITE, RED}},
    {SIXTIES, COUNT(SIXTIES), false, {4, 11, 11, 15, WHITE, RGB(168, 150, 190)}},
};
// The sixties' daisy, 11 by 11: P a petal, C its middle.
static const char DAISY[11][12] = {"....PPP....", ".PP.PPP.PP.", ".PPP.P.PPP.", "..PPCCCPP..", "PP.CCCCC.PP", "PPPCCCCCPPP",
                                   "PP.CCCCC.PP", "..PPCCCPP..", ".PPP.P.PPP.", ".PP.PPP.PP.", "....PPP...."};
#define LIGHTS_MAX 16
#define LIGHTS_H 14

// ---- what the Mac has said ------------------------------------------------------------------------------------
static struct {
    bool timed;
    int16_t y;
    int8_t mo, d, h, mi, s;   // as set
    uint32_t set_ms;
    bool wx;
    int8_t temp;
    char cond[20], cond_short[10], wx_line[24], hw[6], next_time[6], next_title[24];
    long plays, plays_today, dl, dl_today;   // -1: not known
    int16_t up, down;                        // -1: not known
    char lab[4][10];                         // the place, the two counts, the services ("!L 0|Southend")
} in;
static const char *const LAB_DEFAULT[4] = {"Weather", "Count", "Count", "Up"};
static int theme;
static bool drawn;
static uint32_t seen[S_N];   // each slot's words as last drawn, as a number (FNV-1a)
// In the box's lent memory while the page draws: a row of pixels, the look's colours through the warmth, the words.
#define WORDS_MAX 44
static uint16_t *buf, *pal;
static char (*cur)[WORDS_MAX];
_Static_assert(DESK_W * 2 + 256 * 2 + S_N * WORDS_MAX <= DESK_SCRATCH, "the lent memory holds a row, the colours and the words");
static uint32_t fnv(const char *s) {
    uint32_t h = 2166136261u;
    while (*s) h = (h ^ (unsigned char)*s++) * 16777619u;
    return h;
}

// ---- the clock ------------------------------------------------------------------------------------------------
static int month_days(int y, int m) {
    static const uint8_t D[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) ? 29 : D[m - 1];
}
static int weekday(int y, int m, int d) {   // 0 Sunday (Sakamoto)
    static const int T[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (m < 3) y--;
    return (y + y / 4 - y / 100 + y / 400 + T[m - 1] + d) % 7;
}
typedef struct { int y, mo, d, h, mi, wd; } when_t;
static when_t when(uint32_t now_ms) {
    uint32_t secs = (uint32_t)(now_ms - in.set_ms) / 1000 + (uint32_t)(in.h * 3600 + in.mi * 60 + in.s);
    when_t w = {in.y, in.mo, in.d, 0, 0, 0};
    for (uint32_t days = secs / 86400; days; days--)
        if (++w.d > month_days(w.y, w.mo)) {
            w.d = 1;
            if (++w.mo > 12) w.mo = 1, w.y++;
        }
    secs %= 86400;
    w.h = (int)(secs / 3600), w.mi = (int)(secs % 3600 / 60), w.wd = weekday(w.y, w.mo, w.d);
    return w;
}

// ---- the words ------------------------------------------------------------------------------------------------
static const char *const DAY[7] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
static const char *const MONTH[12] = {"January", "February", "March", "April", "May", "June", "July", "August",
                                      "September", "October", "November", "December"};
static void thousands(char *o, size_t n, long v) {
    if (v < 0) snprintf(o, n, "--");
    else if (v < 1000) snprintf(o, n, "%ld", v);
    else if (v < 1000000) snprintf(o, n, "%ld,%03ld", v / 1000, v % 1000);
    else snprintf(o, n, "%ld,%03ld,%03ld", v / 1000000, v / 1000 % 1000, v % 1000);
}
static void words(int slot, uint32_t now_ms, char *o, size_t n) {
    o[0] = 0;
    switch (slot) {
    case S_CLOCK:
        if (in.timed) { when_t w = when(now_ms); snprintf(o, n, "%02d:%02d", w.h, w.mi); }
        else snprintf(o, n, "--:--");
        break;
    case S_DATE:
        if (!in.timed) break;
        {
            when_t w = when(now_ms);
            if (theme == 0 || theme == 4) snprintf(o, n, "%s %d %s", DAY[w.wd], w.d, MONTH[w.mo - 1]);
            else if (theme == 1) snprintf(o, n, "%s " DOT " %d %s", DAY[w.wd], w.d, MONTH[w.mo - 1]);
            else snprintf(o, n, "%.3s %d %.3s", DAY[w.wd], w.d, MONTH[w.mo - 1]);
        }
        break;
    case S_WX_HEAD:
        if (!in.wx) snprintf(o, n, "--");
        else if (theme == 3) snprintf(o, n, "%d" DEG " %s!", in.temp, in.cond_short[0] ? in.cond_short : in.cond);
        else snprintf(o, n, "%d" DEG " %s", in.temp, theme == 2 && in.cond_short[0] ? in.cond_short : in.cond);
        break;
    case S_WX_LINE: snprintf(o, n, "%s", in.wx_line); break;
    case S_WX_LINE2:
        if (theme == 4 && in.wx_line[0] && in.hw[0]) snprintf(o, n, "%s " DOT " high water %s", in.wx_line, in.hw);
        else if (theme == 4 && in.wx_line[0]) snprintf(o, n, "%s", in.wx_line);
        else if (in.hw[0]) snprintf(o, n, "High water %s", in.hw);
        break;
    case S_NEXT_HEAD: snprintf(o, n, "%s", in.next_time[0] ? in.next_time : "--"); break;
    case S_NEXT_LINE: snprintf(o, n, "%s", in.next_title); break;
    case S_PLAYS: thousands(o, n, in.plays); break;
    case S_DL: thousands(o, n, in.dl); break;
    case S_PLAYS_SUB:
    case S_DL_SUB: {
        long v = slot == S_PLAYS_SUB ? in.plays_today : in.dl_today;
        const char *what = in.lab[slot == S_PLAYS_SUB ? 1 : 2];
        if (theme == 2) v < 0 ? snprintf(o, n, "%s", what) : snprintf(o, n, "%s +%ld", what, v);
        else if (v >= 0) snprintf(o, n, "+%ld today", v);
        break;
    }
    case S_MINI: {
        char st[16] = "";
        if (in.down > 0) snprintf(st, sizeof st, theme == 3 ? "%d down!" : theme == 4 ? "%d down, man" : "%d down", in.down);
        else if (in.down == 0) snprintf(st, sizeof st, theme == 3 ? "all up!" : theme == 4 ? "all groovy" : "all up");
        if (theme == 0 || theme >= 3) snprintf(o, n, "%s", st);
        else if (theme == 1) {
            if (st[0] && in.hw[0]) snprintf(o, n, "%s " DOT " high water %s", st, in.hw);
            else if (in.hw[0]) snprintf(o, n, "high water %s", in.hw);
            else snprintf(o, n, "%s", st);
        } else if (in.hw[0]) snprintf(o, n, "HW %s", in.hw);
        break;
    }
    case S_LIGHTS: snprintf(o, n, "%d %d", in.up, in.down); break;   // only to tell a change
    case S_LAB_PLACE: case S_LAB_A: case S_LAB_B: case S_LAB_UP: snprintf(o, n, "%s", in.lab[slot - S_LAB_PLACE]); break;
    }
}

// ---- drawing --------------------------------------------------------------------------------------------------
static const desk_font_t *face(int f) {
    const desk_art_t *a = &desk_art[theme];
    return f == F_CLOCK ? &a->clock : f == F_BIG ? &a->big : f == F_FAT ? &a->fat : &a->small;
}
static inline uint16_t mix(uint16_t a, uint16_t b, int al) {   // a under b, al of 15
    int na = 15 - al;
    int r = ((a >> 11) * na + (b >> 11) * al + 7) / 15;
    int g = (((a >> 5) & 63) * na + ((b >> 5) & 63) * al + 7) / 15;
    int bl = ((a & 31) * na + (b & 31) * al + 7) / 15;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}
static int upper(int c) { return c >= 'a' && c <= 'z' ? c - 32 : c; }
static const desk_glyph_t *glyph(const desk_font_t *f, const item_t *it, unsigned char c) {
    int ch = (LOOK[theme].upper || (it->flags & UPPER)) ? upper(c) : c;
    if (ch < f->first || ch >= f->first + f->n) ch = f->first == 32 ? '?' : f->first;
    return &f->g[ch - f->first];
}
// How much of the string fits the box, and how wide that is.
static int fit(const item_t *it, const char *s, int *width) {
    const desk_font_t *f = face(it->font);
    int track = it->flags >> 4, x = 0, n = 0;
    for (; s[n]; n++) {
        int adv = glyph(f, it, (unsigned char)s[n])->adv + track;
        if (x + adv - track > it->w) break;
        x += adv;
    }
    *width = n ? x - track : 0;
    return n;
}
// An item never marks the screen outside its box and OVER pixels each side of it (an italic's tail, a blot), so
// that a patch drawn again holds everything that could show in it.
#define OVER 2
// One row (line `r` of the item's box) of an item's words over buf, which holds screen columns x0 .. x0 + w.
static void text_row(uint16_t *buf, int x0, int w, const item_t *it, const char *s, int r) {
    int lo = it->x - OVER - x0, hi = it->x + it->w + OVER - x0;
    if (lo < 0) lo = 0;
    if (hi > w) hi = w;
    const desk_font_t *f = face(it->font);
    int width, n = fit(it, s, &width), track = it->flags >> 4;
    int pen = it->x + ((it->flags & RIGHT) ? it->w - width : 0);
    uint16_t fg = desk_tone(it->colour);
    for (int i = 0; i < n; i++) {
        const desk_glyph_t *g = glyph(f, it, (unsigned char)s[i]);
        if (r >= g->dy && r < g->dy + g->h) {
            const uint8_t *row = f->px + g->off + (uint32_t)(r - g->dy) * ((g->w + 1u) / 2);
            for (int k = 0; k < g->w; k++) {
                int x = pen + g->dx + k - x0;
                if (x < lo || x >= hi) continue;
                int al = (k & 1) ? row[k >> 1] & 15 : row[k >> 1] >> 4;
                if (al) buf[x] = al == 15 ? fg : mix(buf[x], fg, al);
            }
        }
        pen += g->adv + track;
    }
}
static void lights_row(uint16_t *buf, int x0, int w, const item_t *it, int r) {
    if (in.up < 0 || in.down < 0) return;
    const lights_t *l = &LOOK[theme].lights;
    int total = in.up + in.down, n = total > LIGHTS_MAX ? LIGHTS_MAX : total;
    if (n > it->w / l->step) n = it->w / l->step;   // as many as the look's row has room for
    int bad = in.down > n ? n : in.down;   // the ones that are down come last, and are never left out
    int top = (LIGHTS_H - l->h) / 2;
    int lo = it->x - OVER - x0, hi = it->x + it->w + OVER - x0;
    if (lo < 0) lo = 0;
    if (hi > w) hi = w;
    if (r < top || r >= top + l->h) return;
    for (int i = 0; i < n; i++) {
        bool down = i >= n - bad;
        uint16_t c = desk_tone(down ? l->down : l->up);
        int lx = it->x + i * l->step, lw = l->w;
        if (l->shape == 1 && down) lw = 10, lx -= 2;   // le Brocquy: a stroke is up, a blot is down
        for (int k = 0; k < lw; k++) {
            int x = lx + k - x0;
            if (x < lo || x >= hi) continue;
            if (l->shape == 0 || (l->shape == 1 && down)) {   // a dot
                int cx = 2 * k - (lw - 1), cy = 2 * (r - top) - (l->h - 1), rad = lw;
                if (l->shape == 1) cy = 2 * (r - top) - (l->h - 1) - 2, rad = 10;
                if (cx * cx + cy * cy > rad * rad) continue;
            } else if (l->shape == 3) {   // a ring: black round the colour
                int cx = 2 * k - (lw - 1), cy = 2 * (r - top) - (l->h - 1), d2 = cx * cx + cy * cy;
                if (d2 > lw * lw) continue;
                if (d2 > (lw - 4) * (lw - 4)) { buf[x] = desk_tone(0); continue; }
            } else if (l->shape == 4) {   // a daisy: its petals in the colour, its middle orange, or red when down
                char p = DAISY[r - top][k];
                if (p == '.') continue;
                if (p == 'C') { buf[x] = desk_tone(down ? RGB(227, 38, 43) : RGB(246, 162, 28)); continue; }
            }
            buf[x] = c;
        }
    }
}
static int item_h(const item_t *it) { return it->slot == S_LIGHTS ? LIGHTS_H : face(it->font)->height; }
static const char *item_words(const item_t *it) { return it->slot == S_LABEL ? it->label : cur[it->slot]; }

// ---- what moves ------------------------------------------------------------------------------------------------
// Everything that moves is worked out from the time alone (a step is a tenth of a second), so the page keeps only
// the step it last drew: to move something, the patch where it was and the patch where it is are drawn again.
#define STEP_MS 100u
static uint32_t astep;   // the step being drawn
static uint32_t aprev;   // the step last drawn

// Which frame of the look's moving part a step shows (0: the picture as it is).
static int mv_frame(uint32_t s) {
    switch (theme) {
    case 0: {   // the gnome waves for a second and a half, every nine seconds
        uint32_t t = s % 90;
        return t < 15 && (t / 3) % 2 == 0 ? 1 : 0;
    }
    case 1: {   // a gust swings the chime twice, then it hangs while the blot glows and fades
        static const uint8_t SWING[8] = {1, 2, 1, 0, 3, 4, 3, 0}, REST[8] = {0, 6, 6, 0, 0, 5, 5, 0};
        uint32_t t = s % 150;
        return t < 48 ? SWING[(t / 3) % 8] : REST[((t - 48) / 13) % 8];
    }
    case 2: return (int)((s / 5) % 4);   // the record: a turn in two seconds
    case 3: {   // the sound word swells and bursts, every seven seconds
        uint32_t t = s % 70;
        return t < 2 ? 1 : t < 7 ? 2 : t < 9 ? 1 : 0;
    }
    default: return (int)((s / 3) % 4);   // the daisy turns: a petal's width in a little over a second
    }
}

// The gnomes' snow. A flake falls down its own band, drifting a little from side to side.
typedef struct { int16_t x, top, bot; uint8_t speed, size, phase; } flake_t;   // speed: pixels in 8 steps
static const flake_t FLAKES[] = {
    {22, 0, 166, 9, 3, 0},    {58, 0, 166, 13, 2, 90},  {96, 0, 166, 8, 2, 31},   {131, 0, 166, 11, 3, 140},
    {168, 0, 166, 14, 2, 63}, {204, 0, 166, 9, 2, 111}, {239, 0, 166, 12, 3, 17}, {272, 0, 166, 10, 2, 77},
    {294, 96, 166, 9, 2, 5},  {342, 98, 300, 12, 3, 40}, {381, 98, 300, 9, 2, 150}, {420, 98, 300, 14, 2, 99},
    {452, 98, 300, 10, 3, 60}, {470, 98, 300, 12, 2, 123},
};
static const int8_t DRIFT[16] = {0, 1, 2, 3, 3, 3, 2, 1, 0, -1, -2, -3, -3, -3, -2, -1};
static void flake_at(const flake_t *f, uint32_t s, int *x, int *y) {
    uint32_t span = (uint32_t)(f->bot - f->top);
    *y = f->top + (int)((f->phase * 7u + s * f->speed / 8u) % span);
    *x = f->x + DRIFT[(s / 5 + f->phase) & 15];
}
static void snow_row(uint16_t *buf, int x0, int w, int y) {
    uint16_t white = desk_tone(0xFFFF);
    for (int i = 0; i < COUNT(FLAKES); i++) {
        const flake_t *f = &FLAKES[i];
        int fx, fy;
        flake_at(f, astep, &fx, &fy);
        if (y < fy || y >= fy + f->size) continue;
        bool edge = f->size == 3 && y != fy + 1;   // a 3-pixel flake is a small cross
        for (int k = edge ? 1 : 0; k < (edge ? 2 : f->size); k++) {
            int x = fx + k - x0;
            if (x >= 0 && x < w) buf[x] = white;
        }
    }
}
// Lo-fi's window lights: each on about three steps in four, changing every couple of seconds in its own time.
static const struct { int16_t x, y; } LIGHTS[] = {{318, 122}, {330, 134}, {348, 104}, {356, 120}, {348, 138}, {376, 130},
                                                  {390, 144}, {408, 96},  {416, 116}, {408, 136}, {434, 118}, {444, 142}};
#define LIGHT_PX 4
static bool light_on(int i, uint32_t s) {
    uint32_t slot = (s + (uint32_t)i * 7u) / 23u;
    return (((slot + (uint32_t)i * 13u) * 2654435761u) >> 28 & 3u) != 0;
}
static void lights_on_row(uint16_t *buf, int x0, int w, int y) {
    uint16_t amber = desk_tone(RGB(242, 184, 75));
    for (int i = 0; i < COUNT(LIGHTS); i++) {
        if (y < LIGHTS[i].y || y >= LIGHTS[i].y + LIGHT_PX || !light_on(i, astep)) continue;
        for (int k = 0; k < LIGHT_PX; k++) {
            int x = LIGHTS[i].x + k - x0;
            if (x >= 0 && x < w) buf[x] = amber;
        }
    }
}
// What moves, over a row of the picture and under its words.
static void moving_row(uint16_t *buf, int x0, int w, int y) {
    const desk_patch_t *m = &desk_art[theme].mv;
    int f = mv_frame(astep);
    if (f > 0 && f <= m->n && y >= m->y && y < m->y + m->h) {
        const uint8_t *p = m->px + (uint32_t)(f - 1) * (uint32_t)(m->w * m->h) + (uint32_t)(y - m->y) * (uint32_t)m->w;
        int a = m->x > x0 ? m->x : x0, b = m->x + m->w < x0 + w ? m->x + m->w : x0 + w;
        for (int x = a; x < b; x++) buf[x - x0] = pal[p[x - m->x]];
    }
    if (theme == 0) snow_row(buf, x0, w, y);
    else if (theme == 2) lights_on_row(buf, x0, w, y);
}

static void paint(int x0, int y0, int w, int h) {
    if (x0 < 0) w += x0, x0 = 0;
    if (y0 < 0) h += y0, y0 = 0;
    if (x0 + w > DESK_W) w = DESK_W - x0;
    if (y0 + h > DESK_H) h = DESK_H - y0;
    if (w <= 0 || h <= 0) return;
    const uint8_t *bg = desk_art[theme].bg;
    for (int y = y0; y < y0 + h; y++) {
        const uint8_t *p = bg + (uint32_t)y * DESK_W + x0;
        for (int x = 0; x < w; x++) buf[x] = pal[p[x]];
        moving_row(buf, x0, w, y);
        for (int i = 0; i < LOOK[theme].n; i++) {
            const item_t *it = &LOOK[theme].items[i];
            if (y < it->y || y >= it->y + item_h(it) || it->x - OVER >= x0 + w || it->x + it->w + OVER <= x0) continue;
            if (it->slot == S_LIGHTS) lights_row(buf, x0, w, it, y - it->y);
            else text_row(buf, x0, w, it, item_words(it), y - it->y);
        }
        desk_out(x0, y, w, buf);
    }
}

// The patches that differ between the step last drawn and this one, drawn again.
static void move(void) {
    const desk_patch_t *m = &desk_art[theme].mv;
    uint32_t was = aprev, now = astep;
    if (mv_frame(was) != mv_frame(now)) paint(m->x, m->y, m->w, m->h);
    if (theme == 0) {
        for (int i = 0; i < COUNT(FLAKES); i++) {
            const flake_t *f = &FLAKES[i];
            int ax, ay, bx, by;
            flake_at(f, was, &ax, &ay);
            flake_at(f, now, &bx, &by);
            if (ax == bx && ay == by) continue;
            int dx = bx - ax, dy = by - ay;
            if (dx > -8 && dx < 8 && dy > -8 && dy < 8) {   // one patch for both when they are close
                int x = ax < bx ? ax : bx, y = ay < by ? ay : by;
                paint(x, y, (dx < 0 ? -dx : dx) + f->size, (dy < 0 ? -dy : dy) + f->size);
            } else {
                paint(ax, ay, f->size, f->size);
                paint(bx, by, f->size, f->size);
            }
        }
    } else if (theme == 2) {
        for (int i = 0; i < COUNT(LIGHTS); i++)
            if (light_on(i, was) != light_on(i, now)) paint(LIGHTS[i].x, LIGHTS[i].y, LIGHT_PX, LIGHT_PX);
    }
}

// The lent memory laid out, the colours and the words made: before anything is drawn.
static void begin(uint32_t now_ms) {
    astep = now_ms / STEP_MS;
    buf = desk_scratch();
    pal = buf + DESK_W;
    cur = (char (*)[WORDS_MAX])(pal + 256);
    for (int i = 0; i < 256; i++) pal[i] = desk_tone(desk_art[theme].pal[i]);
    for (int s = 0; s < S_N; s++) words(s, now_ms, cur[s], WORDS_MAX);
}
void desk_show(uint32_t now_ms) {
    begin(now_ms);
    paint(0, 0, DESK_W, DESK_H);
    for (int s = 0; s < S_N; s++) seen[s] = fnv(cur[s]);
    aprev = astep;
    drawn = true;
}
void desk_tick(uint32_t now_ms) {
    if (!drawn) { desk_show(now_ms); return; }
    begin(now_ms);
    for (int i = 0; i < LOOK[theme].n; i++) {
        const item_t *it = &LOOK[theme].items[i];
        if (it->slot == S_LABEL || fnv(cur[it->slot]) == seen[it->slot]) continue;
        paint(it->x - OVER, it->y, it->w + 2 * OVER, item_h(it));
    }
    for (int s = 0; s < S_N; s++) seen[s] = fnv(cur[s]);
    if (astep != aprev) move();
    aprev = astep;
}

// ---- the Mac's lines ------------------------------------------------------------------------------------------
// Text as the faces have it: ASCII, the degree sign and the middle dot; anything else from UTF-8 becomes '?'.
static void take(char *o, size_t n, const char *s, const char *end) {
    size_t k = 0;
    while (s < end && k + 1 < n) {
        unsigned char c = (unsigned char)*s++;
        if (c < 32) continue;
        if (c < 127) { o[k++] = (char)c; continue; }
        if (c == 0xC2 && s < end && ((unsigned char)*s == 0xB0 || (unsigned char)*s == 0xB7)) {
            o[k++] = (unsigned char)*s == 0xB0 ? 0x7f : (char)0x80;
            s++;
            continue;
        }
        while (s < end && ((unsigned char)*s & 0xC0) == 0x80) s++;   // the rest of a character we don't have
        o[k++] = '?';
    }
    o[k] = 0;
}
// The next field of a line cut at '|'.
static const char *field(const char **s, const char **end) {
    const char *a = *s, *b = a;
    while (*b && *b != '|') b++;
    *end = b;
    *s = *b ? b + 1 : b;
    return a;
}
static bool number(const char *a, const char *end, long *v) {
    bool neg = a < end && *a == '-';
    if (neg) a++;
    if (a == end || end - a > 9) return false;
    long n = 0;
    for (; a < end; a++) {
        if (*a < '0' || *a > '9') return false;
        n = n * 10 + (*a - '0');
    }
    *v = neg ? -n : n;
    return true;
}
bool desk_line(const char *s, uint32_t now_ms) {
    if (*s == '!') s++;
    char kind = *s;
    if (!kind || s[1] != ' ') return false;
    s += 2;
    const char *a, *e;
    long v, v2;
    switch (kind) {
    case 'T': {
        // "2026-12-14 21:47:05": six numbers, each ended by the character after it
        static const char END[6] = {'-', '-', ' ', ':', ':', 0};
        long t[6];
        for (int i = 0; i < 6; i++) {
            const char *b = s;
            while (*b >= '0' && *b <= '9') b++;
            if (*b != END[i] || !number(s, b, &t[i])) return false;
            s = b + 1;
        }
        long y = t[0], mo = t[1], d = t[2], h = t[3], mi = t[4], sec = t[5];
        if (y < 2024 || y > 2099 || mo < 1 || mo > 12 || d < 1 || d > month_days((int)y, (int)mo) || h < 0 || h > 23 || mi < 0 ||
            mi > 59 || sec < 0 || sec > 60)
            return false;
        in.y = (int16_t)y, in.mo = (int8_t)mo, in.d = (int8_t)d, in.h = (int8_t)h, in.mi = (int8_t)mi, in.s = (int8_t)sec;
        in.set_ms = now_ms, in.timed = true;
        return true;
    }
    case 'W':
        a = field(&s, &e);
        if (!number(a, e, &v) || v < -60 || v > 60) return false;
        in.temp = (int8_t)v, in.wx = true;
        a = field(&s, &e), take(in.cond, sizeof in.cond, a, e);
        a = field(&s, &e), take(in.cond_short, sizeof in.cond_short, a, e);
        a = field(&s, &e), take(in.wx_line, sizeof in.wx_line, a, e);
        return true;
    case 'H': a = field(&s, &e), take(in.hw, sizeof in.hw, a, e); return true;
    case 'N':
        a = field(&s, &e), take(in.next_time, sizeof in.next_time, a, e);
        a = field(&s, &e), take(in.next_title, sizeof in.next_title, a, e);
        return true;
    case 'P':
    case 'A':
        a = field(&s, &e);
        if (!number(a, e, &v) || v < 0) return false;
        a = field(&s, &e);
        if (!number(a, e, &v2) || v2 < 0) v2 = -1;
        if (kind == 'P') in.plays = v, in.plays_today = v2;
        else in.dl = v, in.dl_today = v2;
        return true;
    case 'L':   // a name: which (0 the place, 1 and 2 the counts, 3 the services), then the word
        a = field(&s, &e);
        if (!number(a, e, &v) || v < 0 || v > 3) return false;
        a = field(&s, &e), take(in.lab[v], sizeof in.lab[v], a, e);
        if (!in.lab[v][0]) snprintf(in.lab[v], sizeof in.lab[v], "%s", LAB_DEFAULT[v]);
        return true;
    case 'M':
        a = field(&s, &e);
        if (!number(a, e, &v) || v < 0 || v > 999) return false;
        a = field(&s, &e);
        if (!number(a, e, &v2) || v2 < 0 || v2 > 999) return false;
        in.up = (int16_t)v, in.down = (int16_t)v2;
        return true;
    }
    return false;
}

void desk_init(void) {
    memset(&in, 0, sizeof in);
    in.plays = in.plays_today = in.dl = in.dl_today = -1;
    in.up = in.down = -1;
    for (int i = 0; i < 4; i++) snprintf(in.lab[i], sizeof in.lab[i], "%s", LAB_DEFAULT[i]);
    drawn = false;
}
void desk_set_theme(int t) {
    theme = ((t % DESK_THEMES) + DESK_THEMES) % DESK_THEMES;
    drawn = false;
}
int desk_theme(void) { return theme; }
const char *desk_theme_name(void) { return desk_art[theme].name; }
bool desk_has_time(void) { return in.timed; }
