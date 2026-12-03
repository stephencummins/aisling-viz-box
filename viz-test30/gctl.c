// (test 29) Another firmware's controls page; (test 30) as faders. See gctl.h.
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "gctl.h"

#define GC_START_PX  8     // a touch on a fader moves this far up or down before it's a drag
#define GC_LAND_PX   20    // as perf.h's LAND_TRAVEL_PX: the landscape's drag begins this far from the touch
#define GC_LAND_W    480   // the picture is the whole screen's width (ui.h) ...
#define GC_LAND_H    GC_PAGE_H   // ... and the page's height

static const profile_t EMPTY;   // all unset: what a page with no profile shows

static const profile_t *prof(const gctl_t *g) { return g->p ? g->p : &EMPTY; }

// The switches: the effects that are set, and ALL OFF when there are two or more; a row of up to six, else two. None:
// no row, and the faders the whole page. (Stephen: "Take out Stop and ALL off too. and landscape ... unless they are
// needed?": no LANDSCAPE, a tap on the faders goes back to the picture; ALL OFF only where it saves taps.)
static void lay_out(gctl_t *g) {
    const profile_t *p = prof(g);
    int n = 0;
    for (int i = 0; i < PROF_FX; i++)
        if (p->fx[i].set) g->order[n++] = (int8_t)i;
    if (n >= 2) g->order[n++] = GC_ALLOFF;
    g->n_cell = (uint8_t)n;
    g->n_row = n == 0 ? 0 : n <= GC_PER_ROW ? 1 : 2;
    g->fader_h = (int16_t)(GC_PAGE_H - (g->n_row == 0 ? 0 : g->n_row == 1 ? GC_ROW1_H : 2 * GC_ROW2_H));
}

void gctl_reset(gctl_t *g) {
    const profile_t *p = prof(g);
    for (int i = 0; i < PROF_KNOBS; i++) g->knob[i] = p->knob[i].set ? p->knob[i].start : 64, g->knob_sent[i] = false;
    for (int a = 0; a < 2; a++) g->pad[a] = p->pad[a].set ? p->pad[a].start : 64, g->pad_sent[a] = false;
    memset(g->on, 0, sizeof g->on);
    memset(g->name, 0, sizeof g->name);
    memset(g->said, 0, sizeof g->said);
    lay_out(g);
    g->k = g->cell = g->press = -1;
    g->k_drag = g->cand = g->cell_left = g->l_drag = false;
    g->due = 0;
    g->dirty = 1u << 31;
}

void gctl_init(gctl_t *g, const profile_t *p) {
    memset(g, 0, sizeof *g);
    g->p = p;
    gctl_reset(g);
}

bool gctl_slot(const gctl_t *g, int s, uint8_t *cc) {
    const profile_t *p = prof(g);
    const prof_ctl_t *c = s < GS_PAD ? &p->knob[s] : s < GS_FX ? &p->pad[s - GS_PAD] : s < GS_N ? &p->fx[s - GS_FX] : NULL;
    if (!c || !c->set) return false;
    *cc = c->cc;
    return true;
}

int gctl_knob_at(const gctl_t *g, int x, int y) {
    if (x < 0 || x >= UI_W || y < 0 || y >= g->fader_h) return -1;
    return x / GC_CW;
}

static int row_h(const gctl_t *g) { return g->n_row == 1 ? GC_ROW1_H : GC_ROW2_H; }
static int per_row(const gctl_t *g) { return g->n_row ? (g->n_cell + g->n_row - 1) / g->n_row : 0; }

bool gctl_cell_rect(const gctl_t *g, int c, int *x, int *y, int *w, int *h) {
    int pr = per_row(g);
    for (int j = 0; j < g->n_cell; j++) {
        if (g->order[j] != c) continue;
        int col = j % pr, row = j / pr;
        *x = col * UI_W / pr;
        *w = (col + 1) * UI_W / pr - *x;
        *y = g->fader_h + row * row_h(g);
        *h = row_h(g);
        return true;
    }
    return false;
}

int gctl_cell_at(const gctl_t *g, int x, int y) {
    if (x < 0 || x >= UI_W || y < g->fader_h || y >= GC_PAGE_H) return -1;
    int pr = per_row(g), j = (y - g->fader_h) / row_h(g) * pr + x * pr / UI_W;
    return j < g->n_cell ? g->order[j] : -1;
}

static void send(gctl_t *g, int s, uint8_t v) {
    g->out[s] = v;
    g->due |= 1u << s;
    g->n_sends++;
}

