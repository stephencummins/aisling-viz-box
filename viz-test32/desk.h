// (test 31) THE DESK PAGE: a clock, the weather, the next thing in the diary and a few numbers, for the box's
// life on a desk between FM-1s. The box has no network and no clock of its own: a small program on the Mac sends
// lines down the USB cable ("!T 2026-12-14 21:47:05", "!W 6|light rain|rain|Dry by 23:00" ...) and the box keeps
// the time itself between them.
//
// The lines (each ends with a newline; fields are cut at '|'):
//   !T 2026-12-14 21:47:05              the time now, local
//   !W 6|light rain|rain|Dry by 23:00   the weather: degrees, the words, a short word, a second line
//   !H 02:14                            high water (or anything of five characters); empty clears it
//   !N 09:30|Team call                  the next thing in the diary: when, what; "!N |" for nothing
//   !P 5214|38    !A 1206|9             two counts: the total, and today's gain (may be left out)
//   !M 24|1                             services up | down, shown as a row of lights
//   !L 0|Southend                       a name: 0 the place, 1 and 2 the two counts, 3 the services
//
// Three looks, after Lo-FM's record sleeves: gnomes, le Brocquy, lo-fi. A look is a 480 x 320 picture in 256
// colours (flash, 154 KB) and three typefaces (a clock's digits, a big and a small hand), all in desk_art.c, which
// desk/make_assets.py writes. Nothing here holds a frame: a row is put together (the picture, then the words over
// it) and sent. The box has almost no RAM to spare (a few hundred bytes), so the row, the look's colours and the
// words being drawn live in memory the box lends while the page draws (desk_scratch), and what was last drawn is
// remembered as one number a slot. The page keeps about 300 bytes of its own. Only what changed is drawn again.
//
// desk.c knows nothing of the screen: the box gives it desk_out (a row of pixels) and desk_tone (the warmth).
#ifndef VIZ_DESK_H_INCLUDED
#define VIZ_DESK_H_INCLUDED
#include <stdbool.h>
#include <stdint.h>

#define DESK_W 480
#define DESK_H 320
#define DESK_THEMES 5

// A glyph: where its pixels start in the face's data, its size, where it sits from the pen and the line's top, and
// how far the pen moves. Pixels are 16 levels of cover, two to a byte, each row starting on a byte.
typedef struct { uint32_t off; uint8_t w, h; int8_t dx; uint8_t dy, adv; } desk_glyph_t;
typedef struct { const desk_glyph_t *g; const uint8_t *px; uint8_t first, n, height; } desk_font_t;
// A look's moving part: a patch of the picture and n more frames of it (frame k, 1 .. n, at px + (k - 1) * w * h),
// in the picture's own 256 colours.
typedef struct { int16_t x, y, w, h; uint8_t n; const uint8_t *px; } desk_patch_t;
typedef struct { const char *name; const uint8_t *bg; const uint16_t *pal; desk_font_t clock, big, small, fat; desk_patch_t mv; } desk_art_t;   // fat: the clock fattened, for outlines
extern const desk_art_t desk_art[DESK_THEMES];

void desk_init(void);
// A line from the Mac, with or without its '!'. False if it wasn't understood (nothing changes).
bool desk_line(const char *s, uint32_t now_ms);
void desk_set_theme(int t);
int desk_theme(void);
const char *desk_theme_name(void);
void desk_show(uint32_t now_ms);   // the whole page
void desk_tick(uint32_t now_ms);   // only what has changed since it was last drawn
bool desk_has_time(void);

// The box's side.
void desk_out(int x, int y, int w, const uint16_t *px);   // one row of pixels, as they go to the screen
uint16_t desk_tone(uint16_t c);                           // a colour through the warmth
// DESK_SCRATCH bytes, even-aligned, the page may use during desk_show and desk_tick (nothing is kept there after).
#define DESK_SCRATCH 2300
void *desk_scratch(void);

#endif
