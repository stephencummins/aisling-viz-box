// (test 29) Another firmware's controls page. See gctl.h.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gctl.h"

#define GC_START_PX  10    // as knobctl's KC_START_PX: a touch on a knob moves this far before it's a drag
#define GC_TRAVEL_PX 300   // as KC_TRAVEL_PX: the whole 0-127
#define GC_LAND_PX   20    // as perf.h's LAND_TRAVEL_PX: the landscape's drag begins this far from the touch
#define GC_LAND_W    480   // the picture is the whole screen's width (ui.h) ...
#define GC_LAND_H    272   // ... and the page's height

static const profile_t EMPTY;   // all unset: what a page with no profile shows

static const profile_t *prof(const gctl_t *g) { return g->p ? g->p : &EMPTY; }

void gctl_reset(gctl_t *g) {
    const profile_t *p = prof(g);
    for (int i = 0; i < PROF_KNOBS; i++) g->knob[i] = p->knob[i].set ? p->knob[i].start : 64, g->knob_sent[i] = false;
    for (int a = 0; a < 2; a++) g->pad[a] = p->pad[a].set ? p->pad[a].start : 64, g->pad_sent[a] = false;
    memset(g->on, 0, sizeof g->on);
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

int gctl_knob_at(int x, int y) {
    if (x < 0 || x >= UI_W || y < 0 || y >= GC_KNOB_H) return -1;
    return x / GC_CW;
}

int gctl_cell_at(int x, int y) {
    if (x < 0 || x >= UI_W || y < GC_KNOB_H || y >= GC_KNOB_H + GC_ROWS * GC_CH) return -1;
    return (y - GC_KNOB_H) / GC_CH * GC_COLS + x / GC_CW;
}

static void send(gctl_t *g, int s, uint8_t v) {
    g->out[s] = v;
    g->due |= 1u << s;
    g->n_sends++;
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

void gctl_touch(gctl_t *g, int x, int y, bool first, bool live) {
    const profile_t *p = prof(g);
    if (first) {
        g->k = (int8_t)gctl_knob_at(x, y);
        if (g->k >= 0 && !p->knob[g->k].set) g->k = -1;
        g->k_drag = false;
        g->x0 = (int16_t)x;
        g->cell = g->press = (int8_t)gctl_cell_at(x, y);
        g->cell_left = false;
        if (g->press >= 0) g->dirty |= 1u << g->press;
    }
    if (!take(g, x, y, first)) return;
    if (g->k >= 0) {
        if (!g->k_drag && abs(x - g->x0) >= GC_START_PX) {
            g->k_drag = true;
            g->x0 = (int16_t)x;
            g->kbase = g->knob[g->k];
            g->dirty |= 1u << (12 + g->k);   // its name in orange while it's dragged
        }
        if (!g->k_drag) return;
        int v = g->kbase + (x - g->x0) * 127 / GC_TRAVEL_PX;
        v = v < 0 ? 0 : v > 127 ? 127 : v;
        if (v == g->knob[g->k] && g->knob_sent[g->k]) return;
        if (!live) {
            g->n_refused++;
            return;
        }
        g->knob[g->k] = (uint8_t)v;
        g->knob_sent[g->k] = true;
        send(g, GS_KNOB + g->k, (uint8_t)v);
        g->dirty |= 1u << (12 + g->k);
        return;
    }
    int c = gctl_cell_at(x, y);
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
    if (g->k >= 0) g->dirty |= 1u << (12 + g->k);
    g->press = g->cell = g->k = -1;
    g->k_drag = g->cand = false;
    if (c >= 0) g->dirty |= 1u << c;
    if (!tap) return GC_STAY;
    if (c == GC_LAND) {
        go = GC_GO_LAND;
    } else if (c == GC_ALLOFF) {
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
    }
}

bool gctl_land_release(gctl_t *g, bool ok) {
    bool d = g->l_drag;
    g->l_drag = g->cand = false;
    return d;
}

void gctl_redraw(gctl_t *g) { g->dirty |= 1u << 31; }

// ---------------------------------------------------------------- drawing (the board's)

#ifndef GCTL_NO_LCD
#include "lcd.h"

#define C_CELL RGB(40, 34, 46)
#define C_BTN  RGB(52, 44, 60)
#define C_DIM  RGB(150, 140, 125)

static void centred(int x, int y, int w, const char *s, int scale, uint16_t fg, uint16_t bg) {
    int tw = (int)strlen(s) * 6 * scale;
    lcd_text(x + (w - tw + 1) / 2, y, s, scale, fg, bg);
}

static void draw_knob(const gctl_t *g, int i) {
    const prof_ctl_t *k = &prof(g)->knob[i];
    int x = i * GC_CW + 1, w = GC_CW - 2, h = GC_KNOB_H - 2;
    lcd_fill_rect(x, 1, w, h, k->set ? C_CELL : C_BLACK);
    if (!k->set) return;
    bool drag = g->k == i && g->k_drag;
    centred(x, 8, w, k->label, 1, drag ? C_ORANGE : C_DIM, C_CELL);
    char v[8];
    snprintf(v, sizeof v, "%u", g->knob[i]);
    centred(x, 26, w, v, 3, g->knob_sent[i] ? C_VELLUM : C_GREY, C_CELL);
    int bw = (w - 16) * g->knob[i] / 127;   // a bar: where it is in 0-127
    lcd_fill_rect(x + 8, h - 10, bw, 4, C_ORANGE);
    lcd_fill_rect(x + 8 + bw, h - 10, w - 16 - bw, 4, C_BTN);
}

static void draw_cell(const gctl_t *g, int c) {
    const profile_t *p = prof(g);
    int x = (c % GC_COLS) * GC_CW + 1, y = GC_KNOB_H + c / GC_COLS * GC_CH + 1, w = GC_CW - 2, h = GC_CH - 2;
    bool pr = c == g->press && !g->cell_left;
    const char *name;
    uint16_t fg, bg;
    if (c == GC_ALLOFF || c == GC_LAND) {
        name = c == GC_ALLOFF ? "ALL OFF" : "LANDSCAPE";
        fg = pr ? C_BLACK : C_VELLUM;
        bg = pr ? C_GREY : C_BTN;
    } else if (p->fx[c].set) {
        name = p->fx[c].label;
        bool on = g->on[c];
        fg = pr || on ? C_BLACK : C_VELLUM;
        bg = pr ? C_GREY : on ? C_ORANGE : C_CELL;
    } else {
        lcd_fill_rect(x, y, w, h, C_BLACK);
        return;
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
        lcd_fill_rect(0, 0, LCD_W, GC_LAND_H, C_BLACK);
        d = 0xFFFFu;
    }
    for (int i = 0; i < PROF_KNOBS; i++)
        if (d >> (12 + i) & 1u) draw_knob(g, i);
    for (int c = 0; c < GC_CELLS; c++)
        if (d >> c & 1u) draw_cell(g, c);
}
#endif