// A knob's value, known now (sent, or heard): what the reader said of it before is out of date.
static void knob_is(gctl_t *g, int i, uint8_t v) {
    g->knob[i] = v;
    g->knob_sent[i] = true;
    g->said[i][0] = 0;
    g->dirty |= 1u << (12 + i);
}

// A reading far from the last is held until the next agrees with it (one wild reading doesn't move anything).
// False: this reading is to be passed over.
static bool take(gctl_t *g, int x, int y, bool first) {
    if (!first && (abs(x - g->lastx) > GC_JUMP_PX || abs(y - g->lasty) > GC_JUMP_PX) &&
        (!g->cand || abs(x - g->cx) > GC_JUMP_PX || abs(y - g->cy) > GC_JUMP_PX)) {
        g->cand = true;
        g->cx = (int16_t)x;
        g->cy = (int16_t)y;
        g->n_glitches++;
        return false;
    }
    g->cand = false;
    g->lastx = (int16_t)x;
    g->lasty = (int16_t)y;
    return true;
}

// The track's length in pixels: the whole 0-127.
static int travel(const gctl_t *g) { return g->fader_h - GC_TRACK_T - GC_TRACK_B; }

void gctl_touch(gctl_t *g, int x, int y, bool first, bool live) {
    const profile_t *p = prof(g);
    if (first) {
        g->k = (int8_t)gctl_knob_at(g, x, y);
        if (g->k >= 0 && !p->knob[g->k].set) g->k = -1;
        g->k_drag = g->moved = false;
        g->y0 = g->ty0 = (int16_t)y;
        g->x0 = (int16_t)x;
        g->cell = g->press = (int8_t)gctl_cell_at(g, x, y);
        g->cell_left = false;
        if (g->press >= 0) g->dirty |= 1u << g->press;
    }
    if (!take(g, x, y, first)) return;
    if (abs(x - g->x0) >= GC_START_PX || abs(y - g->ty0) >= GC_START_PX) g->moved = true;   // no tap (back) now
    if (g->k >= 0) {
        if (!g->k_drag && abs(y - g->y0) >= GC_START_PX) {
            g->k_drag = true;
            g->y0 = (int16_t)y;
            g->kbase = g->knob[g->k];
            g->dirty |= 1u << (12 + g->k);   // its name in the accent while it's dragged
        }
        if (!g->k_drag) return;
        int v = g->kbase + (g->y0 - y) * 127 / travel(g);   // up is more
        v = v < 0 ? 0 : v > 127 ? 127 : v;
        if (v == g->knob[g->k] && g->knob_sent[g->k]) return;
        if (!live) {
            g->n_refused++;
            return;
        }
        knob_is(g, g->k, (uint8_t)v);
        send(g, GS_KNOB + g->k, (uint8_t)v);
        return;
    }
    int c = gctl_cell_at(g, x, y);
    if (c != g->cell) {
        g->cell = (int8_t)c;
        bool was = !g->cell_left;
        if (c != g->press) g->cell_left = true;
        if (was && g->cell_left && g->press >= 0) g->dirty |= 1u << g->press;   // shown pressed no longer
    }
}

int gctl_release(gctl_t *g, bool ok, bool live) {
    const profile_t *p = prof(g);
    int c = g->press, go = GC_STAY;
    bool tap = ok && c >= 0 && !g->cell_left && g->k < 0;
    bool back = ok && c < 0 && !g->moved && g->ty0 < g->fader_h;   // a tap on the faders (hardly moved): the picture
    if (g->k >= 0) g->dirty |= 1u << (12 + g->k);
    g->press = g->cell = g->k = -1;
    g->k_drag = g->cand = false;
    if (c >= 0) g->dirty |= 1u << c;
    if (back) return GC_GO_LAND;
    if (!tap) return GC_STAY;
    if (c == GC_ALLOFF) {
        for (int i = 0; i < PROF_FX; i++) {
            if (!g->on[i] || !p->fx[i].set) continue;
            if (!live) {
                g->n_refused++;
                continue;
            }
            g->on[i] = false;
            send(g, GS_FX + i, p->fx[i].off);
            g->dirty |= 1u << i;
        }
    } else if (c < PROF_FX && p->fx[c].set) {
        if (!live) {
            g->n_refused++;
        } else {
            g->on[c] = !g->on[c];
            send(g, GS_FX + c, g->on[c] ? p->fx[c].on : p->fx[c].off);
        }
    }
    return go;
}

static int axis(int px, int span, bool up) {
    int d = up ? span - 1 - px : px;
    return d <= 0 ? 0 : d >= span - 1 ? 127 : (d * 127 + (span - 1) / 2) / (span - 1);
}

