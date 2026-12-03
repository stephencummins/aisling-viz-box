// (test 29) Another firmware's controls page, from its profile (profile.h). It stands where AISLING's effects page
// does: a tap on the firmware's text page opens it, when the profile has a knob or an effect.
//
//   y 0-83     the knobs: four cells of 116 across. A finger dragged sideways turns one (relative, from the value
//              last sent, or the profile's start; KC_TRAVEL_PX for the whole 0-127), and its CC goes as it moves.
//   y 84-271   twelve cells, 4 across and 3 down: the profile's effects 1-10 (a tap sends its "on", a second tap
//              its "off"), ALL OFF (every effect that is on, off), and LANDSCAPE (back to the picture).
//
// And the landscape as the pad (as perf's, test 10): a drag that has travelled LAND_TRAVEL_PX sends "pad across"
// and "pad up", 0-127 over the picture's width and height (up is more). Before it travels, it's a tap or a hold.
//
// No hardware here: main.c feeds it the touch and sends what it asks for (out[], due), as perf's; the drawing is
// gctl_draw's, which the host checks leave out (GCTL_NO_LCD).
#ifndef VIZ_GCTL_H_INCLUDED
#define VIZ_GCTL_H_INCLUDED
#include <stdbool.h>
#include <stdint.h>
#include "profile.h"
#include "ui.h"

#define GC_KNOB_H   84
#define GC_COLS     4
#define GC_ROWS     3
#define GC_CW       (UI_W / GC_COLS)            // 116
#define GC_CH       62                          // 84 + 3 * 62 = 270
#define GC_CELLS    (GC_COLS * GC_ROWS)         // 12: effects 0-9, then ALL OFF, LANDSCAPE
#define GC_ALLOFF   10
#define GC_LAND     11
#define GC_JUMP_PX  40                          // a reading this far from the last is held till the next agrees

// out's slots: the four knobs, the pad's two, then the ten effects
enum { GS_KNOB = 0, GS_PAD = 4, GS_FX = 6, GS_N = 16 };
enum { GC_STAY, GC_GO_LAND };

typedef struct {
    const profile_t *p;
    uint8_t knob[PROF_KNOBS];      // each knob's value (its start until sent)
    bool knob_sent[PROF_KNOBS];
    bool on[PROF_FX];
    uint8_t pad[2];
    bool pad_sent[2];
    // the touch
    int8_t k;                      // the knob this touch started on (-1)
    bool k_drag;
    int16_t x0, lastx, lasty;
    bool cand;                     // a far reading held
    int16_t cx, cy;
    uint8_t kbase;
    int8_t cell, press;            // the cell under the touch now; the cell shown pressed (-1)
    bool cell_left;                // it left the cell it began on
    int16_t lx0, ly0;              // where a touch on the landscape began
    bool l_drag;
    // out: main.c sends slot s (gctl_slot) for each bit of due, and clears it
    uint8_t out[GS_N];
    uint32_t due;
    uint32_t dirty;                // bit c (0-11) a cell; bit 12+i knob i; bit 31 the whole page
    uint32_t n_sends, n_refused, n_glitches;
} gctl_t;

void gctl_init(gctl_t *g, const profile_t *p);   // p may be NULL: nothing on the page, nothing sent
// Unplugged, or the profile gone: nothing on, nothing sent, the knobs back at their starts.
void gctl_reset(gctl_t *g);
// The CC a slot goes on, and whether the profile has it.
bool gctl_slot(const gctl_t *g, int s, uint8_t *cc);
int gctl_cell_at(int x, int y);                  // 0-11, or -1 (the knob row, or off the page)
int gctl_knob_at(int x, int y);                  // 0-3, or -1

void gctl_touch(gctl_t *g, int x, int y, bool first, bool live);
int gctl_release(gctl_t *g, bool ok, bool live);    // GC_STAY or GC_GO_LAND

void gctl_land_touch(gctl_t *g, int x, int y, bool first, bool live);
bool gctl_land_release(gctl_t *g, bool ok);      // true: it was a drag

void gctl_redraw(gctl_t *g);
void gctl_draw(gctl_t *g);
#endif
