// (test 29) Another firmware's controls page, from its profile (profile.h). It stands where AISLING's effects page
// does: a tap on the firmware's text page opens it, when the profile has a knob or an effect.
//
// (test 30) Four tall faders, side by side like a mixer's, over a thin row of switches (Stephen: "A bar you can drag
// any of the 4 on the touchscreen would be nice"):
//
//   the faders   four columns of 116, from the top to the switches. A finger dragged up or down in a column moves
//                its fader (relative, from where it is: no jump on touching; the track's length for the whole
//                0-127), and its CC goes as it moves. Each shows its name, its value and where it is.
//                  - the name: the profile's, or the firmware's own from the screen reader ("names from reader")
//                  - the value: as the firmware shows it ("show 100": 0-100), or what the reader says it is
//                  - follow: the firmware's CC coming back moves the fader (its own knob turned on the FM-1)
//                A value not known (before anything is sent or heard, or once the names change) is shown grey.
//   the switches the profile's effects that are set, then ALL OFF (if there are two or more), in one row (up to
//                six) or two (up to eleven), along the bottom; none, and the faders take the whole page. A tap on an
//                effect sends its "on", a second tap its "off"; ALL OFF switches off every effect that is on.
//   back         a tap on the faders (a touch that doesn't drag one) goes back to the picture.
//
// And the landscape as the pad (as perf's, test 10): a drag that has travelled LAND_TRAVEL_PX sends "pad across"
// and "pad up", 0-127 over the picture's width and height (up is more). Before it travels, it's a tap or a hold.
// (Test 30) A pad axis on a knob's CC moves that knob's fader too.
//
// No hardware here: main.c feeds it the touch, the MIDI from the FM-1 and the reader's words, and sends what it
// asks for (out[], due), as perf's; the drawing is gctl_draw's, which the host checks leave out (GCTL_NO_LCD).
#ifndef VIZ_GCTL_H_INCLUDED
#define VIZ_GCTL_H_INCLUDED
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "profile.h"
#include "ui.h"

#define GC_PAGE_H   272                         // the page, as the picture's height
#define GC_CW       (UI_W / PROF_KNOBS)         // 116: a fader's column
#define GC_ROW1_H   52                          // the switches in one row ...
#define GC_ROW2_H   44                          // ... or each of two
#define GC_PER_ROW  6                           // the most in a row
#define GC_TRACK_T  52                          // a fader's track: from this far below the top ...
#define GC_TRACK_B  12                          // ... to this far above the switches
#define GC_CELLS    11                          // effects 0-9, then ALL OFF
#define GC_ALLOFF   10
#define GC_JUMP_PX  40                          // a reading this far from the last is held till the next agrees
#define GC_SAID     10                          // a value said by the reader, at most 9 characters

// out's slots: the four knobs, the pad's two, then the ten effects
enum { GS_KNOB = 0, GS_PAD = 4, GS_FX = 6, GS_N = 16 };
enum { GC_STAY, GC_GO_LAND };

typedef struct {
    const profile_t *p;
    uint8_t knob[PROF_KNOBS];      // each knob's value 0-127 (its start until sent or heard)
    bool knob_sent[PROF_KNOBS];    // known: sent, or heard back from the firmware (else shown grey)
    bool on[PROF_FX];
    uint8_t pad[2];
    bool pad_sent[2];
    // (test 30) from the firmware
    char name[PROF_KNOBS][PROF_LABEL + 1];   // the reader's names ("": the profile's)
    char said[PROF_KNOBS][GC_SAID];          // the value the reader last said ("": shown from knob[])
    // (test 30) the layout, from the profile
    int8_t order[GC_CELLS];        // the switches shown, left to right, top to bottom: their cell numbers
    uint8_t n_cell, n_row;
    int16_t fader_h;               // the faders' height: the page less the switches
    // the touch
    int8_t k;                      // the fader this touch started on (-1)
    bool k_drag, moved;            // moved: it has gone GC_START_PX from where it began (no tap)
    int16_t y0, lastx, lasty, x0, ty0;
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
    uint32_t dirty;                // bit c (0-10) a cell; bit 12+i fader i; bit 31 the whole page
    uint32_t n_sends, n_refused, n_glitches, n_follows, n_names, n_said;
} gctl_t;

void gctl_init(gctl_t *g, const profile_t *p);   // p may be NULL: nothing on the page, nothing sent
// Unplugged, or the profile gone: nothing on, nothing sent, the knobs back at their starts, the names the profile's.
void gctl_reset(gctl_t *g);
// The CC a slot goes on, and whether the profile has it.
bool gctl_slot(const gctl_t *g, int s, uint8_t *cc);
int gctl_cell_at(const gctl_t *g, int x, int y);   // 0-10, or -1 (the faders, an empty place, or off the page)
int gctl_knob_at(const gctl_t *g, int x, int y);   // 0-3, or -1
// A switch's place (false: not shown).
bool gctl_cell_rect(const gctl_t *g, int c, int *x, int *y, int *w, int *h);

void gctl_touch(gctl_t *g, int x, int y, bool first, bool live);
int gctl_release(gctl_t *g, bool ok, bool live);    // GC_STAY or GC_GO_LAND

void gctl_land_touch(gctl_t *g, int x, int y, bool first, bool live);
bool gctl_land_release(gctl_t *g, bool ok);      // true: it was a drag

// (test 30) A CC from the firmware, on MIDI channel ch (0-15): a following knob on it moves (not while it's being
// dragged). True if one did.
bool gctl_follow(gctl_t *g, uint8_t ch, uint8_t cc, uint8_t v);
// (test 30) The reader's words (not NUL-ended): "<names from>. A. B. C. D" names the knobs; "<a knob's name>
// <value>" is that knob's value as the firmware shows it. Only with names_from in the profile. True if it was either.
bool gctl_said(gctl_t *g, const char *text, size_t n);
// (test 30) What a fader is called, and the value it shows.
const char *gctl_name(const gctl_t *g, int i);
void gctl_value(const gctl_t *g, int i, char *out, size_t n);

void gctl_redraw(gctl_t *g);
void gctl_draw(gctl_t *g);
#endif