void gctl_land_touch(gctl_t *g, int x, int y, bool first, bool live) {
    const profile_t *p = prof(g);
    if (first) {
        g->lx0 = (int16_t)x;
        g->ly0 = (int16_t)y;
        g->l_drag = false;
    }
    if (!take(g, x, y, first)) return;
    if (!g->l_drag && (abs(x - g->lx0) >= GC_LAND_PX || abs(y - g->ly0) >= GC_LAND_PX)) g->l_drag = true;
    if (!g->l_drag) return;
    int v[2] = {axis(x, GC_LAND_W, false), axis(y, GC_LAND_H, true)};
    for (int a = 0; a < 2; a++) {
        if (!p->pad[a].set || (g->pad_sent[a] && v[a] == g->pad[a])) continue;
        if (!live) {
            g->n_refused++;
            continue;
        }
        g->pad[a] = (uint8_t)v[a];
        g->pad_sent[a] = true;
        send(g, GS_PAD + a, (uint8_t)v[a]);
        for (int i = 0; i < PROF_KNOBS; i++)   // (test 30) a knob on the same CC is where the pad put it
            if (p->knob[i].set && p->knob[i].cc == p->pad[a].cc) knob_is(g, i, (uint8_t)v[a]);
    }
}

bool gctl_land_release(gctl_t *g, bool ok) {
    bool d = g->l_drag;
    g->l_drag = g->cand = false;
    return d;
}

// ---------------------------------------------------------------- (test 30) from the firmware

bool gctl_follow(gctl_t *g, uint8_t ch, uint8_t cc, uint8_t v) {
    const profile_t *p = prof(g);
    bool moved = false;
    if (ch != p->channel || v > 127) return false;
    for (int i = 0; i < PROF_KNOBS; i++) {
        const prof_ctl_t *k = &p->knob[i];
        if (!k->set || !k->follow || k->cc != cc || (g->k == i && g->k_drag)) continue;
        knob_is(g, i, v);
        g->n_follows++;
        moved = true;
    }
    return moved;
}

const char *gctl_name(const gctl_t *g, int i) { return g->name[i][0] ? g->name[i] : prof(g)->knob[i].label; }

// out = s[0..n), trimmed of spaces and a last '.', at most cap - 1 characters.
static void trimmed(char *out, size_t cap, const char *s, size_t n) {
    while (n && (*s == ' ' || *s == '\t')) s++, n--;
    while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '.')) n--;
    if (n >= cap) n = cap - 1;
    memcpy(out, s, n);
    out[n] = 0;
}

bool gctl_said(gctl_t *g, const char *text, size_t n) {
    const profile_t *p = prof(g);
    size_t w = strlen(p->names_from);
    if (!w || !text) return false;
    // "HOME. FOG. DREAD. SHIVER. DEPTH": the word, then names each after ". "
    if (n > w + 1 && !strncasecmp(text, p->names_from, w) && text[w] == '.') {
        char nm[PROF_KNOBS][PROF_LABEL + 1] = {{0}};
        const char *s = text + w + 1, *e = text + n;
        for (int i = 0; i < PROF_KNOBS && s < e; i++) {
            const char *d = memchr(s, '.', (size_t)(e - s));
            const char *end = d ? d : e;
            trimmed(nm[i], sizeof nm[i], s, (size_t)(end - s));
            s = d ? d + 1 : e;
        }
        if (memcmp(nm, g->name, sizeof nm)) {   // another instrument's (or page's) knobs: their values not known
            memcpy(g->name, nm, sizeof nm);
            for (int i = 0; i < PROF_KNOBS; i++) g->knob_sent[i] = false, g->said[i][0] = 0;
            g->dirty |= 0xFu << 12;
        }
        g->n_names++;
        return true;
    }
    // "FOG 42": a knob's name, a space, its value
    for (int i = 0; i < PROF_KNOBS; i++) {
        const char *nm = gctl_name(g, i);
        size_t l = strlen(nm);
        if (!p->knob[i].set || !l || n <= l + 1 || strncasecmp(text, nm, l) || text[l] != ' ') continue;
        char v[GC_SAID];
        trimmed(v, sizeof v, text + l + 1, n - l - 1);
        if (!v[0]) continue;
        if (strcmp(v, g->said[i])) {
            memcpy(g->said[i], v, sizeof v);
            g->dirty |= 1u << (12 + i);
        }
        g->n_said++;
        return true;
    }
    return false;
}

void gctl_value(const gctl_t *g, int i, char *out, size_t n) {
    const prof_ctl_t *k = &prof(g)->knob[i];
    if (g->said[i][0]) snprintf(out, n, "%s", g->said[i]);
    else if (k->show) snprintf(out, n, "%u", (unsigned)((g->knob[i] * k->show + 63) / 127));   // as h1 takes CC in
    else snprintf(out, n, "%u", g->knob[i]);
}

void gctl_redraw(gctl_t *g) { g->dirty |= 1u << 31; }

// ---------------------------------------------------------------- drawing (the board's)

#ifndef GCTL_NO_LCD
#include "lcd.h"

#define C_CELL RGB(40, 34, 46)
#define C_BTN  RGB(52, 44, 60)
#define C_DIM  RGB(150, 140, 125)

// The profile's theme colour, or the box's own.
static uint16_t col(const gctl_t *g, int t, uint16_t own) {
    const profile_t *p = prof(g);
    if (!(p->theme_set >> t & 1u)) return own;
    uint32_t c = p->theme[t];
    return RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF);
}

static void centred(int x, int y, int w, const char *s, int scale, uint16_t fg, uint16_t bg) {
    int tw = (int)strlen(s) * 6 * scale;
    lcd_text(x + (w - tw + 1) / 2, y, s, scale, fg, bg);
}

static void draw_fader(const gctl_t *g, int i) {
    const prof_ctl_t *k = &prof(g)->knob[i];
    uint16_t bg = col(g, PT_BG, C_BLACK), text = col(g, PT_TEXT, C_VELLUM), acc = col(g, PT_ACCENT, C_ORANGE),
             fad = col(g, PT_FADER, C_CELL);
    int x = i * GC_CW + 1, w = GC_CW - 2;
    lcd_fill_rect(x, 0, w, g->fader_h, bg);
    if (!k->set) return;
    bool drag = g->k == i && g->k_drag;
    const char *nm = gctl_name(g, i);
    int ns = (int)strlen(nm) * 12 <= w - 4 ? 2 : 1;
    centred(x, ns == 2 ? 6 : 10, w, nm, ns, drag ? acc : g->name[i][0] ? text : C_DIM, bg);
    char v[GC_SAID + 2];
    gctl_value(g, i, v, sizeof v);
    centred(x, 28, w, v, 2, g->knob_sent[i] ? text : C_GREY, bg);
    // the track, filled from the bottom to the value in the accent, and the cap at the value
    int top = GC_TRACK_T, bot = g->fader_h - GC_TRACK_B, len = bot - top, cx = x + w / 2;
    int at = bot - g->knob[i] * len / 127;
    lcd_fill_rect(cx - 4, top, 8, at - top, fad);
    lcd_fill_rect(cx - 4, at, 8, bot - at, g->knob_sent[i] ? acc : C_GREY);
    int cy = at - 7 < top - 7 ? top - 7 : at - 7;
    lcd_fill_rect(cx - 28, cy, 56, 14, drag ? acc : fad);
    lcd_fill_rect(cx - 24, cy + 6, 48, 2, g->knob_sent[i] ? text : C_GREY);
}

static void draw_cell(const gctl_t *g, int c) {
    const profile_t *p = prof(g);
    int x, y, w, h;
    if (!gctl_cell_rect(g, c, &x, &y, &w, &h)) return;
    x += 1, y += 1, w -= 2, h -= 2;
    uint16_t text = col(g, PT_TEXT, C_VELLUM), acc = col(g, PT_ACCENT, C_ORANGE), fad = col(g, PT_FADER, C_CELL),
             btn = col(g, PT_FADER, C_BTN);
    bool pr = c == g->press && !g->cell_left;
    const char *name;
    uint16_t fg, bg;
    if (c == GC_ALLOFF) {
        name = "ALL OFF";
        fg = pr ? C_BLACK : text;
        bg = pr ? C_GREY : btn;
    } else {
        name = p->fx[c].label;
        bool on = g->on[c];
        fg = pr || on ? C_BLACK : text;
        bg = pr ? C_GREY : on ? acc : fad;
    }
    lcd_fill_rect(x, y, w, h, bg);
    int scale = (int)strlen(name) * 12 <= w - 4 ? 2 : 1;
    centred(x, y + (h - 7 * scale) / 2, w, name, scale, fg, bg);
}

void gctl_draw(gctl_t *g) {
    uint32_t d = g->dirty;
    if (!d) return;
    g->dirty = 0;
    if (d >> 31) {
        lcd_fill_rect(0, 0, LCD_W, GC_PAGE_H, col(g, PT_BG, C_BLACK));
        d = 0xFFFFu;
    }
    for (int i = 0; i < PROF_KNOBS; i++)
        if (d >> (12 + i) & 1u) draw_fader(g, i);
    for (int c = 0; c < GC_CELLS; c++)
        if (d >> c & 1u) draw_cell(g, c);
}
#endif
