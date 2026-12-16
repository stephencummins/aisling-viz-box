// AISLING visualiser, test 26: test 25, with the card reaching the Mac again.
// Test 28: test 26 with the FM-1's MIDI recorded to the card (rec.c): [ REC ] at the left of the status line, or
// key j. Core 1 stamps each message with when it came. (Test 27, a clock, was dropped.)
// Test 25's thirty steps a second off the landscape left the loop about 5 ms in every 33 for the Mac's reads of a
// lent card: about 100 KB a second, and macOS gave up mounting it (a read error after 21 s and 2 MB; its read-only
// check of the same card passed). While the card is lent the paint steps ten times a second, as up to test 24.
// Test 25 was: test 24, with the HDMI picture kept moving on every page of the touch screen.
// Test 24's big picture stopped when the touch screen left the landscape: the paint went on stepping, ten times a
// second, but the colours the HDMI lines are made from (land_prepare's) were only worked out for the landscape page.
// Now, in the HDMI build, they are worked out after every step on every page, and off the landscape the paint steps
// thirty times a second. Nothing of it is sent to the touch screen there, as before.
// Test 24 was: test 23 with the landscape out of the HDMI socket in place of the test picture
// (hdmi.c, hdmipic.c): 320 x 120 points made from the paint cells, a row at a time while the picture is sent. Key H
// changes its shape (the whole 640 x 480, or a 16:9 band).
// Test 23: test 22, and in one build of it (VIZ_HDMI) a test picture out of the board's
// mini-HDMI socket (hdmi.c, tmds.c): 640 x 480, colour bars in a white frame, with everything else running as it did.
// That build runs the chip at 252 MHz, past its rated 150. Key D steps how hard the pins drive the cable.
// Test 22: test 21 with the card page's words changed (Stephen: "TO THE MAC" confused): MOUNT ON
// MAC and UNMOUNT, and the lines that go with them (card.c, fwpage.c, one in main.c).
// Test 21: test 20, with the install's percentage counted from the write itself and a firmware
// that answers with the start of its product taken as that product (swap.c).
// Test 20: test 19, and the FM-1's port started again when it stops answering without leaving
// (its restart into its update loader, which test 19 never saw). Test 19: test 18, and firmware for the FM-1 put on it from the card.
//
// Test 19 (2026-11-18; Stephen: the card has 32 GB and the box has USB MIDI, so let the box hold the FM-1's
// firmwares and swap them). The FM-1 can't run a firmware from the box: its chip runs from its own 1 MiB of flash.
// What the box can do is what a computer does with fm1_install.py: answer Felucca's updater. So: packages (.fwsc)
// in the card's folder FM1; a page that lists them (fwpage.c), reached by a bar on the card's page or key z; and
// the one picked is put on the FM-1 over the USB host socket (swap.c, a port of fm1_install.py's protocol:
// GPL-3.0-only, as that is). While one is being put on, the box sends the FM-1 nothing else (no HELLO, WHERE,
// knob or program change), the page can't be left and the keys do nothing.
// Core 1 puts every short SysEx together (swap_collect) and, while an install listens, queues it to core 0
// (swap_q); core 0 hands core 1 one message at a time to send (swap_tx, sent 64 bytes of packets a transfer).
// Test 18's account, as it was written:
//
// AISLING visualiser, test 18: test 17, with every one of the box's own pages kept clear of the screen's right edge.
//
// Test 18 (2026-11-16; Stephen, with test 17 on the box in its Lego tray: "Move the rest of UI slightly to the left
// like you did with the bottom row"). Test 16 took the strip of pieces out from under the brick that covers the
// screen's last 16 pixels on the right; this does the same for the rest. One number, UI_W (ui.h, 464), is the width
// every page is laid out in: the status line, calibration, the effects, the pad, the FM-1's page and its knobs, a
// guest's page and its two strip lines, the card's page. Nothing is written and no button reaches past it, and a
// touch that begins past it is nobody's. The landscape is still the whole screen, and so is the flat colour of an
// effect's flash (its lettering is centred in UI_W).
// And the two-second hold for calibration is forgiving: it opens at the two-second mark with the finger still down
// (hold_due, below), and on the landscape a touch is a drag 20 pixels from where it began, not 10 (perf.h), so a
// held finger may roll and drift. Test 17's account, as it was written:
//
// AISLING visualiser, test 17: test 16, and a light look for the box's own pages.
//
// Test 17 (2026-11-16; Stephen, the day AISLING 1.4.1 gave the FM-1 its Screen: Dark or Light: "Can I also get the
// VOXBOX UI with a light option"). The box's own pages (the strip, the status line, the FM-1's page, the effects, the
// pad, the card's page, calibration) are dark as before, or light: the same colours turned over and made deeper, on
// white. One rule on every flat colour as it goes out: look.h. LOOK on the calibration page, or key h; "look" in
// SETTINGS.TXT. The landscape and its ground are the visualiser's and stay as they are. Test 16's account, as it was
// written:
//
// AISLING visualiser, test 16: test 15, with the strip of pieces moved in from the screen's right edge.
//
// Test 16 (2026-11-16; Stephen, of the Lego tray: TIR NA NOG "is partly covered if I add another piece of lego on
// that side", then "shift it to the left a bit"). The strip stops 16 pixels short of the edge and its cells are of
// uneven widths, so the long names still fit: strip.h. Nothing else is new. Test 15's account, as it was written:
//
// AISLING visualiser, test 15: test 14, with the picture turned half a turn.
//
// Test 15 (2026-11-15; Stephen, of the box standing with its cables behind it: "the screen would be upside down").
// Nothing here is new: the turn is in lcd.c (VIZ_FLIP, on in this build), the picture and the touch together.
// Test 14's account, as it was written:
//
// AISLING visualiser, test 14: test 12 (the microSD card) and test 13 (any firmware on the FM-1) together.
//
// Test 14 (2026-11-15; Stephen: "i want v 14"). Nothing new: test 12's card (the settings in SETTINGS.TXT, the card
// lent to the Mac as a drive; card.h) in the same build as test 13's guests (another firmware with the screen reader
// names itself, paints the landscape by pitch and shows its text; nothing of AISLING's is sent to anything but
// AISLING: may_send(); guest.h). The two don't meet: the card holds the box's own settings, whoever is plugged in.
// Their accounts, as each was written:
//
// AISLING visualiser, test 12: test 11, and a microSD card for the settings.
//
// Test 12 (2026-11-14; Stephen: "write the settings file code with the USB drive"). The warmth, the panel's VCOM, VRH
// and gamma, the screen's SPI speed, the palette, the ground and the pad's two knobs live in SETTINGS.TXT on a FAT
// card in the board's slot (sd.c, FatFs, settings.c). Whenever the box gets the card (start-up, LOOK AGAIN, back from
// the Mac) the file's values win; with no file it writes one; a change made on the box is written two seconds after
// it stops changing. The card's page (CARD on calibration, or key u) lends the card to the Mac over this same USB
// socket as a drive (msc.c), to read or edit the file; ejecting it there gives it back. card.h has the rest. With no
// card, the box is test 11's. Tests 8 to 11 are in the README. Test 7, below:
//
// AISLING visualiser, test 13: test 11, for any firmware on the FM-1.
//
// Test 13 (2026-11-15; Stephen: "It works with my firmware. But could it work with any other?"). The box asks the
// FM-1 who it is already (the screen reader's HELLO). AISLING: everything as test 11. Another firmware with the same
// reader (some 47 have it) names itself: the landscape paints from its notes, placed by pitch since its channels
// aren't AISLING's, and the second page shows what it says as text. One that doesn't answer: the landscape only.
// Nothing of AISLING's (the strip's program changes, the knobs', effects' and pad's CCs) is sent to anything but
// AISLING: may_send(), below, is the one gate. guest.h has the rest. Test 7's account, and those before it, below:
//
// AISLING visualiser, test 7: test 6, and the FM-1's knobs turned from the box.
//
// Test 7 (2026-11-10; Stephen: "I can have just the visualiser, or use the screen as an additional visual interface
// for the FM1"). On the FM-1's page, a finger dragged sideways across one of the four knobs turns that knob on the
// FM-1: the box sends AISLING 1.2's CC 16-19 (the four knobs of the page on the FM-1's screen), stepping through the
// knob's own values from the one it last said, so nothing jumps. What's being sent shows in orange with a bar until
// the FM-1 says it back; if it doesn't in 300 ms, the box asks for a WHERE and the page settles it (AISLING doesn't say
// every turn back); if that shows something else, or nothing has come in 1.5 seconds, the FM-1's own value comes back
// and THE FM-1 DIDN'T TAKE IT shows.
// Knobs it takes no CC for (Setup's) are dimmed. knobctl.h has the rest. Nothing else changes: the landscape is still
// the start and test 6's, and a tap or hold anywhere but on a knob is test 6's. Test 6, below:
//
// AISLING visualiser, test 6: test 5, plus the FM-1's screen on the box.
//
// Test 6 (2026-11-09; Stephen: "Could the display from the FM1 be put on the little screen"). The box already says
// HELLO to AISLING as a screen reader would (5 below); AISLING then says everything on its screen, and every change
// to it, as text. fm1scr.c reads that back into the FM-1's screen and draws it in y 0-271, as a second page: a tap on
// the landscape shows it, a tap on it goes back. A hold of 2 seconds on either brings up calibration (a tap did, in
// tests 4 and 5). The strip and the status row stay. What isn't said as it changes (how far to the next chord, a
// scale after a new mode) the box asks for: WHERE, the reader's "say it all again", only while the page is shown.
// The landscape is test 5's, unchanged. Test 5, below:
//
// AISLING visualiser, test 5: test 4, smoother.
//
// Test 4 drew about 5 frames a second: the paint's step (53 ms), then the changed tiles (139 ms), one after the
// other, all of it run from flash, whose cache core 1's USB host shares. Test 5 changes how fast, not what: every
// pixel it sends is the one test 4 would have sent (the host checks compare the two, bit for bit).
//   1. The step, the colours and the render run from RAM (hot.h).
//   2. The render does four pixels at a time through tables (land.c): 2.7 times as fast on the Mac, more here, where
//      the floating-point maths it replaces is slower.
//   3. The screen's DMA keeps going while the paint steps: the step and the prepare stop every row of paint to let
//      pump() start the next run of tiles and render the one after (land_set_yield). Before, the screen sat idle
//      through the step and the step waited for the screen.
//   4. The log's "frames:" line breaks a frame down: step, prepare, the rest of the tiles, waiting, rendering.
//   5. (Added after, 2026-11-09) The strip's piece follows the FM-1's, however it was chosen: this says HELLO to
//      AISLING as a screen reader would, and takes the piece from what it says (reader.h).
// Everything else is test 4's: gamma FALLING at start-up, warmth 2, the calibration screen, starting on the landscape.
//
// The landscape screen: the landscape in y 0-271, a status row in 272-283, the eight pieces in 284-319.
// A log goes to the Mac over the "USB" socket as a serial port (keys listed in log_snapshot); opening that port at
// 1200 baud reboots the board into its bootloader.
//
// Core 0: the paint, the screen, touch, the serial port (native USB, TinyUSB root port 0).
// Core 1: USB host on PIO-USB (root port 1; D+ GP28, D- GP29, as test 1 found), MIDI in and out, the clock's tempo.
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "pico/multicore.h"
#include "pico/bootrom.h"
#include "pico/util/queue.h"
#include "hardware/clocks.h"
#include "hardware/gpio.h"
#include "hardware/sync.h"
#include "hardware/structs/xip.h"   // (test 28) the flash cache's counters
#include "pio_usb.h"
#include "pio_usb_ll.h"   // (test 20) the root port's own state
#include "host/hcd.h"     // (test 20) hcd_event_device_remove
#include "tusb.h"
#include "lcd.h"
#include "rec.h"   // (test 28)
#include "desk.h"  // (test 31)
#include "hot.h"
#include "land.h"
#include "cal.h"
#include "guest.h"
#include "tone.h"
#include "reader.h"
#include "fm1scr.h"
#include "knobctl.h"
#include "perf.h"
#include "sd.h"
#include "msc.h"
#include "settings.h"
#include "card.h"
#include "swap.h"     // (test 19)
#include "fwpage.h"
#include "strip.h"
#include "profile.h"  // (test 29)
#include "gctl.h"
#ifdef VIZ_HDMI
#include "hdmi.h"   // (test 23, 24)
#endif

#define USB_DP 28 // test 1: D+ on GP28, D- on GP29

#define STATUS_Y 272
#define STRIP_Y  284
#define STRIP_H  (LCD_H - STRIP_Y)

static const struct { const char *name; uint8_t bpm; } PIECES[8] = {
    {"SKELLIG", 76}, {"BURREN", 84},  {"ARAN", 96},      {"CAROLAN", 88},
    {"BLASKET", 70}, {"SAMHAIN", 64}, {"CONNEMARA", 92}, {"TIR NA NOG", 80},
};

// ---------------------------------------------------------------- events, core 1 -> core 0

enum {
    EV_HOST_UP,   // b[0]: D+ pin
    EV_MOUNT,     // w[0] VID, w[1] PID, b[0] speed
    EV_NAME,      // text
    EV_MIDI_EP,   // b[0] IN endpoint, b[1] OUT endpoint (0 = none), w[0], w[1] their sizes
    EV_MIDI,      // b[0..3]: one USB-MIDI event packet (not clock or active sensing)
    EV_UMOUNT,
    EV_ERROR,     // text
    EV_PC_SENT,   // b[0] program, b[1] transfer result
    EV_PIECE,     // b[0]: the piece the FM-1's screen reader said it's on
    EV_WHO,       // (test 13) it answered the HELLO: text its name, b[0] 1 if that is AISLING
};

typedef struct {
    uint8_t type;
    uint8_t b[4];
    uint16_t w[2];
    char text[24];
} event_t;

static queue_t events;   // core 1 -> core 0
static queue_t to_fm1;   // programs to send, core 0 -> core 1
static volatile uint32_t n_dropped, n_clock;
static volatile uint32_t clock_last_us;  // when the last F8 came
static volatile float clock_iv;          // microseconds between F8s, smoothed
static volatile uint32_t clock_beats16;  // (test 28) the same x 16, over a run's last beats that span 3 s; 0 till then
static volatile uint8_t c1_mode;         // (test 28) core 1 between turns, 'q' for the next: 0 waits in RAM for the next
                                         // USB frame (the third build's), 1 pauses once a turn (the second's), 2 runs on
static const char *const C1_MODES[3] = {"waits in RAM for the next USB frame", "pauses once a turn (the second build's rest)",
                                        "runs on (as up to the first build)"};
static volatile uint32_t c1_turns, c1_wakes;   // (test 28) core 1's turns round its loop; its pauses come back

static void post(const event_t *e) {
    if (!queue_try_add(&events, e)) n_dropped++;
}

static void post_text(uint8_t type, const char *fmt, ...) {
    event_t e = {.type = type};
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(e.text, sizeof e.text, fmt, ap);
    va_end(ap);
    post(&e);
}

// ---------------------------------------------------------------- core 1: USB host

static uint8_t str_buf[128];
static uint8_t cfg_buf[1024];
static uint8_t midi_buf[64] __attribute__((aligned(4)));
static uint8_t out_buf[4] __attribute__((aligned(4)));
static uint8_t in_ep, out_ep, dev_addr;
static uint16_t in_mps;
static tusb_desc_endpoint_t in_desc, out_desc;
static volatile bool out_busy;

// (test 19) Firmware put on the FM-1 (swap.h). In: every SysEx short enough is put together here, and while an
// install listens each whole one goes to core 0. Out: core 0 fills swap_tx and then sets swap_tx_len (only when it
// is 0); core 1 sends it, a transfer of packets at a time, and sets it back to 0 when it has gone or failed.
typedef struct {
    uint8_t n;
    uint8_t b[SWAP_MSG_MAX];
} swap_msg_t;
static queue_t swap_q;
static swap_col_t swap_col;                  // core 1's
static volatile bool swap_listen;            // an install is running: its SysEx to core 0, and nothing else sent
static uint8_t swap_tx[SWAP_WIRE_MAX];
static volatile uint32_t swap_tx_len;
static uint32_t swap_tx_at;                  // core 1's: how far it has got
static uint8_t swap_out[64] __attribute__((aligned(4)));
static uint16_t out_mps_c1;
static volatile uint32_t n_swap_dropped, n_swap_failed;
// (test 20) A read that failed is started again 100 ms later; five in a row, or five of an install's sends, and the
// FM-1 is taken to have gone without the port seeing it go: the port is started again, and what is there is asked
// who it is from nothing. All core 1's.
static uint32_t read_failed_at, read_fails, swap_fail_run;
static volatile uint32_t n_read_again, n_port_again, n_port_unmet;
// (test 20) Something on the wires that TinyUSB never made a device of (the FM-1 coming back after a write, on the
// board 21 Nov: the port said "something there" and nothing mounted, for good). Three seconds of it and the port is
// started again, and again each three seconds until it is met.
static volatile bool dev_here;
static uint32_t unmet_since;

// The screen reader (reader.h): a HELLO every 2 seconds while the FM-1 is plugged in, its SysEx read here on core 1
// (a SAY is up to 80 packets: too many for the event queue), only the piece passed on.
#define HELLO_EVERY_US 2000000u
static reader_t rd;
static uint8_t hello_buf[12] __attribute__((aligned(4)));
static uint32_t hello_next_us;
static volatile uint32_t n_said, n_answered, n_hello_failed;
static volatile int8_t fw_amounts;   // (test 9) 1: the FM-1 said it is AISLING 1.4 or later
static volatile uint8_t who_c1;      // (test 13) what its last HELLO answer named: 0 none yet, 1 AISLING, 2 another

// (test 6) What the FM-1 says, every SAY, to core 0 for the FM-1 page; and the WHEREs core 0 asks for.
typedef struct {
    uint8_t flags;
    uint8_t who;   // (test 13) who_c1 as it was said: AISLING's goes to the FM-1's page, another's to the guest's
    uint16_t n;
    char text[READER_MAX - 5];
} said_t;
static queue_t said_q;
static volatile uint32_t n_said_dropped, n_where_sent, n_where_failed;
static volatile bool where_wanted;   // set by core 0, cleared here as the WHERE goes
static uint8_t where_buf[8] __attribute__((aligned(4)));
// (test 7) The knobs turned from the box: core 0 sets cc_val[i], then bumps cc_gen[i]; core 1 sends CC 16+i = the
// latest value whenever cc_gen[i] isn't the one it last sent. A run of steps can't queue up, and the last always goes.
// (test 8) After the four knobs, perf.h's slots: the 27 effects' CCs and PERFORM's four knobs' fixed ones.
#define CC_N (4 + PERF_NSLOT)
static volatile uint8_t cc_val[CC_N];
static volatile uint32_t cc_gen[CC_N];
static uint32_t cc_done[CC_N];   // core 1's
static int cc_number(int i) { return i < 4 ? KC_CC_FIRST + i : perf_slot_cc(i - 4); }
static uint8_t cc_buf[4] __attribute__((aligned(4)));
// (test 29) What the box sends another firmware, from its profile (profile.h): the same coalescing as the knobs', one
// slot each for gctl's sixteen (four knobs, the pad's two, ten effects) and one for the strip's pieces. Core 0 sets a
// slot's three bytes, then bumps its generation; core 1 sends the latest whenever the generation isn't the one sent.
#define GX_N (GS_N + 1)
#define GX_PIECE GS_N
static volatile uint8_t gx_msg[GX_N][3];
static volatile uint32_t gx_gen[GX_N];
static uint32_t gx_done[GX_N];   // core 1's
static uint8_t gx_buf[4] __attribute__((aligned(4)));
static volatile uint32_t n_gx_sent, n_gx_failed;
static volatile uint32_t n_cc_sent, n_cc_failed;

// The web's onClock: intervals under 200 ms count (so a stop and start doesn't), smoothed 0.92 / 0.08.
static void on_clock(void) {
    static uint32_t beat_at[17], run_n;   // (test 28) when each of the run's last 16 beats began; its F8s so far
    uint32_t now = time_us_32(), d = now - clock_last_us;
    if (clock_last_us && d < 200000) {
        clock_iv = clock_iv > 0 ? 0.92f * clock_iv + 0.08f * (float)d : (float)d;
        // (test 28) At each beat, the mean over the fewest last beats that span 3 s (or 16 beats): one beat's length
        // is a few ms out (the FM-1's own unevenness and the USB frame), enough to miss a whole BPM.
        if (++run_n % 24 == 0) {
            uint32_t b = run_n / 24, k = 1, span;
            beat_at[b % 17] = now;
            while ((span = now - beat_at[(b - k) % 17]) < 3000000u && k < b && k < 16) k++;
            clock_beats16 = span >= 3000000u || k == 16 ? (span << 4) / (24 * k) : 0;
        }
    } else {   // (test 28) a new run
        run_n = 0;
        beat_at[0] = now;
        clock_beats16 = 0;
    }
    clock_last_us = now;
}

// (test 28) A recording's tempo: the clock's over its last beats, or 0 if it has stopped or hasn't run 3 s yet.
// Not the demo's: the file has the FM-1's.
static int rec_bpm(void) {
    uint32_t last = clock_last_us;
    __dmb();
    uint32_t iv16 = clock_beats16;
    if (!last || time_us_32() - last > 700000 || !iv16) return 0;
    return (int)((40000000u + iv16 / 2) / iv16);   // 60e6 x 16 / 24 / iv16
}

static void midi_read(uint8_t daddr);

static void midi_done(tuh_xfer_t *x) {
    if (x->result != XFER_RESULT_SUCCESS) {
        if (!read_fails) post_text(EV_ERROR, "MIDI READ FAILED %d", (int)x->result);
        read_fails++;
        read_failed_at = time_us_32() | 1u;   // (test 20) not spun on: again in 100 ms, from core 1's loop
        return;
    }
    read_fails = 0;
    for (uint32_t i = 0; i + 4 <= x->actual_len; i += 4) {
        const uint8_t *p = &midi_buf[i];
        if (!(p[0] | p[1] | p[2] | p[3])) continue; // padding
        if ((p[0] & 0x0F) == 0x0F && p[1] == 0xF8) { n_clock++; on_clock(); continue; }
        if ((p[0] & 0x0F) == 0x0F && p[1] == 0xFE) continue;
        if ((p[0] & 0x0F) >= 4 && (p[0] & 0x0F) <= 7) {   // SysEx: for the reader, not the paint
            int whole = swap_collect(&swap_col, p);   // (test 19) and for an install, if one listens
            if (whole && swap_listen) {
                static swap_msg_t m;
                m.n = (uint8_t)whole;
                memcpy(m.b, swap_col.buf, (size_t)whole);
                if (!queue_try_add(&swap_q, &m)) n_swap_dropped++;
            }
            uint32_t ans = rd.answered;
            int piece = reader_packet(&rd, p);
            if (rd.answered != ans) {   // (test 9) its HELLO answer names its version: 1.4 or later takes amounts
                int f = perf_fw(rd.buf, rd.n);
                if (f >= 0) fw_amounts = (int8_t)f;
                // (test 13) and who it is: AISLING, or a guest by the name it gave
                event_t w = {.type = EV_WHO, .b = {f >= 0}};
                if (guest_hello_name(rd.buf, rd.n, w.text, sizeof w.text)) {
                    who_c1 = f >= 0 ? 1 : 2;
                    post(&w);
                }
            }
            if (piece >= 0 && who_c1 == 1) {   // (test 13) the pieces are AISLING's
                event_t e = {.type = EV_PIECE, .b = {(uint8_t)piece}};
                post(&e);
            }
            if (rd.said_new) {   // copied now: the next SysEx overwrites it
                static said_t sd;
                rd.said_new = false;
                sd.flags = rd.said_flags;
                sd.who = who_c1;
                sd.n = rd.said_n > sizeof sd.text ? (uint16_t)sizeof sd.text : rd.said_n;
                memcpy(sd.text, rd.buf + 5, sd.n);
                if (!queue_try_add(&said_q, &sd)) n_said_dropped++;
            }
            continue;
        }
        // (test 28) and when it came, for the recorder: core 0 may not look for a frame or more
        uint32_t at = to_ms_since_boot(get_absolute_time());
        event_t e = {.type = EV_MIDI, .b = {p[0], p[1], p[2], p[3]}, .w = {(uint16_t)at, (uint16_t)(at >> 16)}};
        post(&e);
    }
    n_said = rd.said;
    n_answered = rd.answered;
    midi_read(x->daddr);
}

static void midi_read(uint8_t daddr) {
    tuh_xfer_t x = {
        .daddr = daddr,
        .ep_addr = in_ep,
        .buflen = in_mps > sizeof midi_buf ? sizeof midi_buf : in_mps,
        .buffer = midi_buf,
        .complete_cb = midi_done,
        .user_data = 0,
    };
    if (!tuh_edpt_xfer(&x)) {
        if (!read_fails) post_text(EV_ERROR, "MIDI READ WOULDN'T START");
        read_fails++;
        read_failed_at = time_us_32() | 1u;
    }
}

static void out_done(tuh_xfer_t *x) {
    if (x->user_data == 1) {   // the reader's HELLO: a failure only counted (another goes in 2 seconds)
        if (x->result != XFER_RESULT_SUCCESS) n_hello_failed++;
    } else if (x->user_data == 2) {   // a WHERE: the same
        if (x->result != XFER_RESULT_SUCCESS) n_where_failed++;
        else n_where_sent++;
    } else if (x->user_data == 4) {   // (test 19) a piece of an install's message: the rest, or it is done
        if (x->result != XFER_RESULT_SUCCESS) {   // dropped: the FM-1 asks again in 5 seconds
            n_swap_failed++;
            swap_fail_run++;
            swap_tx_at = 0;
            swap_tx_len = 0;
        } else {
            swap_fail_run = 0;
            if (swap_tx_at >= swap_tx_len) {
                swap_tx_at = 0;
                swap_tx_len = 0;
            }
        }
    } else if (x->user_data == 3) {   // (test 7) a knob's CC: the same (the FM-1 not saying it back shows)
        if (x->result != XFER_RESULT_SUCCESS) n_cc_failed++;
        else n_cc_sent++;
    } else if (x->user_data == 5) {   // (test 29) to another firmware, from its profile: counted
        if (x->result != XFER_RESULT_SUCCESS) n_gx_failed++;
        else n_gx_sent++;
    } else {
        event_t e = {.type = EV_PC_SENT, .b = {out_buf[2], (uint8_t)x->result}};
        post(&e);
    }
    out_busy = false;
}

static void config_done(tuh_xfer_t *x) {
    if (x->result != XFER_RESULT_SUCCESS || x->actual_len < 9) {
        post_text(EV_ERROR, "CONFIG DESCRIPTOR FAILED");
        return;
    }
    uint32_t total = (uint32_t)cfg_buf[2] | ((uint32_t)cfg_buf[3] << 8);
    if (total > x->actual_len) total = x->actual_len;

    // MIDI Streaming (audio class, subclass 3): the first IN and the first OUT endpoint, bulk by the spec
    // (a few devices use interrupt).
    const uint8_t *p = cfg_buf, *end = cfg_buf + total;
    int cls = -1, sub = -1;
    uint8_t in = 0, out = 0;
    uint16_t out_mps = 0;
    while (p + 2 <= end && p[0] >= 2 && p + p[0] <= end) {
        if (p[1] == TUSB_DESC_INTERFACE && p[0] >= 9) {
            cls = p[5];
            sub = p[6];
        } else if (p[1] == TUSB_DESC_ENDPOINT && p[0] >= 7 && cls == TUSB_CLASS_AUDIO && sub == 3) {
            uint8_t addr = p[2], attr = p[3] & 0x03;
            if (attr == TUSB_XFER_BULK || attr == TUSB_XFER_INTERRUPT) {
                if ((addr & 0x80) && !in) {
                    memcpy(&in_desc, p, sizeof in_desc); // the 7 standard bytes; audio adds 2 more
                    in_desc.bLength = sizeof in_desc;
                    in = addr;
                    in_mps = (uint16_t)(p[4] | (p[5] << 8));
                } else if (!(addr & 0x80) && !out) {
                    memcpy(&out_desc, p, sizeof out_desc);
                    out_desc.bLength = sizeof out_desc;
                    out = addr;
                    out_mps = (uint16_t)(p[4] | (p[5] << 8));
                    out_mps_c1 = out_mps;   // (test 19)
                }
            }
        }
        p += p[0];
    }

    dev_addr = x->daddr;
    if (in && !tuh_edpt_open(x->daddr, &in_desc)) {
        post_text(EV_ERROR, "MIDI IN WOULDN'T OPEN");
        in = 0;
    }
    if (out && !tuh_edpt_open(x->daddr, &out_desc)) {
        post_text(EV_ERROR, "MIDI OUT WOULDN'T OPEN");
        out = 0;
    }
    in_ep = in;
    out_ep = out;
    hello_next_us = time_us_32();   // the reader's first HELLO straight away: the FM-1 answers with its whole screen
    event_t e = {.type = EV_MIDI_EP, .b = {in, out}, .w = {in_mps, out_mps}};
    post(&e);
    if (in_ep) midi_read(x->daddr);
}

static void name_done(tuh_xfer_t *x) {
    if (x->result == XFER_RESULT_SUCCESS && x->actual_len >= 2 && str_buf[1] == TUSB_DESC_STRING) {
        char name[24];
        uint32_t n = (str_buf[0] < x->actual_len ? str_buf[0] : x->actual_len);
        n = n >= 2 ? (n - 2) / 2 : 0;
        if (n > sizeof name - 1) n = sizeof name - 1;
        for (uint32_t i = 0; i < n; i++) {
            uint16_t c = (uint16_t)(str_buf[2 + 2 * i] | (str_buf[3 + 2 * i] << 8));
            name[i] = (c >= 32 && c < 127) ? (char)c : '?';
        }
        name[n] = 0;
        post_text(EV_NAME, "%s", name);
    } else {
        post_text(EV_NAME, "(NO NAME GIVEN)");
    }
    // One control transfer at a time: ask for the configuration only now.
    if (!tuh_descriptor_get_configuration(x->daddr, 0, cfg_buf, sizeof cfg_buf, config_done, 0))
        post_text(EV_ERROR, "CONFIG REQUEST WOULDN'T START");
}

void tuh_mount_cb(uint8_t daddr) {
    dev_here = true;
    uint16_t vid = 0, pid = 0;
    tuh_vid_pid_get(daddr, &vid, &pid);
    event_t e = {.type = EV_MOUNT, .w = {vid, pid}, .b = {(uint8_t)tuh_speed_get(daddr)}};
    post(&e);
    if (!tuh_descriptor_get_product_string(daddr, 0x0409, str_buf, sizeof str_buf, name_done, 0)) {
        tuh_xfer_t fake = {.daddr = daddr, .result = XFER_RESULT_FAILED};
        name_done(&fake);
    }
}

void tuh_umount_cb(uint8_t daddr) {
    (void)daddr;
    dev_here = false;
    in_ep = 0;
    out_ep = 0;
    out_busy = false;
    rd.in = false;
    rd.said_new = false;
    who_c1 = 0;
    where_wanted = false;
    swap_col.in = false;   // (test 19) and what was going to it is gone
    read_failed_at = read_fails = swap_fail_run = 0;   // (test 20)
    swap_tx_at = 0;
    swap_tx_len = 0;
    uint8_t prog;
    while (queue_try_remove(&to_fm1, &prog)) {}
    event_t e = {.type = EV_UMOUNT};
    post(&e);
}

// (test 7) The first knob with a CC still to send, or -1. With no FM-1 to send to, they're dropped as they come.
static int cc_due(void) {
    for (int i = 0; i < CC_N; i++) {
        uint32_t g = cc_gen[i];
        if (!out_ep) cc_done[i] = g;
        else if (g != cc_done[i]) return i;
    }
    return -1;
}

// (test 29) The same for another firmware's slots.
static int gx_due(void) {
    for (int i = 0; i < GX_N; i++) {
        uint32_t g = gx_gen[i];
        if (!out_ep) gx_done[i] = g;
        else if (g != gx_done[i]) return i;
    }
    return -1;
}

// (test 20) The FM-1 restarts into its update loader without the port seeing it leave (test 19, on the board: a read
// failed, every send after it failed, and a cable pulled and put back went unseen). The port is told it is empty:
// TinyUSB forgets the device, and Pico-PIO-USB's next frame finds what is on the wires as a new one.
static void port_again(bool unmet) {
    root_port_t *root = PIO_USB_ROOT_PORT(0);
    // The forgetting is queued before the port is emptied: test 20's first build did it after, the 1 ms frame found the
    // FM-1 and queued its arrival in between, and TinyUSB took the arrival and then the leaving: nothing mounted, the
    // port held, and a cable pulled went unseen (on the board, 21 Nov).
    uint32_t s = save_and_disable_interrupts();
    hcd_event_device_remove(1, true);
    root->connected = false;
    root->suspended = true;
    restore_interrupts(s);
    read_failed_at = read_fails = swap_fail_run = 0;
    unmet_since = 0;
    if (unmet) {
        if (!n_port_unmet++) post_text(EV_ERROR, "SOMETHING PLUGGED IN WASN'T MET: ITS PORT WAS STARTED AGAIN");
        return;
    }
    n_port_again++;
    post_text(EV_ERROR, "THE FM-1 STOPPED ANSWERING: ITS PORT WAS STARTED AGAIN");
}

// (test 28) Core 1's rest, the third build's. The second build's one pause a turn came straight back nearly every time
// (on the board, 28 Nov: 214,713 turns a second resting, 219,285 running on), so core 1 still went round its loop from
// flash all the time. Here, whatever wakes it, core 1 goes back to waiting without leaving RAM until the next USB frame
// has run: the frame's timer (Pico-PIO-USB's alarm_pool_create(2, 1), hardware alarm 2) sets its alarm for the frame
// after, and that is seen here as the alarm changing. The 1.1 ms limit is looked at only when something wakes it, as
// the frame's interrupt does every millisecond; nothing in this build stops that timer (pio_usb_host_stop isn't called).
#define C1_FRAME_ALARM 2
static void __noinline __not_in_flash_func(c1_wait)(void) {   // never put inline into core1_main, which is in flash
    uint32_t t0 = timer_hw->timerawl, a0 = timer_hw->alarm[C1_FRAME_ALARM];
    for (;;) {
        __wfe();
        c1_wakes++;
        if (timer_hw->alarm[C1_FRAME_ALARM] != a0 || timer_hw->timerawl - t0 >= 1100u || c1_mode != 0 || swap_tx_len ||
            swap_listen) return;
    }
}

static void core1_main(void) {
    pio_usb_configuration_t cfg = PIO_USB_DEFAULT_CONFIG;
    cfg.pin_dp = USB_DP;
    cfg.pinout = PIO_USB_PINOUT_DPDM; // D- = D+ + 1
    event_t e = {.type = EV_HOST_UP, .b = {USB_DP}};
    post(&e);

    tuh_configure(1, TUH_CFGID_RPI_PIO_USB_CONFIGURATION, &cfg);
    tuh_init(1);
    for (;;) {
        tuh_task();
        uint8_t prog;
        int cc_i;
        if (in_ep && (read_fails >= 5 || swap_fail_run >= 5)) {   // (test 20)
            port_again(false);
            continue;
        }
        if (!dev_here && PIO_USB_ROOT_PORT(0)->connected) {   // (test 20) there, and not met
            if (!unmet_since) unmet_since = time_us_32() | 1u;
            else if (time_us_32() - unmet_since >= 3000000u) {
                port_again(true);
                continue;
            }
        } else
            unmet_since = 0;
        if (in_ep && read_failed_at && time_us_32() - read_failed_at >= 100000u) {
            read_failed_at = 0;
            n_read_again++;
            midi_read(dev_addr);
        }
        if (out_ep && !out_busy && swap_tx_len) {
            // (test 19) An install's message, as much as one transfer takes (whole packets: 4 bytes each).
            uint32_t len = swap_tx_len, room = out_mps_c1 >= 4 && out_mps_c1 < sizeof swap_out ? out_mps_c1 & ~3u : sizeof swap_out;
            __dmb();   // the bytes core 0 wrote before the length
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = (uint16_t)swap_packets(swap_tx, len, &swap_tx_at, swap_out, room),
                .buffer = swap_out,
                .complete_cb = out_done,
                .user_data = 4,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                n_swap_failed++;
                swap_fail_run++;
                swap_tx_at = 0;
                swap_tx_len = 0;
            }
        } else if (swap_listen) {
            // (test 19) nothing else to the FM-1 while a firmware is put on it: its updater has the SysEx
        } else if (out_ep && !out_busy && queue_try_remove(&to_fm1, &prog)) {
            // Program change on channel 1: AISLING takes 0-7 on any channel, over USB or the jack.
            out_buf[0] = 0x0C;
            out_buf[1] = 0xC0;
            out_buf[2] = prog & 0x7F;
            out_buf[3] = 0;
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = 4,
                .buffer = out_buf,
                .complete_cb = out_done,
                .user_data = 0,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                post_text(EV_ERROR, "PROGRAM CHANGE WOULDN'T START");
            }
        } else if (!out_busy && (cc_i = cc_due()) >= 0) {
            // (test 7) A knob's control change on channel 1 (AISLING takes any): CC 16+i, the page's knob i.
            uint32_t g = cc_gen[cc_i];
            __dmb();   // the value core 0 wrote before this generation
            cc_buf[0] = 0x0B;
            cc_buf[1] = 0xB0;
            cc_buf[2] = (uint8_t)cc_number(cc_i);   // (test 8) or an effect's, or one of PERFORM's knobs'
            cc_buf[3] = cc_val[cc_i] & 0x7F;
            cc_done[cc_i] = g;
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = 4,
                .buffer = cc_buf,
                .complete_cb = out_done,
                .user_data = 3,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                n_cc_failed++;
            }
        } else if (!out_busy && (cc_i = gx_due()) >= 0) {
            // (test 29) a profile's program change or CC, on its channel (the status byte has it)
            uint32_t g = gx_gen[cc_i];
            __dmb();
            gx_buf[1] = gx_msg[cc_i][0];
            gx_buf[0] = gx_buf[1] >> 4;   // the cable 0 code index: the status's kind (0x0B CC, 0x0C program change)
            gx_buf[2] = gx_msg[cc_i][1] & 0x7F;
            gx_buf[3] = gx_msg[cc_i][2] & 0x7F;
            gx_done[cc_i] = g;
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = 4,
                .buffer = gx_buf,
                .complete_cb = out_done,
                .user_data = 5,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                n_gx_failed++;
            }
        } else if (out_ep && !out_busy && where_wanted) {
            where_wanted = false;
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = reader_where(where_buf),
                .buffer = where_buf,
                .complete_cb = out_done,
                .user_data = 2,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                n_where_failed++;
            }
        } else if (out_ep && !out_busy && (int32_t)(time_us_32() - hello_next_us) >= 0) {
            hello_next_us = time_us_32() + HELLO_EVERY_US;
            tuh_xfer_t x = {
                .daddr = dev_addr,
                .ep_addr = out_ep,
                .buflen = reader_hello(hello_buf),
                .buffer = hello_buf,
                .complete_cb = out_done,
                .user_data = 1,
            };
            out_busy = true;
            if (!tuh_edpt_xfer(&x)) {
                out_busy = false;
                n_hello_failed++;
            }
        }
        // (test 28) Then rest till the next USB frame (every millisecond, it does the transfers): running on, core 1
        // fetches from flash all the time, through the cache that the HDMI build's paint runs from, and the paint
        // steps at half speed (the guess this tries). Not while a firmware is put on.
        c1_turns++;
        if (!swap_tx_len && !swap_listen) {
            if (c1_mode == 0) c1_wait();
            else if (c1_mode == 1) __wfe(), c1_wakes++;
        }
    }
}

// ---------------------------------------------------------------- the Mac's side of USB: the address, taken at once
// The Mac gives the box its address (SET_ADDRESS) and asks its next question at that address a few milliseconds
// later. TinyUSB only takes the address up inside tud_task (dcd_edpt0_status_complete), and this loop can be 30 to
// 120 ms between two tud_task calls while it paints, so the box was still listening at address 0: the Mac logged
// "transaction error" and gave up, and test 7 never showed as a serial port. So the address is taken up here, in the
// USB interrupt, the moment the request's status stage is done (the only transfer a SET_ADDRESS has). tud_task
// writes the same value again later, which is harmless.
//
// -DVIZ_USB_DIAG (a diagnostic build): the status row shows what the box saw: bus resets, SETUPs, transfers done,
// mounts, the address it holds, and the longest time between two tud_task calls (since the row was drawn / ever).
#include "device/dcd.h"
#include "hardware/structs/usb.h"
#include "hardware/structs/usb_dpram.h"
static volatile int16_t addr_pending = -1;
#ifdef VIZ_USB_DIAG
static volatile uint32_t ud_reset, ud_setup, ud_xfer, ud_mount;
static uint32_t ud_last_us, ud_gap_now, ud_gap_max;
void tud_mount_cb(void) { ud_mount++; }
#endif
void tud_event_hook_cb(uint8_t rhport, uint32_t eventid, bool in_isr) {
    (void)rhport;
    (void)in_isr;
    if (eventid == DCD_EVENT_SETUP_RECEIVED) {
        const volatile uint8_t *sp = usb_dpram->setup_packet;   // bmRequestType, bRequest, wValue (low, high)
        addr_pending = (sp[0] == 0x00 && sp[1] == 0x05) ? (int16_t)(sp[2] & 0x7f) : -1;
    } else if (eventid == DCD_EVENT_XFER_COMPLETE) {
        if (addr_pending >= 0) usb_hw->dev_addr_ctrl = (uint32_t)addr_pending;
        addr_pending = -1;
    } else if (eventid == DCD_EVENT_BUS_RESET) {
        addr_pending = -1;
    }
#ifdef VIZ_USB_DIAG
    if (eventid == DCD_EVENT_BUS_RESET) ud_reset++;
    else if (eventid == DCD_EVENT_SETUP_RECEIVED) ud_setup++;
    else if (eventid == DCD_EVENT_XFER_COMPLETE) ud_xfer++;
#endif
}
#ifdef VIZ_USB_DIAG
static void usb_service(void) {
    uint32_t t = time_us_32();
    if (ud_last_us) {
        uint32_t gap = t - ud_last_us;
        if (gap > ud_gap_now) ud_gap_now = gap;
        if (gap > ud_gap_max) ud_gap_max = gap;
    }
    tud_task();
    ud_last_us = time_us_32() | 1u;
}
#else
#define usb_service tud_task
#endif

// ---------------------------------------------------------------- core 0: the log

static bool log_open, log_midi, log_touch;

static void log_str(const char *s) {
    if (!tud_cdc_connected()) return;
    tud_cdc_write_str(s);
    tud_cdc_write_str("\r\n");
}

void say(const char *fmt, ...) {
    char line[320];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    log_str(line);
}

// ---------------------------------------------------------------- core 0: state

static char fm1_name[24], fm1_error[24];
static uint16_t fm1_vid, fm1_pid;
static bool fm1_mounted, fm1_in, fm1_out;
static int last_sent = -1;      // the piece last sent (or the FM-1 said it changed to)
static int pressed_cell = -1;   // the strip cell under a finger now
static uint32_t note_ms;        // (test 31) the last note the FM-1 played, for the desk page
static bool note_ever;
static bool strip_dirty = true, status_due = true, force_redraw = true;
static uint32_t n_msgs, n_notes;

// (test 6) The FM-1's screen, as it said it (fm1scr.h): kept up to date on every page, drawn on the FM-1 page.
static fm1scr_t fm1;
static knobctl_t kc;                  // (test 7) the knobs turned from the box
static perf_t pf;                     // (test 8) the effects and the pad
static guest_t gu;                    // (test 13) who is plugged in, and a guest's page
static void who_changed(void);
// (test 13) Everything the box sends that is AISLING's (pieces, knobs, effects, the pad) goes through this.
static bool may_send(void) { return guest_may_send(&gu, fm1_out); }
// (test 29) Another firmware with a profile on the card: what the box may send it is the profile's, and nothing else.
static profile_t prof;                // the profile in use (prof_on), kept whatever happens to the card after
static prof_report_t prof_rep;
static bool prof_on;
static int prof_last = -1;            // the profile's piece last sent or heard (-1)
static gctl_t gc;                     // its controls page
static int prof_choices;              // silent profiles on the card, when one is in use (2 or more: a choice)
static bool gpage(void) { return prof_on && guest_page(&gu); }   // a guest, and its profile is in use
static bool may_send_guest(void) { return fm1_out && gpage(); }
static char sel_silent[16];           // the silent profile chosen (SETTINGS.TXT's silent_profile; "": the first)
static void prof_pick(const char *why);
static void prof_next(void);
static bool log_knob;                 // key n: each knob step sent, to the log
static bool log_said;                 // key a: every text the FM-1 says, to the log
static uint32_t said_last_ms, where_last_ms;
#define NAMES_WHERE_GAP_MS 1500u   // (test 30) a WHERE for the names, at most this often
static void want_where_now(void);

static int bpm_now(void);

// (test 28) The recorder (rec.h): REC at the left end of the status line, or key j. rec_note is what that end says
// for a few seconds after something happens.
#define REC_ZONE 108           // the status line's first pixels are REC's; the rest is MENU's
#define REC_NOTE_MS 4000u
static char rec_note[11];
static uint32_t rec_note_ms, rec_dropped_at;

static void rec_say(const char *note) {
    snprintf(rec_note, sizeof rec_note, "%s", note);
    rec_note_ms = to_ms_since_boot(get_absolute_time()) | 1u;
    status_due = true;
}

// Ends a recording and makes its file. why: for the log.
static void rec_end(const char *why) {
    if (!rec_on()) return;
    uint32_t notes = rec_notes(), lost = n_dropped - rec_dropped_at;
    int n = rec_stop(to_ms_since_boot(get_absolute_time()));
    if (n > 0) {
        char name[REC_NAME_MAX], note[11];
        rec_name(n, false, name);
        snprintf(note, sizeof note, "SAVED %04u", (unsigned)n % 10000u);
        rec_say(note);
        say("record: %s written, %lu notes (%s)", name, (unsigned long)notes, why);
        uint32_t after;
        int bpm = rec_tempo(&after);   // (test 28)
        if (bpm) say("record: tempo %d BPM, the clock's %lu ms after the first note", bpm, (unsigned long)after);
        else say("record: no MIDI clock during the take, so the file says 120 BPM");
    } else if (n == 0) {
        rec_say("NO NOTES");
        say("record: no note came, nothing kept (%s)", why);
    } else {
        rec_say("REC FAILED");
        say("record: FAILED (%s): %s", why, rec_error());
        card_check();
    }
    if (lost) say("record: %lu messages were dropped while it ran", (unsigned long)lost);
}

static void rec_failed(void) {
    card_check();
    rec_say("REC FAILED");
    say("record: FAILED: %s (what was written is made into a file when the box next gets the card)", rec_error());
}

static void rec_toggle(void) {
    if (rec_on()) {
        rec_end("STOP");
    } else if (card_state() != CARD_OK) {
        rec_say(card_state() == CARD_LENT ? "ON THE MAC" : "NO CARD");
        say("record: not started, %s", card_state_name(card_state()));
    } else if (fw_busy()) {
        say("record: not while a firmware is being put on");
    } else if (rec_start(to_ms_since_boot(get_absolute_time()))) {
        rec_dropped_at = n_dropped;
        rec_note_ms = 0;
        status_due = true;
        say("record: waiting for the first note");
    } else {
        rec_say("REC FAILED");
        say("record: couldn't start: %s", rec_error());
        card_check();
    }
}

static void handle(const event_t *e) {
    switch (e->type) {
    case EV_HOST_UP:
        say("USB host started: D+ GP%u, D- GP%u", e->b[0], e->b[0] + 1);
        break;
    case EV_MOUNT:
        fm1_mounted = true;
        fm1_vid = e->w[0];
        fm1_pid = e->w[1];
        fm1_error[0] = 0;
        say("device %04X:%04X, %s speed", e->w[0], e->w[1],
             e->b[0] == TUSB_SPEED_FULL ? "full" : e->b[0] == TUSB_SPEED_LOW ? "low" : "?");
        status_due = true;
        break;
    case EV_NAME:
        snprintf(fm1_name, sizeof fm1_name, "%s", e->text);
        say("name: %s", e->text);
        break;
    case EV_MIDI_EP:
        fm1_in = e->b[0] != 0;
        fm1_out = e->b[1] != 0;
        say("MIDI IN endpoint %02X (size %u), OUT endpoint %02X (size %u)", e->b[0], e->w[0], e->b[1], e->w[1]);
        if (!fm1_in) say("no MIDI IN endpoint: nothing will paint");
        if (!fm1_out) say("no MIDI OUT endpoint: the strip can't change the piece");
        guest_plugged(&gu, to_ms_since_boot(get_absolute_time()));   // (test 13) asking who it is
        fw_link(fm1_out, to_ms_since_boot(get_absolute_time()));     // (test 19)
        who_changed();
        status_due = true;
        break;
    case EV_MIDI: {
        n_msgs++;
        uint8_t st = e->b[1], kind = st & 0xF0, ch = st & 0x0F, d1 = e->b[2], d2 = e->b[3];
        if (!rec_midi((uint32_t)e->w[0] | (uint32_t)e->w[1] << 16, st, d1, d2, rec_bpm())) rec_failed();   // (test 28)
        // (test 13) AISLING's notes go to its channel's layer; another firmware's by pitch, and its held ones are
        // remembered so they can be let go if it never sends a note off (guest.h)
        bool own = gu.who == WHO_AISLING;
        uint8_t li = (uint8_t)guest_layer(&gu, ch, d1);
        uint32_t now = to_ms_since_boot(get_absolute_time());
        if (kind == 0x90) {
            land_note_on(li, d1, d2);
            if (!own) guest_note(&gu, d1, d2, now);
            if (d2) n_notes++;
            if (d2) note_ms = now, note_ever = true;   // (test 31) played: the desk gives way
        } else if (kind == 0x80) {
            land_note_off(li, d1);
            if (!own) guest_note(&gu, d1, 0, now);
        } else if (kind == 0xB0 && (d1 == 120 || d1 == 123)) {
            land_all_off(own ? ch : -1);
            guest_notes_clear(&gu);
        } else if (st == 0xFC) {
            land_all_off(-1);
            guest_notes_clear(&gu);
        } else if (own && kind == 0xC0 && d1 < 8 && d1 != last_sent) {
            last_sent = d1;
            strip_dirty = true;
        } else if (!own && gpage() && kind == 0xC0) {   // (test 29) the guest changed program: its piece, if it has one
            for (int i = 0; i < prof.n_piece; i++)
                if (prof.piece[i].kind == PP_PC && prof.piece[i].num == d1 && i != prof_last) {
                    prof_last = i;
                    strip_dirty = true;
                    break;
                }
        }
        // (test 30) the guest's own knob turned: its fader follows
        if (!own && gpage() && kind == 0xB0 && gctl_follow(&gc, ch, d1, d2) && log_knob)
            say("followed CC %u = %u on channel %u", d1, d2, ch + 1u);
        if (log_midi) say("midi %02X %02X %02X %02X", e->b[0], st, d1, d2);
        break;
    }
    case EV_UMOUNT:
        rec_end("the FM-1 was unplugged");   // (test 28)
        fm1_mounted = fm1_in = fm1_out = false;
        fw_link(false, to_ms_since_boot(get_absolute_time()));   // (test 19)
        fm1_name[0] = 0;
        land_all_off(-1);
        fm1scr_init(&fm1);   // the next FM-1 starts from nothing
        knobctl_reset(&kc, NULL);   // (test 7) and no knob turned on this one
        perf_gone(&pf);             // (test 8) nor an effect held, nor the pad's values known
        perf_forget_pad(&pf);
        fw_amounts = 0;             // (test 9) nor its version: the next one says its own
        guest_gone(&gu);            // (test 13) nor who it was
        who_changed();
        say("device unplugged");
        status_due = true;
        break;
    case EV_ERROR:
        snprintf(fm1_error, sizeof fm1_error, "%s", e->text);
        say("error: %s", e->text);
        status_due = true;
        break;
    case EV_WHO:   // (test 13)
        if (guest_named(&gu, e->text, e->b[0] != 0)) who_changed();
        break;
    case EV_PIECE:
        if (gu.who == WHO_AISLING && e->b[0] < 8 && e->b[0] != last_sent) {
            last_sent = e->b[0];
            strip_dirty = true;
            say("the FM-1 says it's on %s", PIECES[last_sent].name);
        }
        break;
    case EV_PC_SENT:
        if (e->b[1] == XFER_RESULT_SUCCESS) {
            last_sent = e->b[0];
            say("sent program change %u: %s", e->b[0], e->b[0] < 8 ? PIECES[e->b[0]].name : "?");
        } else {
            say("program change %u FAILED, result %u", e->b[0], e->b[1]);
            snprintf(fm1_error, sizeof fm1_error, "PROGRAM CHANGE FAILED");
            status_due = true;
        }
        strip_dirty = true;
        break;
    }
}

static void drain_said(void) {
    static said_t sd;
    while (queue_try_remove(&said_q, &sd)) {
        uint32_t now = to_ms_since_boot(get_absolute_time());
        said_last_ms = now;
        // (test 13) AISLING's words are its screen, read back into the FM-1's page; another's are shown as said
        if (sd.who == 1) fm1scr_say(&fm1, sd.text, sd.n, sd.flags, now);
        else if (sd.who == 2) {
            guest_say(&gu, sd.text, sd.n, sd.flags);
            if (gpage() && gctl_said(&gc, sd.text, sd.n)) {   // (test 30)
                if (log_knob) say("names or a value from the reader");
            } else if (gpage() && prof.names_from[0] && now - where_last_ms >= NAMES_WHERE_GAP_MS) {
                // (test 30) neither: another instrument (h1 says "COZY. TINE", not its knobs' names). A WHERE has it
                // say them. Its answer starts with the same kind of line, so not again for a moment.
                want_where_now();
                if (log_knob) say("asked for the names (the reader said: %.*s)", (int)sd.n, sd.text);
            }
        }
        if (log_said) say("said%s%s: %.*s", sd.flags & FM1_SAY_FLAG_NOW ? " (now)" : "",
                          sd.flags & FM1_SAY_FLAG_KEEP ? " (warning)" : "", (int)sd.n, sd.text);
    }
}

static void drain_events(void) {
    event_t e;
    while (queue_try_remove(&events, &e)) handle(&e);
    drain_said();
}

// ---------------------------------------------------------------- the three pages

// Three pages: the landscape (it starts there, as test 4), the FM-1's screen (test 6) and calibration. A tap above
// the strip goes from the landscape to the FM-1 page and back; a 2-second hold, to calibration, whose LAND button
// comes back. Keys l, o and c too.
enum { SCR_LAND, SCR_FM1, SCR_CAL, SCR_FX, SCR_XY, SCR_CARD, SCR_FW, SCR_DESK };   // (test 8) the effects and the pad; (12) the card; (31) the desk
static int screen = SCR_LAND;
static int want_screen = -1;    // a tap on the landscape: acted on between frames, not in the middle of one
#define HOLD_MS 2000u

static bool touching;
static int touch_reads, touch_btn = -1, touch_y;
static uint32_t touch_last_ms, touch_first_ms;

static void forget_runs(void);
static void want_where_now(void);
static void show_card(void);      // (test 12)
static void card_do(int what);

// (AISLING 1.3) The flash of an effect held on PERFORM (fm1scr.h), over the landscape or the FM-1's page: the one drawn
// now (-1 none). While it's up its page isn't drawn; when it ends the page is drawn again, whole.
static int pf_shown = -1;

static void show_land(void) {
    cal_press_show(-1);
    touch_btn = -1;
    touching = false;
    knobctl_release(&kc, &fm1, 0);   // (test 7) a knob's touch over, and its sends forgotten
    knobctl_reset(&kc, &fm1);
    screen = SCR_LAND;
    lcd_fill_rect(0, STATUS_Y, LCD_W, STRIP_Y - STATUS_Y, C_BLACK);
    force_redraw = strip_dirty = status_due = true;
    say("screen: the landscape (tap it for the FM-1's screen; hold 2 seconds for calibration)");
}

static void show_fm1(void) {
    forget_runs();   // the landscape's tiles still to send would land on this page
    cal_press_show(-1);
    touch_btn = -1;
    touching = false;
    knobctl_release(&kc, &fm1, 0);
    pressed_cell = -1;
    bool from_cal = screen == SCR_CAL || screen == SCR_CARD || screen == SCR_DESK;   // (test 12) the card's page has no status row either
    screen = SCR_FM1;
    fm1scr_redraw(&fm1);
    guest_redraw(&gu);   // (test 13) whichever of the two is shown
    if (from_cal) lcd_fill_rect(0, STATUS_Y, LCD_W, STRIP_Y - STATUS_Y, C_BLACK);
    strip_dirty = status_due = true;
    // the whole screen, fresh: from AISLING or a guest, which both have the reader; nothing is asked of a silent one
    if (gu.who == WHO_AISLING || gu.who == WHO_GUEST) want_where_now();
    if (guest_page(&gu))
        say("screen: what this firmware says (tap for the landscape; hold 2 seconds for calibration)");
    else
        say("screen: the FM-1's (drag a knob sideways to turn it; tap elsewhere for the landscape; hold 2 seconds for "
            "calibration)");
}

// (test 8) The effects and the pad: the strip and the status row stay, the paint goes on unseen.
static void show_perf(int which) {
    forget_runs();
    cal_press_show(-1);
    touch_btn = -1;
    touching = false;
    knobctl_release(&kc, &fm1, 0);
    knobctl_reset(&kc, &fm1);
    pressed_cell = -1;
    bool from_cal = screen == SCR_CAL || screen == SCR_CARD || screen == SCR_DESK;   // (test 12) the card's page has no status row either
    screen = which;
    pf_shown = -1;   // no flash on these pages: what's held is on the page itself
    if (which == SCR_FX && gpage()) gctl_redraw(&gc);   // (test 29) a guest's: its profile's controls
    else if (which == SCR_FX) perf_fx_redraw(&pf);
    else perf_xy_redraw(&pf);
    if (from_cal) lcd_fill_rect(0, STATUS_Y, LCD_W, STRIP_Y - STATUS_Y, C_BLACK);
    strip_dirty = status_due = true;
    if (which == SCR_FX && gpage()) {
        say("screen: %s's controls, from %s/%s (drag a fader up or down; tap an effect to switch it)",
            gu.name[0] ? gu.name : "this firmware", PROF_DIR, prof.file);
        if (prof.names_from[0] && gu.who == WHO_GUEST) want_where_now();   // (test 30) its knobs' names, now
    } else
        say(which == SCR_FX ? "screen: the effects (tap one to hold it, tap again to let it go)"
                        : "screen: the pad (a finger moves two of PERFORM's knobs; ACROSS and UP choose which)");
}

static void show_cal(void) {
    forget_runs();   // the landscape's tiles still to send would land on the calibration screen
    touching = false;
    knobctl_release(&kc, &fm1, 0);
    knobctl_reset(&kc, &fm1);
    pressed_cell = -1;
    screen = SCR_CAL;
    pf_shown = -1;   // calibration draws over a flash, and none is drawn on it
    cal_draw();
    say("screen: calibration");
}

// ---------------------------------------------------------------- (test 31) the desk page
// A clock, the weather and a few numbers that a program on the Mac sends down the cable as lines starting '!'
// (desk.h). It takes the whole screen, as calibration does. The box goes to it by itself once a Mac is feeding it
// and nothing has been played or touched for DESK_QUIET_MS, and leaves it for the landscape when notes arrive.
// A tap is the next look, and after the last look the landscape. Keys K (the page) and L (look).
#define DESK_QUIET_MS 90000u    // this long with no note and no touch: back to the desk
#define DESK_FED_MS   300000u   // a Mac that has said nothing for this long isn't feeding it
// (test 32) The order a tap goes round the looks: elite first (Stephen's word), then the others as desk.c has them.
#define DESK_FIRST (DESK_THEMES - 1)
#define DESK_LAST  (DESK_THEMES - 2)
#define DESK_TICK_MS  100u    // a step of what moves on it (desk.c)
static uint32_t desk_fed_ms, desk_tick_ms, desk_since_ms;
static bool desk_fed;
static bool demo;   // (its own place is further down)
static bool desk_held;          // put up by hand while notes were coming: it stays until they stop
static bool desk_touching;
static int desk_reads, desk_tx, desk_ty;
static uint32_t desk_touch_ms;
void desk_out(int x, int y, int w, const uint16_t *px) { lcd_blit(x, y, w, 1, px); }
uint16_t desk_tone(uint16_t c) { return tone_565(c); }
// The settings file's text buffer, which is only in use while that file (or a profile) is read or written.
_Static_assert(DESK_SCRATCH + 2 <= SETTINGS_MAX, "the desk page fits the buffer it borrows");
void *desk_scratch(void) { return (void *)(((uintptr_t)settings_text_buf() + 1) & ~(uintptr_t)1); }
static bool desk_alive(uint32_t now) { return desk_fed && now - desk_fed_ms < DESK_FED_MS; }
static bool playing(uint32_t now) { return note_ever && now - note_ms < DESK_QUIET_MS; }

static void show_desk(void) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    forget_runs();   // the landscape's tiles still to send would land on it
    cal_press_show(-1);
    touch_btn = -1;
    touching = desk_touching = false;
    knobctl_release(&kc, &fm1, 0);
    knobctl_reset(&kc, &fm1);
    pressed_cell = -1;
    screen = SCR_DESK;
    pf_shown = -1;
    desk_since_ms = now;
    desk_held = playing(now);
    desk_show(now);
    say("screen: the desk, in the %s look (tap for the next look; after the last one, the landscape)",
        desk_theme_name());
}
static void desk_next_look(void) {
    desk_set_theme(desk_theme() + 1);
    if (screen == SCR_DESK) desk_show(to_ms_since_boot(get_absolute_time()));
    say("desk look: %s", desk_theme_name());
}
// The desk's touch, in place of poll_touch: a tap, acted on when let go.
static void desk_poll(uint32_t now) {
    if (touch_down()) {
        int x, y;
        if (touch_screen(&x, &y)) {
            if (!desk_touching) desk_touching = true, desk_reads = 0;
            desk_reads++;
            desk_touch_ms = now;
            desk_tx = x, desk_ty = y;
            if (log_touch) say("touch x %d y %d (the desk)", x, y);
        }
    } else if (desk_touching && now - desk_touch_ms >= 60) {
        desk_touching = false;
        touch_last_ms = now;   // a touch, for the quiet that brings the desk back
        if (desk_reads < 2) return;
        // (test 32) A tap anywhere is the next look; a tap on the last one goes on to the landscape. (Until then a
        // tap on the clock went straight to the landscape, and Stephen, tapping there, never saw the other looks.)
        if (desk_theme() == DESK_LAST) want_screen = SCR_LAND;
        else desk_next_look();
    }
}
// Between the desk and the FM-1's pages by themselves.
static void desk_auto(uint32_t now) {
    if (fw_busy() || rec_on()) return;
    if (screen == SCR_DESK) {
        if (desk_held && !playing(now)) desk_held = false;
        if (!desk_held && note_ever && (int32_t)(note_ms - desk_since_ms) > 0 && want_screen < 0) {
            want_screen = SCR_LAND;
            say("desk: notes, so the landscape");
        }
    } else if ((screen == SCR_LAND || screen == SCR_FM1 || screen == SCR_FX || screen == SCR_XY) && desk_alive(now) &&
               !touching && !playing(now) && now - touch_last_ms >= DESK_QUIET_MS && want_screen < 0 && !demo) {
        desk_set_theme(DESK_FIRST);   // (test 32) by itself it always opens on the first look
        want_screen = SCR_DESK;
        say("desk: nothing played or touched for %u seconds, so the desk", (unsigned)(DESK_QUIET_MS / 1000));
    }
}
// A line from the Mac. The first one a box has had, with nothing yet played, brings the desk up at once.
static void desk_said(const char *line) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if (!desk_line(line, now)) {
        say("desk: a line it couldn't use: !%s", line);
        return;
    }
    bool first = !desk_fed;
    desk_fed = true;
    desk_fed_ms = now;
    if (first && !note_ever && screen == SCR_LAND && !touching && !demo && !fw_busy() && !rec_on()) want_screen = SCR_DESK;
}

// Everything on the current page drawn again (after a speed change, a panel reset, or key f).
static void redraw_all(void) {
    if (screen == SCR_DESK) {
        desk_show(to_ms_since_boot(get_absolute_time()));
        return;
    }
    if (screen == SCR_CAL) {
        cal_draw();
        return;
    }
    if (screen == SCR_CARD) {
        card_draw();
        return;
    }
    if (screen == SCR_FM1) fm1scr_redraw(&fm1), guest_redraw(&gu);
    else if (screen == SCR_FX && gpage()) gctl_redraw(&gc);   // (test 29)
    else if (screen == SCR_FX) perf_fx_redraw(&pf);
    else if (screen == SCR_XY) perf_xy_redraw(&pf);
    else force_redraw = true;
    pf_shown = -1;   // a flash still up is drawn again too
    lcd_fill_rect(0, STATUS_Y, LCD_W, STRIP_Y - STATUS_Y, C_BLACK);
    strip_dirty = status_due = true;
}

// (test 13) Who is plugged in has changed (plugged, named, silent, unplugged, key i). Notes held under the old
// reading are let go (a layer by channel and a layer by pitch are different keys); the strip and the second page
// are the new one's; and the effects and the pad, which are AISLING's, are left for the landscape.
static void who_changed(void) {
    static const char *const WHO[] = {"nothing plugged in", "asking who it is", "no answer: not AISLING, or one from "
        "before the screen reader (key i takes it for AISLING)", "AISLING", "another firmware"};
    land_all_off(-1);
    guest_notes_clear(&gu);
    strip_dirty = status_due = true;
    say("who: %s%s%s", WHO[gu.who], gu.name[0] ? ", " : "", gu.name);
    prof_pick("who it is changed");   // (test 29) before the pages: a profile gives a guest its controls page
    if (screen == SCR_FM1) {
        fm1scr_redraw(&fm1);
        guest_redraw(&gu);
    } else if ((screen == SCR_FX || screen == SCR_XY) && guest_page(&gu) &&
               !(screen == SCR_FX && gpage() && profile_has_page(&prof))) {
        want_screen = SCR_LAND;
    } else if (screen == SCR_FX && gpage()) {
        gctl_redraw(&gc);
    } else if (screen == SCR_FX) {
        perf_fx_redraw(&pf);
    }
}

// The flash put up, changed for the next effect's, or taken down.
static void flash_tick(uint32_t now) {
    int f = screen == SCR_CAL || screen == SCR_FX || screen == SCR_XY || screen == SCR_CARD || screen == SCR_DESK ? -1
            : fm1scr_flash(&fm1, now);
    if (f == pf_shown) return;
    if (f >= 0) {
        forget_runs();   // the landscape's tiles still to send would land on it
        fm1scr_draw_flash(f);
    } else if (screen == SCR_FM1) {
        fm1scr_redraw(&fm1);
    } else if (screen == SCR_LAND) {
        force_redraw = true;
    }
    pf_shown = f;
}

// After a panel setting has changed: what to draw again. A reset leaves the screen black.
static void panel_changed(bool reset) {
    if (screen == SCR_CAL) {
        if (reset) cal_draw();
        else cal_draw_info();
    } else if (reset) {
        redraw_all();
    }
}

// (test 17) The other look, and the page drawn again in it.
static void look_next(void) {
    lcd_look_set(lcd_look() == LOOK_LIGHT ? LOOK_DARK : LOOK_LIGHT);
    redraw_all();
    say("look %s", SET_LOOKS[lcd_look()]);
}

static void cal_button(int b, bool fine) {
    if (b == CAL_LAND) show_land();
    else if (b == CAL_CARD) show_card();   // (test 12)
    else if (b == CAL_LOOK) look_next();   // (test 17)
    else panel_changed(cal_do(b, fine));
}

// ---------------------------------------------------------------- touch

// A press counts on release (no touch for 60 ms), if it was read at least twice (a single reading can be a glitch).
// It acts where it was last read: on the calibration screen, the button under it; on the landscape or the FM-1's
// screen, the piece in the strip, or above the strip, the other of those two pages (held 2 seconds: calibration).

// (test 29) A profile's piece: its program change or CC to the guest, on the profile's channel.
static void gx_post(int slot, uint8_t status, uint8_t d1, uint8_t d2) {
    gx_msg[slot][0] = status;
    gx_msg[slot][1] = d1;
    gx_msg[slot][2] = d2;
    __dmb();   // the bytes before their generation, for core 1
    gx_gen[slot] = gx_gen[slot] + 1;
}

static void send_prof_piece(int i) {
    const prof_piece_t *pp = i < PROF_PIECES ? &prof.piece[i] : NULL;
    if (!pp || pp->kind == PP_NONE) return;
    if (!fm1_out) {
        say("touched %s, but no FM-1 to send it to", pp->label);
        snprintf(fm1_error, sizeof fm1_error, "NO FM-1 TO SEND TO");
        status_due = true;
        return;
    }
    uint8_t ch = prof.channel & 15;
    if (pp->kind == PP_PC) gx_post(GX_PIECE, 0xC0 | ch, pp->num, 0);
    else gx_post(GX_PIECE, 0xB0 | ch, pp->num, pp->val);
    prof_last = i;
    strip_dirty = true;
    say("sending %s: %s %u%s on channel %u", pp->label, pp->kind == PP_PC ? "program change" : "CC", pp->num,
        pp->kind == PP_CC ? (pp->val >= 64 ? " (high)" : " (low)") : "", ch + 1u);
}

// (test 29) gctl's sends to core 1, as perf_send's.
static void gctl_send(void) {
    uint32_t due = gc.due;
    gc.due = 0;
    if (!due || !may_send_guest()) return;
    uint8_t ch = prof.channel & 15;
    for (int s = 0; s < GS_N; s++) {
        uint8_t cc;
        if (!(due >> s & 1u) || !gctl_slot(&gc, s, &cc)) continue;
        gx_post(s, 0xB0 | ch, cc, gc.out[s]);
        if (log_knob) {
            const prof_ctl_t *c = s < GS_PAD ? &prof.knob[s] : s < GS_FX ? &prof.pad[s - GS_PAD] : &prof.fx[s - GS_FX];
            say("%s %s, CC %u = %u", s < GS_PAD ? "knob" : s < GS_FX ? "pad" : "effect", c->label, cc, gc.out[s]);
        }
    }
    status_due = true;
}

static void send_piece(int i) {
    if (gpage()) {   // (test 29) a guest with a profile: the profile's piece
        send_prof_piece(i);
        return;
    }
    if (fm1_out && !may_send()) {   // (test 13) a program change would be another firmware's own
        say("touched %s, but this isn't AISLING: nothing sent", PIECES[i].name);
        return;
    }
    if (!fm1_out) {
        say("touched %s, but no FM-1 to send it to", PIECES[i].name);
        snprintf(fm1_error, sizeof fm1_error, "NO FM-1 TO SEND TO");
        status_due = true;
        return;
    }
    uint8_t p = (uint8_t)i;
    if (queue_try_add(&to_fm1, &p)) say("sending program change %d: %s", i, PIECES[i].name);
}

// (test 7) knobctl's steps to core 1 (bit i: knob i has a new CC), and to the log (key n).
static void knob_send(unsigned mask) {
    if (!may_send()) return;   // (test 13) the knobs' CCs are AISLING's
    for (int i = 0; i < 4; i++) {
        if (!(mask >> i & 1u)) continue;
        cc_val[i] = kc.cc[i];
        __dmb();   // the value before its generation, for core 1
        cc_gen[i] = cc_gen[i] + 1;
        if (log_knob) {
            int l = kc.w[i].list;
            const char *a = knobctl_text(l, kc.from[i]), *b = knobctl_text(l, kc.to[i]);
            say("knob %s %s -> %s, CC %d = %u", fm1scr_label(fm1.view, i), a ? a : "?", b ? b : "?",
                KC_CC_FIRST + i, kc.cc[i]);
        }
    }
}

// (test 8) perf's CCs to core 1, the same way.
static void perf_send(void) {
    uint32_t due = pf.due;
    pf.due = 0;
    if (!due || !may_send()) return;   // (test 13) the effects' and the pad's CCs are AISLING's
    for (int s = 0; s < PERF_NSLOT; s++) {
        if (!(due >> s & 1u)) continue;
        cc_val[4 + s] = pf.out[s];
        __dmb();
        cc_gen[4 + s] = cc_gen[4 + s] + 1;
        if (log_knob) {
            if (s < PFLASH_N) say("effect %s %s, CC %d = %u", PFLASH[s].name, pf.out[s] ? "held" : "let go", perf_slot_cc(s), pf.out[s]);
            else say("pad %s %s, CC %d = %u", perf_pad_name(s - PFLASH_N), perf_pad_text(&pf, s - PFLASH_N), perf_slot_cc(s), pf.out[s]);
        }
    }
    status_due = true;
}
static bool land_touching;   // (test 10) this touch began on the landscape, above the status row
static bool touch_off;       // (test 18) this touch is nobody's: nothing is done with it, or with its lift

// (test 18) A touch that begins under the brick (ui.h) is nobody's, on every page but the landscape's picture,
// which is the whole screen's width. (A touch that begins left of it and wanders there finds no button: each
// page's own lookup says so.)
static bool touch_begins_off(int x, int y) {
    return ui_off(x) && !(screen == SCR_LAND && y < STATUS_Y);
}

static bool perf_touching;   // this touch began on the effects' or the pad's page, above the status row

// (test 18) The hold for calibration, made forgiving. It used to be judged when the finger came up: two seconds or
// more between the first reading and the last, and the lift had to be a clean one. Now calibration opens at the
// two-second mark with the finger still down, and that touch is spent: nothing more is done with it, and nothing
// with its lift, until the finger has been up 60 ms (so it can't press a button of the page that has just come up).
// What can be held is what could be before: the landscape (not once the touch is a drag: perf.h's LAND_TRAVEL_PX)
// and the FM-1's page or a guest's (not a knob's touch, not the strip).
static bool touch_spent;
// (test 20; Stephen: "add an easier way to get to the calibration page") A tap on the status line, which says MENU at
// its right end, opens calibration from any page that has the line. The touch is the line's from 8 pixels above it
// (the line is 12 high), and nothing else's.
#define MENU_Y (STATUS_Y - 8)
static bool menu_touch;
static bool rec_touch;   // (test 28) a status-line touch that began at its REC end
static uint32_t touch_spent_ms;   // its last reading
static bool hold_due(uint32_t now) {
    if (now - touch_first_ms < HOLD_MS || touch_y >= STATUS_Y || pressed_cell >= 0 || menu_touch) return false;
    if (screen == SCR_LAND) return land_touching && !(gpage() ? gc.l_drag : pf.l_drag);
    if (screen != SCR_FM1 || land_touching || perf_touching) return false;
    return guest_page(&gu) || !(kc.in_row && !(kc.locked_press && !kc.moved));   // as knobctl_release says a knob's
}

static void poll_touch(void) {
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if (touch_down()) {
        int x, y;
        if (touch_screen(&x, &y)) {
            if (touch_spent) {   // (test 18) the finger that held for calibration, still down
                touch_spent_ms = now;
                return;
            }
            if (!touching) { touching = true; touch_reads = 0; touch_first_ms = now; touch_off = touch_begins_off(x, y); }
            touch_reads++;
            touch_last_ms = now;
            if (touch_off) {
                if (log_touch) say("touch x %d y %d (nobody's)", x, y);
                return;
            }
            touch_y = y;
            if (touch_reads == 1) {
                menu_touch = y >= MENU_Y && y < STRIP_Y &&
                             (screen == SCR_LAND || screen == SCR_FM1 || screen == SCR_FX || screen == SCR_XY);
                rec_touch = menu_touch && x < REC_ZONE;   // (test 28)
            }
            // (test 20; Stephen: "would prefer if the UI was quicker in the response to taps". Timed on the board: his
            // finger is down 200 to 500 ms, and everything waited for it to come up and 60 ms more.) MENU and
            // calibration's buttons are acted on at the second reading of the press, a few ms in, and the touch is
            // spent, as the hold's is. What a touch may yet turn into (a drag, a hold, a knob) still waits for the lift.
            if (menu_touch) {
                if (touch_reads == 1) perf_touching = land_touching = false;
                if (log_touch) say("touch x %d y %d (the status line: MENU)", x, y);
                if (touch_reads == 2) {
                    menu_touch = touching = false;
                    touch_spent = true;
                    touch_spent_ms = now;
                    if (rec_touch) rec_toggle();   // (test 28)
                    else want_screen = SCR_CAL;
                    return;
                }
            } else if (screen == SCR_CAL) {
                int b = cal_button_at(x, y);
                if (b != touch_btn) { touch_btn = b; cal_press_show(b); }
                if (log_touch) say("touch x %d y %d button %d", x, y, b);
                if (touch_reads == 2 && b >= 0) {
                    touching = false;
                    touch_spent = true;
                    touch_spent_ms = now;
                    touch_btn = -1;
                    cal_press_show(-1);
                    cal_button(b, false);
                    return;
                }
            } else if (screen == SCR_CARD) {   // (test 12) as calibration: a button, acted on when let go
                int b = card_button_at(x, y);
                if (b != touch_btn) { touch_btn = b; card_press_show(b); }
                if (log_touch) say("touch x %d y %d card button %d", x, y, b);
            } else if ((screen == SCR_FX || screen == SCR_XY) && (touch_reads == 1 ? y < STATUS_Y : perf_touching)) {
                perf_touching = true;   // (test 8) the page's touch, wherever it goes
                if (screen == SCR_FX && gpage()) gctl_touch(&gc, x, y, touch_reads == 1, may_send_guest()), gctl_send();
                else if (screen == SCR_FX) perf_fx_touch(&pf, x, y, touch_reads == 1, may_send());
                else perf_xy_touch(&pf, x, y, touch_reads == 1, may_send());
                perf_send();
                if (log_touch) say("touch x %d y %d (%s)", x, y, screen == SCR_FX ? "effects" : "pad");
            } else if (screen == SCR_LAND && (touch_reads == 1 ? y < STATUS_Y : land_touching)) {
                // (test 10) the picture is the pad once the finger travels; until then a tap or a hold, as before
                land_touching = true;
                perf_touching = false;
                bool drag;
                if (gpage()) {   // (test 29) a guest's pad is its profile's
                    gctl_land_touch(&gc, x, y, touch_reads == 1, may_send_guest());
                    drag = gc.l_drag;
                    if (drag) gctl_send();
                } else {
                    perf_land_touch(&pf, x, y, touch_reads == 1, may_send());
                    drag = pf.l_drag;
                    if (drag) perf_send(), status_due = true;
                }
                // (test 20; Stephen: "shouldn't the touch on the land page react? swirls and blooms") the second
                // reading drops the paint (one wild reading doesn't), and the rest stir it
                if (touch_reads >= 2) land_touch(x, y, touch_reads == 2);
                if (log_touch) say("touch x %d y %d (%s)", x, y, drag ? "landscape, dragging" : "landscape");
            } else {
                if (touch_reads == 1) perf_touching = land_touching = false;
                // (test 7) on the FM-1's page, a touch that started on a knob is the knob's, wherever it goes
                bool fm1_page = screen == SCR_FM1 && !guest_page(&gu);   // (test 13) a guest's page has no knobs
                if (fm1_page) knob_send(knobctl_touch(&kc, &fm1, x, y, touch_reads == 1, now));
                bool knob = fm1_page && kc.in_row;
                // nor its strip pieces, unless (test 29) its profile names some
                int cell = y >= STRIP_Y && !knob && (!guest_page(&gu) || gpage()) ? strip_cell(x) : -1;
                if (cell >= 0 && gpage() && (cell >= PROF_PIECES || prof.piece[cell].kind == PP_NONE)) cell = -1;
                if (cell != pressed_cell) { pressed_cell = cell; strip_dirty = true; }
                if (log_touch) say("touch x %d y %d cell %d", x, y, cell);
            }
            if (hold_due(now)) {   // (test 18) two seconds down: calibration now, and the touch is over
                perf_land_release(&pf, false, may_send());
                gctl_land_release(&gc, false);   // (test 29)
                land_touching = touching = false;
                touch_spent = true;
                touch_spent_ms = now;
                want_screen = SCR_CAL;
                if (log_touch) say("held %u ms: calibration", (unsigned)(now - touch_first_ms));
            }
        }
        return;
    }
    if (touch_spent) {   // (test 18) up 60 ms: the next touch is a new one
        if (now - touch_spent_ms >= 60) touch_spent = false;
        return;
    }
    if (touching && now - touch_last_ms >= 45) {   // (test 20) was 60; the readings come at most 33 ms apart
        touching = false;
        if (touch_off) { touch_off = false; return; }
        bool ok = touch_reads >= 2;
        if (menu_touch) {   // (test 20) let go near where it began: calibration
            menu_touch = false;
            if (ok && touch_y >= MENU_Y - 12 && touch_y < STRIP_Y + 12) {
                if (rec_touch) rec_toggle();   // (test 28)
                else want_screen = SCR_CAL;
            }
        } else if (screen == SCR_CAL) {
            int b = touch_btn;
            touch_btn = -1;
            cal_press_show(-1);
            if (ok && b >= 0) cal_button(b, false);
        } else if (screen == SCR_CARD) {
            int b = touch_btn;
            touch_btn = -1;
            card_press_show(-1);
            if (ok && b >= 0) card_do(card_press(b));
        } else if (perf_touching) {
            perf_touching = false;
            int go = screen == SCR_FX && gpage() ? (gctl_release(&gc, ok, may_send_guest()) == GC_GO_LAND ? PERF_GO_LAND : PERF_STAY)
                     : screen == SCR_FX         ? perf_fx_release(&pf, ok)
                     : screen == SCR_XY         ? perf_xy_release(&pf, ok, may_send())
                                                : PERF_STAY;
            gctl_send();   // (test 29)
            perf_send();
            if (go == PERF_GO_FX) want_screen = SCR_FX;
            else if (go == PERF_GO_PAD) want_screen = SCR_XY;
            else if (go == PERF_GO_LAND) want_screen = SCR_LAND;
        } else if (land_touching && (gpage() ? gctl_land_release(&gc, ok) : perf_land_release(&pf, ok, may_send()))) {
            land_touching = false;   // (test 10) a drag: no page change ((test 29) a guest's, its profile's pad)
            perf_send();
            status_due = true;
        } else {
            land_touching = false;
            int cell = pressed_cell;
            pressed_cell = -1;
            strip_dirty = true;
            bool knob = screen == SCR_FM1 && !guest_page(&gu) && knobctl_release(&kc, &fm1, now);   // (test 7) not a tap or a hold
            if (ok && cell >= 0) send_piece(cell);
            else if (ok && screen == SCR_FM1 && gu.who == WHO_SILENT && prof_choices >= 2 && touch_y < GUEST_HEAD_H &&
                     touch_last_ms - touch_first_ms < HOLD_MS)
                prof_next();   // (test 29) a tap on a silent firmware's name: the next silent profile
            else if (ok && !knob && touch_y < STATUS_Y && (screen == SCR_LAND || screen == SCR_FM1))
                want_screen = touch_last_ms - touch_first_ms >= HOLD_MS ? SCR_CAL
                              : screen == SCR_LAND                     ? SCR_FM1
                              : gpage() && profile_has_page(&prof)     ? SCR_FX     // (test 29) its profile's controls
                              : guest_page(&gu)                        ? SCR_LAND   // (test 13) no effects for a guest
                                                                       : SCR_FX;   // (test 8) then the effects
        }
    }
}

// (test 29) The profile for who is plugged in now: looked for on the card when it's a guest (or a silent one), and
// dropped when it isn't. What it was is kept while the card is away (lent to the Mac, or out).
static void prof_pick(const char *why) {
    bool want = gu.who == WHO_GUEST || gu.who == WHO_SILENT;
    bool was = prof_on;
    char old[sizeof prof.file];
    snprintf(old, sizeof old, "%s", prof.file);
    if (!want) {
        prof_on = false;
    } else if (card_state() == CARD_OK) {
        prof_scan_t sc;
        bool silent = gu.who == WHO_SILENT;
        int k = profile_find(gu.name, silent, silent ? sel_silent : NULL, false, &prof, &prof_rep, &sc);
        int seen = sc.seen, unusable = sc.unusable;
        prof_choices = silent && k > 0 ? sc.matches : 0;
        if (k < 0) {
            say("profiles (%s): the card's %s folder couldn't be read: %s", why, PROF_DIR, profile_error());
            prof_on = false;
        } else if (k == 0) {
            prof_on = false;
            if (!seen) say("profiles (%s): %s", why, profile_error()[0] && strcmp(profile_error(), "none") ? profile_error() : "none on the card");
            else say("profiles (%s): none of %d for %s%s", why, seen, gu.name[0] ? gu.name : "a silent firmware",
                     unusable ? " (some with no match line)" : "");
        } else {
            prof_on = true;
            char d[180];   // (test 30) longer, with what's following, the names and the theme
            profile_describe(&prof, d, sizeof d);
            say("profile (%s): %s/%s (%s) for %s: %s", why, PROF_DIR, prof.file, profile_name(&prof),
                gu.name[0] ? gu.name : "a silent firmware", d);
            if (prof_choices >= 2) say("  %d silent profiles on the card: a tap on the name tries the next", prof_choices);
            if (prof_rep.bad || prof_rep.unknown)
                say("  %d lines not used; the first, line %d: %s", prof_rep.bad + prof_rep.unknown, prof_rep.first_line, prof_rep.first);
            if (prof_rep.cut) say("  cut: the file is longer than %d bytes", PROF_MAX);
        }
    } else if (!was) {
        say("profiles (%s): no card to look on", why);
    }
    if (!prof_on) prof.file[0] = 0, prof_choices = 0;
    guest_set_layers(&gu, prof_on ? prof.layer : NULL);
    guest_set_profile(&gu, prof_on ? profile_name(&prof) : NULL, prof_choices);
    if (prof_on != was || strcmp(old, prof.file)) {   // a new profile (or none): nothing on, nothing sent yet
        gctl_init(&gc, prof_on ? &prof : NULL);
        prof_last = -1;
        land_all_off(-1);
        guest_notes_clear(&gu);
        strip_dirty = status_due = true;
        if (screen == SCR_FX && guest_page(&gu)) want_screen = gpage() && profile_has_page(&prof) ? SCR_FX : SCR_LAND;
    }
}

// (test 29) A silent firmware's next profile: the one after this in the folder (round to the first), remembered in
// SETTINGS.TXT (settings_tick writes it, as any setting changed on the box).
static void prof_next(void) {
    if (gu.who != WHO_SILENT || card_state() != CARD_OK) return;
    char was[sizeof prof.file];
    snprintf(was, sizeof was, "%s", prof.file);
    prof_scan_t sc;
    // Found into prof itself (no RAM for a second profile_t in the HDMI build): only its file name is kept from
    // here, and prof_pick reads it again, seeing the file it was (put back) to know it has changed.
    int k = profile_find("", true, was, true, &prof, &prof_rep, &sc);
    if (k > 0) snprintf(sel_silent, sizeof sel_silent, "%s", prof.file);
    else say("profiles (next): %s", k < 0 ? profile_error() : "none now");
    snprintf(prof.file, sizeof prof.file, "%s", was);
    prof_pick(k > 0 ? "a tap on the name" : "the next was asked for");
}

static void draw_strip(void) {
    char ga[80], gb[80];
    if (gpage() && prof.n_piece) {   // (test 29) a guest's pieces, from its profile, in the same eight cells
        for (int i = 0; i < STRIP_N; i++) {
            int x = strip_x(i), cw = STRIP_CW[i];
            const prof_piece_t *pp = i < PROF_PIECES ? &prof.piece[i] : NULL;
            bool here = pp && pp->kind != PP_NONE, pressed = i == pressed_cell, sent = i == prof_last;
            uint16_t bg = !here ? C_BLACK : pressed ? C_GREY : sent ? C_ORANGE : (i & 1) ? RGB(40, 34, 46) : RGB(26, 22, 30);
            uint16_t fg = sent && !pressed ? C_BLACK : C_VELLUM;
            uint16_t fg2 = sent && !pressed ? C_BLACK : RGB(150, 140, 125);
            lcd_fill_rect(x, STRIP_Y, cw, STRIP_H, bg);
            if (!here) continue;
            char name[12], what[12];
            snprintf(name, sizeof name, "%.*s", (cw - 2) / 6, pp->label);   // as many letters as the cell holds
            if (pp->kind == PP_PC) snprintf(what, sizeof what, "PC %u", pp->num);
            else snprintf(what, sizeof what, "CC%u %u", pp->num, pp->val);
            what[(cw - 2) / 6] = 0;
            lcd_text(x + (cw - (int)strlen(name) * 6 + 1) / 2, STRIP_Y + 8, name, 1, fg, bg);
            lcd_text(x + (cw - (int)strlen(what) * 6 + 1) / 2, STRIP_Y + 21, what, 1, fg2, bg);
        }
        lcd_fill_rect(STRIP_W, STRIP_Y, LCD_W - STRIP_W, STRIP_H, C_BLACK);
        return;
    }
    if (guest_strip(&gu, ga, gb)) {   // (test 13) not AISLING: the pieces aren't its, so what the box does instead
        uint16_t bg = RGB(26, 22, 30);
        ga[UI_W / 6] = gb[UI_W / 6] = 0;   // (test 18) 77 letters are the usable width; a longer line is cut
        lcd_fill_rect(0, STRIP_Y, UI_W, STRIP_H, bg);
        lcd_text((UI_W - (int)strlen(ga) * 6) / 2, STRIP_Y + 8, ga, 1, C_ORANGE, bg);
        lcd_text((UI_W - (int)strlen(gb) * 6) / 2, STRIP_Y + 21, gb, 1, RGB(150, 140, 125), bg);
        lcd_fill_rect(UI_W, STRIP_Y, LCD_W - UI_W, STRIP_H, C_BLACK);   // under the brick: nothing
        return;
    }
    for (int i = 0; i < STRIP_N; i++) {
        int x = strip_x(i), cw = STRIP_CW[i];
        bool pressed = i == pressed_cell, sent = i == last_sent;
        uint16_t bg = pressed ? C_GREY : sent ? C_ORANGE : (i & 1) ? RGB(40, 34, 46) : RGB(26, 22, 30);
        uint16_t fg = sent && !pressed ? C_BLACK : C_VELLUM;
        uint16_t fg2 = sent && !pressed ? C_BLACK : RGB(150, 140, 125);
        lcd_fill_rect(x, STRIP_Y, cw, STRIP_H, bg);
        const char *name = PIECES[i].name;
        int w = (int)strlen(name) * 6;
        lcd_text(x + (cw - w + 1) / 2, STRIP_Y + 8, name, 1, fg, bg);
        char bpm[12];
        snprintf(bpm, sizeof bpm, "%u BPM", PIECES[i].bpm);
        w = (int)strlen(bpm) * 6;
        lcd_text(x + (cw - w + 1) / 2, STRIP_Y + 21, bpm, 1, fg2, bg);
    }
    lcd_fill_rect(STRIP_W, STRIP_Y, LCD_W - STRIP_W, STRIP_H, C_BLACK);   // (test 16) under the brick: nothing
}

// ---------------------------------------------------------------- the demo: notes made here, at 96 BPM

// To tell a screen problem from a USB one: the landscape painted with no FM-1 at all.
static bool demo;
static uint64_t demo_t0;
static uint32_t demo_step, demo_seed = 1;
static uint8_t demo_drone, demo_lead;

static uint32_t drand(uint32_t n) {
    demo_seed = demo_seed * 1664525u + 1013904223u;
    return (demo_seed >> 16) % n;
}

// A note of A Dorian between lo and hi.
static uint8_t pick(int lo, int hi) {
    static const uint8_t MODE[7] = {0, 2, 3, 5, 7, 9, 10};
    for (;;) {
        int n = lo + (int)drand((uint32_t)(hi - lo + 1)), pc = (n - 9 + 120) % 12;
        for (int i = 0; i < 7; i++) if (MODE[i] == pc) return (uint8_t)n;
    }
}

static void demo_play(uint32_t s) {
    if (drand(10) < 6) land_note_on(1, pick(50, 81), (uint8_t)(70 + drand(50)));    // Sequence: 16ths, some
    if (!(s & 1) && drand(10) < 7) land_note_on(3, pick(45, 81), (uint8_t)(60 + drand(50))); // Sequence 2: 8ths
    if (!(s & 15)) {                                                                     // Lead: a note a bar, held
        if (demo_lead) land_note_off(2, demo_lead);
        demo_lead = pick(62, 88);
        land_note_on(2, demo_lead, 90);
    }
    if (!(s & 63)) {                                                                     // Drone: every 4 bars, held
        if (demo_drone) land_note_off(0, demo_drone);
        demo_drone = pick(38, 62);
        land_note_on(0, demo_drone, 100);
    }
}

static void demo_tick(uint64_t now) {
    uint32_t s = (uint32_t)((now - demo_t0) / 156250); // 16ths at 96 BPM
    if (s > demo_step + 4) demo_step = s;              // after a stall, no burst to catch up
    while (demo_step <= s) demo_play(demo_step++);
}

static void demo_set(bool on) {
    demo = on;
    if (on) {
        demo_t0 = time_us_64();
        demo_step = 0;
    } else {
        if (demo_lead) land_note_off(2, demo_lead);
        if (demo_drone) land_note_off(0, demo_drone);
        demo_lead = demo_drone = 0;
    }
    say("demo %s", on ? "ON: notes made here at 96 BPM" : "off");
    status_due = true;
}

// The tempo: the demo's, or the clock's while F8s keep coming (the web counts it stopped after 700 ms).
static int bpm_now(void) {
    if (demo) return 96;
    uint32_t last = clock_last_us;
    float iv = clock_iv;
    if (!last || time_us_32() - last > 700000 || !(iv > 0)) return 0;
    return (int)(60e6f / (24 * iv) + 0.5f);
}

// ---------------------------------------------------------------- the frame

// ---------------------------------------------------------------- the landscape, to the screen

// The changed tiles go out a run at a time (a tile row's neighbouring dirty tiles), each rendered into one buffer
// while the other goes out by DMA. Test 4 did all that after the step, so the screen sat idle through the step and
// the step waited for the screen. Test 5 overlaps them: the step and the prepare call pump() every row of paint
// (land_set_yield), and it starts a rendered run if the DMA is free and renders the next if a buffer is.
// The list is the last frame's dirty tiles, copied (land_prepare starts the next list in the same place). A run
// rendered while the prepare is changing colours may show some of the new ones: harmless, because every tile a
// changed colour touches is on the next list, so the screen still ends up exactly as the colours say.
static uint16_t strip[2][LAND_W * LAND_TILE];
typedef struct { uint8_t x0, ty, n; } run_t;
static run_t runs[LAND_TW * LAND_TH];   // at most a run per tile
static int runs_n, runs_next;           // the list, and the next run to render
static int ready = -1, ready_run;       // a buffer rendered and waiting for the DMA (or -1), and its run
static int sent_buf = 1;                // the buffer the DMA was last given: it may still be reading it

static uint32_t frames, tiles_sum, step_us_sum, prep_us_sum, rest_us_sum, wait_us_sum, render_us_sum, last_tiles;
static uint32_t render_us;              // this frame's, so far

static void HOT(start_ready)(void) {
    const run_t *r = &runs[ready_run];
    lcd_push_begin(r->x0 * LAND_TILE, r->ty * LAND_TILE, r->n * LAND_TILE, LAND_TILE, strip[ready]);
    sent_buf = ready;
    ready = -1;
}

// One turn. Only renders and sends: it runs inside land_step and land_prepare, so it mustn't touch the paint (no
// MIDI, no touch). Returns whether it did anything.
static bool HOT(pump)(void) {
    if (screen != SCR_LAND) return false;
    bool did = false;
    if (ready >= 0 && !lcd_push_busy()) {
        start_ready();
        did = true;
    }
    if (ready < 0 && runs_next < runs_n) {
        const run_t *r = &runs[runs_next];
        const int b = 1 - sent_buf;
        uint32_t t = time_us_32();
        land_render(r->x0 * LAND_TILE, r->ty * LAND_TILE, r->n * LAND_TILE, LAND_TILE, strip[b]);
        render_us += time_us_32() - t;
        ready = b;
        ready_run = runs_next++;
        if (!lcd_push_busy()) start_ready();
        did = true;
    }
    if (did) usb_service();
    return did;
}

static void yield_pump(void) { (void)pump(); }

// After the prepare: the rest of the list, with MIDI and touch seen to while the DMA is busy. It doesn't wait for
// the last run to go: that carries on into the next frame. Returns the time spent waiting on the screen.
static uint32_t finish_runs(void) {
    uint32_t waited = 0;
    while (runs_next < runs_n || ready >= 0) {
        if (pump()) continue;
        uint32_t t = time_us_32();
        drain_events(); // notes change the paint, not the colours being sent, so this is safe here
        poll_touch();
        while (ready >= 0 && lcd_push_busy()) tight_loop_contents();
        waited += time_us_32() - t;
    }
    drain_events();
    poll_touch();
    return waited;
}

// The next list: the tiles the prepare just found changed.
static void take_runs(void) {
    runs_n = runs_next = 0;
    for (int ty = 0; ty < LAND_TH; ty++) {
        int tx = 0, x0, nt;
        while (land_next_run(ty, tx, &x0, &nt)) {
            runs[runs_n++] = (run_t){(uint8_t)x0, (uint8_t)ty, (uint8_t)nt};
            tx = x0 + nt;
        }
    }
}

static void forget_runs(void) {
    runs_n = runs_next = 0;
    ready = -1;
}

// 20 MHz to start at 120 MHz: test 2 found 30 a bit too light. At 144, asking 30 gets the 24 it starts at (lcd.h).
static int spi_i = LCD_START_MHZ == 20 ? 1 : 2;
#define N_SPEEDS 3
static const uint32_t SPEEDS_MHZ[N_SPEEDS] = {15, 20, 30};

static void draw_status(int fps) {
    char a[16], b[80];
    uint16_t afg;
    if (fm1_error[0]) {
        snprintf(a, sizeof a, "%s", "FM-1 !");
        afg = C_RED;
    } else if (fm1_in) {
        snprintf(a, sizeof a, "%s", "FM-1 OK");
        afg = C_GREEN;
    } else {
        snprintf(a, sizeof a, "%s", fm1_mounted ? "FM-1 ..." : "NO FM-1");
        afg = C_ORANGE;
    }
    int bpm = bpm_now(), wind = (int)(land_wind() * 1000 + 0.5f);
    char f[16] = "FM-1  ";   // (test 6) on the FM-1's page, no frames to count
    if (fps >= 0) snprintf(f, sizeof f, "%2d FPS", fps);
    else if (perf_nheld(&pf)) snprintf(f, sizeof f, "HOLD%2d", perf_nheld(&pf));   // (test 8) effects the box holds
    // At most 68 of the 72 characters. The tile count is in the log's snapshot; WARM took its place here.
    // (test 28) the screen's SPI speed gave its room to REC; it is still in the log's snapshot
    int n = snprintf(b, sizeof b, " %3d BPM  WIND 0.%03d  BLOOMS %2d  %s  WARM %d%s%s", bpm, wind,
                     land_blooms_live(), f, tone_step(), n_dropped ? "  DROPS" : "", demo ? "  DEMO" : "");
#ifdef VIZ_USB_DIAG
    n = snprintf(b, sizeof b, " USB RESETS %lu SETUPS %lu DONE %lu MOUNTS %lu ADDR %lu GAP %lu/%lu MS", (unsigned long)ud_reset,
                 (unsigned long)ud_setup, (unsigned long)ud_xfer, (unsigned long)ud_mount,
                 (unsigned long)(usb_hw->dev_addr_ctrl & 0x7f), (unsigned long)(ud_gap_now / 1000),
                 (unsigned long)(ud_gap_max / 1000));
    ud_gap_now = 0;
#endif
    if (pf.l_drag) {   // (test 10) while the finger is on the picture: what across and up are doing
        n = snprintf(b, sizeof b, " ");
        n += perf_axis_text(&pf, 0, b + n, (int)sizeof b - n);
        n += snprintf(b + n, sizeof b - (size_t)n, "   ");
        n += perf_axis_text(&pf, 1, b + n, (int)sizeof b - n);
    }
    int room = UI_W / 6 - 18;   // (test 18) the status line ends by UI_W; (test 28) 10 letters of REC, 8 of state
    if (n > room) n = room;
    memset(b + n, ' ', (size_t)(room - n));
    if (room >= 5) memcpy(b + room - 5, " MENU", 5);   // (test 20) a tap on this line: calibration
    b[room] = 0;
    char a8[16];
    snprintf(a8, sizeof a8, "%-8.8s", a);
    // (test 28) REC's end: what it will do or is doing, or for a few seconds what just happened
    uint32_t now = to_ms_since_boot(get_absolute_time());
    char r[24], r10[11];
    uint16_t rfg = C_WHITE;
    if (rec_note_ms && now - rec_note_ms >= REC_NOTE_MS) rec_note_ms = 0;
    if (rec_on()) {
        uint32_t t = rec_seconds(now);
        if (rec_waiting()) snprintf(r, sizeof r, "STOP WAIT");
        else snprintf(r, sizeof r, "STOP %u:%02u", (unsigned)(t / 60 % 100), (unsigned)(t % 60));
        rfg = C_RED;
    } else if (rec_note_ms) {
        snprintf(r, sizeof r, "%s", rec_note);
        rfg = C_ORANGE;
    } else {
        snprintf(r, sizeof r, "[ REC ]");
    }
    snprintf(r10, sizeof r10, "%-10.10s", r);
    lcd_text(0, STATUS_Y + 2, r10, 1, rfg, C_BLACK);
    lcd_text(60, STATUS_Y + 2, a8, 1, afg, C_BLACK);
    lcd_text(108, STATUS_Y + 2, b, 1, C_GREY, C_BLACK);
}

// ---------------------------------------------------------------- (test 12) the settings file and the card

_Static_assert(N_SPEEDS == SET_N_SPEEDS, "settings.c's speeds are these (the host checks compare the values)");

#define SAVE_AFTER_MS 2000u   // a change on the box is written once it has stood this long
#define SAVE_CHECK_MS 500u    // how often the box looks for one

static settings_t saved;      // what SETTINGS.TXT holds, as far as the box knows
static settings_t pending;    // a change not written yet, and since when it has stood
static bool pending_on;
static uint32_t pending_ms, check_ms, counts_ms;
static int card_from = SCR_CAL;   // the page the card's BACK goes back to

static int name_index(const char *name, const char *const *names, int n) {
    for (int i = 0; i < n; i++)
        if (!strcmp(name, names[i])) return i;
    return 0;
}

// What the box is doing now, as settings.
static void settings_now(settings_t *s) {
    memset(s, 0, sizeof *s);
    s->warmth = (uint8_t)tone_step();
    s->spi = (uint8_t)spi_i;
    s->palette = (uint8_t)name_index(land_palette(), SET_PALETTES, SET_N_PALETTES);
    s->ground = (uint8_t)name_index(land_ground(), SET_GROUNDS, SET_N_GROUNDS);
    s->panel = *lcd_panel();
    s->pad[0] = pf.axis[0];
    s->pad[1] = pf.axis[1];
    s->look = (uint8_t)lcd_look();   // (test 17)
    s->desk = (uint8_t)desk_theme();   // (test 31)
    memcpy(s->silent_prof, sel_silent, sizeof s->silent_prof);   // (test 29)
}

// The box made to do what *s says, and the page drawn again if anything changed (not the card's page: whoever
// called this draws that after).
static void settings_apply(const settings_t *s) {
    settings_t was, p;
    settings_now(&was);
    bool changed = false;
    if (s->warmth != was.warmth) {
        tone_set(s->warmth);
        changed = true;
    }
    if (s->look != was.look) {   // (test 17)
        lcd_look_set(s->look);
        changed = true;
    }
    if (s->desk != was.desk && s->desk < SET_N_DESKS) {   // (test 31)
        desk_set_theme(s->desk);
        changed = true;
    }
    memcpy(sel_silent, s->silent_prof, sizeof sel_silent);   // (test 29) card_got picks the profile after this
    p = was;
    p.panel = s->panel;
    if (!settings_same(&p, &was)) {
        lcd_panel_set(&s->panel);   // if that reset the screen, it's black: drawn again below
        cal_settings_loaded();      // calibration's gamma preset, from what's now set
        changed = true;
    }
    if (s->spi != was.spi && s->spi < N_SPEEDS) {
        spi_i = s->spi;
        lcd_set_hz(SPEEDS_MHZ[spi_i] * 1000000);
        lcd_resetup();
        changed = true;
    }
    for (int i = 0; i < SET_N_PALETTES && strcmp(land_palette(), SET_PALETTES[s->palette % SET_N_PALETTES]); i++)
        land_next_palette(), changed = true;
    for (int i = 0; i < SET_N_GROUNDS && strcmp(land_ground(), SET_GROUNDS[s->ground % SET_N_GROUNDS]); i++)
        land_next_ground(), changed = true;
    // The pad's two knobs together, so a file that swaps them is a swap. An axis with an effect on it (test 9) keeps
    // its knob, as its button does; if that leaves the two the same, neither changes.
    uint8_t want[2];
    for (int a = 0; a < 2; a++) want[a] = pf.pad_fx[a] < 0 && s->pad[a] < SET_N_PADS ? s->pad[a] : pf.axis[a];
    if (want[0] != want[1] && (want[0] != pf.axis[0] || want[1] != pf.axis[1])) {
        pf.axis[0] = want[0], pf.axis[1] = want[1];
        pf.xy_dirty |= XYD_ALL;
        changed = true;
    }
    if (changed && screen != SCR_CARD) redraw_all();
}

static void save_settings(const settings_t *s, const char *why) {
    int was = card_state();
    bool ok = card_save(s, cal_gamma_name());
    saved = *s;   // written or not: a failure isn't tried again until something else changes
    pending_on = false;
    if (ok) say("settings: %s written (%s)", SETTINGS_FILE, why);
    else say("settings: couldn't write %s (%s): %s", SETTINGS_FILE, why, settings_error());
    if (screen == SCR_CARD) {
        if (card_state() != was) card_draw();   // the card gone: its buttons change too
        else card_draw_info();
    }
}

// The box has just got the card (at start-up, LOOK AGAIN, back from the Mac): its SETTINGS.TXT over what the box is
// doing, or with none there, one written with that.
static void card_got_settings(const char *how);
static void card_got(const char *how) {
    card_got_settings(how);
    if (card_state() == CARD_OK && (gu.who == WHO_GUEST || gu.who == WHO_SILENT)) prof_pick(how);   // (test 29)
}

static void card_got_settings(const char *how) {
    int st = card_state();
    pending_on = false;
    if (st == CARD_OK) {   // (test 28) a recording cut short by a pulled plug or card
        int made = rec_recover();
        if (made > 0) say("record: %d unfinished recording%s made into a file", made, made == 1 ? "" : "s");
        else if (made < 0) say("record: an unfinished recording couldn't be made into a file: %s", rec_error());
    }
    if (st == CARD_NONE) {
        say("card (%s): none; the slot said: %s", how, sd_error());
        return;
    }
    if (st != CARD_OK) {
        say("card (%s): %s, %lu MB \"%s\": no FAT filesystem on it (lend it to the Mac to format it)", how,
            card_state_name(st), (unsigned long)(sd_sectors() / 2048u), sd_name());
        return;
    }
    settings_t s;
    settings_report_t r;
    settings_now(&s);
    int k = card_load(&s, &r);
    if (k > 0) {
        settings_apply(&s);
        settings_now(&saved);
        int n = 0;
        for (unsigned g = r.got; g; g &= g - 1) n++;
        say("card (%s): %lu MB \"%s\"; %s read, %d settings from it%s", how,
            (unsigned long)(sd_sectors() / 2048u), sd_name(), SETTINGS_FILE, n, r.cut ? " (cut: too long)" : "");
        if (r.bad || r.unknown)
            say("  %d lines not used; the first, line %d: %s", r.bad + r.unknown, r.first_line, r.first);
    } else if (k == 0) {
        say("card (%s): %lu MB \"%s\"; no %s yet", how, (unsigned long)(sd_sectors() / 2048u), sd_name(),
            SETTINGS_FILE);
        save_settings(&s, "there wasn't one");
    } else {
        saved = s;   // what it holds isn't known: written over only after a change on the box
        say("card (%s): couldn't read %s: %s", how, SETTINGS_FILE, settings_error());
    }
}

// A change on the box, written once it has stood SAVE_AFTER_MS (a knob of a value held down isn't written at
// every step). Nothing while the card is lent or missing: when it's back, the file wins.
static void settings_tick(uint32_t now) {
    if (now - check_ms < SAVE_CHECK_MS) return;
    check_ms = now;
    if (card_state() != CARD_OK) {
        pending_on = false;
        return;
    }
    settings_t s;
    settings_now(&s);
    if (settings_same(&s, &saved)) {
        pending_on = false;
    } else if (!pending_on || !settings_same(&s, &pending)) {
        pending = s;
        pending_on = true;
        pending_ms = now;
    } else if (now - pending_ms >= SAVE_AFTER_MS) {
        save_settings(&s, "changed on the box");
    }
}

// The Mac done with the card (ejected it, or the cable went); the counts on the page while it's lent; the settings.
static void card_tick(uint32_t now) {
    msc_tick(now);
    int why = msc_came_back();
    if (why != MSC_BACK_NONE) {
        card_take_back();
        card_got(why == MSC_BACK_EJECTED ? "ejected on the Mac" : "back: the USB cable went");
        if (screen == SCR_CARD) card_draw();
    }
    if (screen == SCR_CARD && card_state() == CARD_LENT && now - counts_ms >= 500) {
        counts_ms = now;
        card_draw_counts();
    }
    settings_tick(now);
}

static void show_card(void) {
    forget_runs();   // the landscape's tiles still to send would land on the page
    cal_press_show(-1);
    touch_btn = -1;
    touching = false;
    knobctl_release(&kc, &fm1, 0);
    knobctl_reset(&kc, &fm1);
    pressed_cell = -1;
    if (screen != SCR_CARD) card_from = screen;
    screen = SCR_CARD;
    pf_shown = -1;
    card_open();
    card_draw();
    say("screen: the card (%s)", card_state_name(card_state()));
}

// A button on the card's page let go (card_press says what it does).
static void card_do(int what) {
    switch (what) {
    case CARD_DO_LEND: {
        if (!tud_mounted()) {
            card_say("NO COMPUTER ON THE USB SOCKET TO MOUNT IT ON");
            say("card: not lent, no computer on the USB socket");
            break;
        }
        rec_end("the card is going to the Mac");   // (test 28)
        settings_t s;
        settings_now(&s);
        if (card_state() == CARD_OK && !settings_same(&s, &saved)) save_settings(&s, "before the Mac has it");
        bool ok = card_lend();
        card_draw();
        if (ok) say("card: lent to the Mac (eject it there to have it back)");
        else say("card: couldn't lend it (%s)", card_state_name(card_state()));
        break;
    }
    case CARD_DO_TAKE_BACK: {
        bool written = msc_written();
        card_take_back();
        say("card: taken back%s", written ? " before the Mac ejected it (it had written to it)" : "");
        card_got("taken back");
        card_draw();
        break;
    }
    case CARD_DO_LOOK:
        rec_end("the card is being looked at again");   // (test 28) a new mount closes nothing
        card_start();
        card_got("looked again");
        card_draw();
        break;
    case CARD_DO_SAVE: {
        settings_t s;
        settings_now(&s);
        save_settings(&s, "SAVE NOW");
        break;
    }
    case CARD_DO_BACK:
        if (card_state() == CARD_LENT) {
            card_take_back();
            card_got("taken back on leaving its page");
        }
        want_screen = card_from;
        break;
    }
}

static void card_log(void) {
    int st = card_state();
    if (st == CARD_NONE) {
        say("card: none (the slot said: %s)", sd_error());
        return;
    }
    say("card: %s, %lu MB \"%s\", SD SPI %u MHz", card_state_name(st), (unsigned long)(sd_sectors() / 2048u),
        sd_name(), (unsigned)(SD_FAST_HZ / 1000000u));
    if (st == CARD_LENT)
        say("  at the Mac: it has read %lu KB, written %lu KB", (unsigned long)(msc_blocks_read() / 2),
            (unsigned long)(msc_blocks_written() / 2));
    else if (st == CARD_OK)
        say("  settings: %s", pending_on ? "a change waiting to be written" : "the file has what the box is doing");
}

// ---------------------------------------------------------------- firmware for the FM-1 (test 19)

// fwpage.h's: one message to the FM-1, core 1 sending it. False while the last is still going, or with no FM-1.
bool fw_send(const uint8_t *wire, uint32_t n) {
    if (!fm1_out || swap_tx_len || n > sizeof swap_tx) return false;
    memcpy(swap_tx, wire, n);
    __dmb();
    swap_tx_len = n;
    return true;
}

static bool fw_touching, door_touching, door_on;
static int fw_reads, door_reads;
static uint32_t fw_touch_ms, door_touch_ms, door_drawn_ms;

static void show_fw(void) {
    rec_end("the firmware page");   // (test 28) an install keeps the card and the FM-1 to itself
    forget_runs();
    cal_press_show(-1);
    touch_btn = -1;
    touching = false;
    knobctl_release(&kc, &fm1, 0);
    knobctl_reset(&kc, &fm1);
    pressed_cell = -1;
    if (screen != SCR_CARD && screen != SCR_FW) card_from = screen;   // BACK is to the card's page, and its BACK to here
    screen = SCR_FW;
    pf_shown = -1;
    fw_touching = false;
    fw_open(fm1_out, to_ms_since_boot(get_absolute_time()));
    fw_draw();
    say("screen: firmware for the FM-1 (packages in the card's folder " FW_DIR ")");
}

static void leave_fw(void) {
    fw_close();
    screen = SCR_CARD;   // so the card's page keeps the page it goes back to
    show_card();
    door_touching = false;
    door_drawn_ms = 0;
}

// The firmware page's touch, in place of poll_touch: a row or a button, acted on when let go (60 ms without a read).
static void fw_poll(uint32_t now) {
    if (touch_down()) {
        int x, y;
        if (touch_screen(&x, &y)) {
            if (!fw_touching) fw_touching = true, fw_reads = 0;
            fw_reads++;
            fw_touch_ms = now;
            if (fw_reads >= 2) fw_touch(x, y);
            if (log_touch) say("touch x %d y %d (firmware)", x, y);
        }
    } else if (fw_touching && now - fw_touch_ms >= 60) {
        fw_touching = false;
        if (fw_lift(now) == FW_DO_BACK) leave_fw();
    }
}

// On the card's page: the bar that opens the firmware page. The card's page clears the screen when it draws
// itself, so the bar is drawn again four times a second; its touch is read here, beside poll_touch (which finds no
// button of the card's there).
static void door_tick(uint32_t now) {
    if (touch_down()) {
        int x, y;
        if (touch_screen(&x, &y)) {
            bool on = fw_door_at(x, y);
            if (!door_touching) door_touching = true, door_reads = 0, door_on = on;
            door_reads++;
            door_touch_ms = now;
            if (!on) door_on = false;   // dragged off it: not a tap of it
            if (door_reads == 2 && door_on) fw_door_draw(true);
        }
    } else if (door_touching && now - door_touch_ms >= 60) {
        door_touching = false;
        if (door_on && door_reads >= 2) {
            show_fw();
            return;
        }
        door_drawn_ms = 0;
    }
    if (now - door_drawn_ms >= 250 || !door_drawn_ms) {
        door_drawn_ms = now ? now : 1;
        fw_door_draw(door_touching && door_on && door_reads >= 2);
    }
}

// Every pass: what the FM-1 sent for an install, its waits, and what it has to say for the log.
static void fw_pass(uint32_t now) {
    swap_msg_t m;
    while (queue_try_remove(&swap_q, &m)) fw_rx(m.b, m.n, now);
    if (screen != SCR_FW) fw_close();   // a key took the page away
    fw_tick(now);
    swap_listen = fw_busy();
    for (const char *t; (t = fw_news());) say("%s", t);
}

// (test 28) For the snapshot, each half second: core 1's turns, and the flash cache's hits and misses (both cores').
// The counters stop at 2^32, a few seconds of the paint, so they are cleared each time.
static uint32_t c1_turns_was, c1_turns_s, c1_wakes_was, c1_wakes_s, xip_miss_s, xip_hit_pm;
static void cache_look(uint64_t us) {
    uint32_t hit = xip_ctrl_hw->ctr_hit, acc = xip_ctrl_hw->ctr_acc, t = c1_turns, w = c1_wakes;
    xip_ctrl_hw->ctr_acc = 0;
    xip_ctrl_hw->ctr_hit = 0;
    if (!us) return;
    c1_turns_s = (uint32_t)((uint64_t)(t - c1_turns_was) * 1000000u / us);
    c1_turns_was = t;
    c1_wakes_s = (uint32_t)((uint64_t)(w - c1_wakes_was) * 1000000u / us);
    c1_wakes_was = w;
    xip_miss_s = (uint32_t)((uint64_t)(acc > hit ? acc - hit : 0) * 1000000u / us);
    xip_hit_pm = acc ? (uint32_t)((uint64_t)hit * 1000u / acc) : 0;
}

static void log_snapshot(int fps) {
    uint32_t f = frames ? frames : 1;
    log_str("---- AISLING viz test 32 ----");
    say("screen: %s", screen == SCR_CAL ? "calibration" : screen == SCR_FM1 ? "the FM-1's" : screen == SCR_FX ? "the effects" : screen == SCR_XY ? "the pad" : screen == SCR_CARD ? "the card" : "the landscape");
    char d[256];
    cal_describe(d, sizeof d);
    say("panel: %s", d);
    say("clocks: sys %lu MHz, peri %lu MHz, screen SPI %lu.%lu MHz",
         (unsigned long)(clock_get_hz(clk_sys) / 1000000), (unsigned long)(clock_get_hz(clk_peri) / 1000000),
         (unsigned long)(lcd_hz() / 1000000), (unsigned long)((lcd_hz() / 100000) % 10));
#ifdef VIZ_HDMI
    {   // (test 23)
        hdmi_state_t h;
        hdmi_state(&h);
        say("HDMI: the landscape in 640 x 480, %lu frames sent; lines late %lu, lanes run dry %lu; pins %s (D for the next)",
            (unsigned long)h.frames, (unsigned long)h.late, (unsigned long)h.stalls, hdmi_drive());
        say("  shape: %s (H for the other); its work: %lu microseconds a frame of 16667, %lu at the longest turn",
            hdmi_shape(), (unsigned long)h.work_frame, (unsigned long)h.work_longest);
        say("  flash timing %08lX at start, %08lX now", (unsigned long)h.flash_was, (unsigned long)h.flash_now);
    }
#endif
    if (fm1_mounted)
        say("FM-1: %04X:%04X \"%s\", MIDI in %s, out %s", fm1_vid, fm1_pid, fm1_name, fm1_in ? "open" : "NONE",
             fm1_out ? "open" : "NONE");
    else
        log_str("FM-1: not plugged in (PIO-USB, GP28/29)");
    if (fm1_error[0]) say("last error: %s", fm1_error);
    say("tempo %d BPM (%s), wind 0.%03d", bpm_now(), demo ? "demo" : "MIDI clock",
         (int)(land_wind() * 1000 + 0.5f));
    say("MIDI: %lu messages, %lu notes, %lu clocks, %lu dropped", (unsigned long)n_msgs, (unsigned long)n_notes,
         (unsigned long)n_clock, (unsigned long)n_dropped);
    say("paint: %d blooms live, palette %s, ground %s, demo %s", land_blooms_live(), land_palette(), land_ground(),
         demo ? "on" : "off");
    say("frames: %d a second; step %lu ms, prepare %lu, the rest of the tiles %lu (waiting on the screen %lu)", fps,
         (unsigned long)(step_us_sum / f / 1000), (unsigned long)(prep_us_sum / f / 1000),
         (unsigned long)(rest_us_sum / f / 1000), (unsigned long)(wait_us_sum / f / 1000));
    say("  rendering %lu ms of those; %lu tiles of 510 a frame (last %lu), %lu ms of SPI at this speed",
         (unsigned long)(render_us_sum / f / 1000), (unsigned long)(tiles_sum / f), (unsigned long)last_tiles,
         (unsigned long)((uint64_t)(tiles_sum / f) * LAND_TILE * LAND_TILE * 16 * 1000 / lcd_hz()));
    say("  core 1 %s ('q' for the next): %lu turns a second, %lu pauses ended; the flash cache %lu.%lu%% hits, "
        "%lu misses a second", C1_MODES[c1_mode], (unsigned long)c1_turns_s, (unsigned long)c1_wakes_s,
        (unsigned long)(xip_hit_pm / 10), (unsigned long)(xip_hit_pm % 10), (unsigned long)xip_miss_s);   // (test 28)
    say("piece: %s (sent from the strip, or the FM-1 said)", last_sent >= 0 ? PIECES[last_sent].name : "none yet");
    if (n_answered)
        say("screen reader: the FM-1 answered %lu hellos and said %lu things", (unsigned long)n_answered,
             (unsigned long)n_said);
    else if (fm1_mounted)
        say("screen reader: no answer yet (%lu hellos failed to send)", (unsigned long)n_hello_failed);
    if (fm1.seen) {
        char a[48], b[48];
        fm1scr_caps(a, fm1.piece, 40);
        fm1scr_caps(b, fm1.chord, 40);
        say("FM-1's screen: %s page; %s, %s %s, tempo %s, %s%s; chord %s, %s", fm1scr_view_name(fm1.view), a,
             fm1.root, fm1.mode, fm1.tempo, fm1.playing == 1 ? "playing" : fm1.playing == 0 ? "resting" : "?",
             fm1.unsaved == 1 ? ", not saved" : "", b, fm1.section);
        say("  heard %lu: %lu pages, %lu knobs, %lu garden, %lu chords, %lu messages; %lu not understood, %lu cut off",
             (unsigned long)fm1.n_said, (unsigned long)fm1.n_page, (unsigned long)fm1.n_knob,
             (unsigned long)fm1.n_garden, (unsigned long)fm1.n_chord, (unsigned long)fm1.n_msg,
             (unsigned long)fm1.n_unmatched, (unsigned long)fm1.n_cut);
    }
    if (kc.n_drags || kc.n_locked || n_cc_sent || n_cc_failed)
        say("  knobs from the box: %lu drags, %lu steps (CCs sent %lu, failed %lu), %lu taken, %lu not taken "
            "(%lu WHEREs asked, %lu settled by the page, %lu taken then moved by Motion); %lu touches on a dimmed "
            "knob, %lu drags cut short, %lu glitches",
            (unsigned long)kc.n_drags, (unsigned long)kc.n_sent, (unsigned long)n_cc_sent,
            (unsigned long)n_cc_failed, (unsigned long)kc.n_answered, (unsigned long)kc.n_not_taken,
            (unsigned long)kc.n_asked, (unsigned long)kc.n_paged, (unsigned long)kc.n_moved, (unsigned long)kc.n_locked,
            (unsigned long)kc.n_cancelled, (unsigned long)kc.n_glitches);
    if (prof_on || n_gx_sent || n_gx_failed)   // (test 29)
        say("  profile %s/%s for %s: sent %lu (failed %lu), %lu with no FM-1 to send to, %lu glitches",
            PROF_DIR, prof.file, gu.name[0] ? gu.name : "a silent firmware", (unsigned long)n_gx_sent,
            (unsigned long)n_gx_failed, (unsigned long)gc.n_refused, (unsigned long)gc.n_glitches);
    if (pf.n_holds || pf.n_moves || pf.n_refused)
        say("  effects from the box: %d held now, %lu holds, %lu let go; the pad: %lu values sent, %lu glitches; %lu "
            "touches with no FM-1 to send to",
            perf_nheld(&pf), (unsigned long)pf.n_holds, (unsigned long)pf.n_lets, (unsigned long)pf.n_moves,
            (unsigned long)pf.n_glitches, (unsigned long)pf.n_refused);
    card_log();   // (test 12)
    if (n_where_sent || n_where_failed || n_said_dropped)
        say("  WHEREs asked %lu (%lu failed), texts dropped %lu", (unsigned long)n_where_sent,
             (unsigned long)n_where_failed, (unsigned long)n_said_dropped);
    if (n_swap_failed || n_swap_dropped)   // (test 19)
        say("  firmware: %lu sends failed, %lu of the FM-1's messages dropped", (unsigned long)n_swap_failed,
            (unsigned long)n_swap_dropped);
    {   // (test 20)
        root_port_t *root = PIO_USB_ROOT_PORT(0);
        say("  host port: %s%s, wires %d, frame %lu; reads started again %lu, the port started again %lu (and %lu times unmet)",
            root->connected ? "something there" : "empty", root->suspended ? " (held)" : "",
            (int)pio_usb_bus_get_line_state(root), (unsigned long)pio_usb_host_get_frame_number(),
            (unsigned long)n_read_again, (unsigned long)n_port_again, (unsigned long)n_port_unmet);
    }
    log_str("keys: s SPI speed, p palette, g ground, f redraw, d demo, t touch log, m MIDI log, a what the FM-1 says,");
    log_str("  n each knob step, effect and pad value the box sends, h the look (dark or light)");
    log_str("panel keys: w/W warmth down/up, r/R VRH down/up, v/V VCOM down/up, y gamma preset, [ ] gamma field,");
    log_str("  -/+ its value, b back to the start (FALLING, warmth 2), k the chip's own and no warmth (as test 2),");
    log_str("  c calibration screen, l landscape, o the FM-1's screen, e the effects, x the pad, u the card, z firmware for the FM-1;");
    log_str("  j record MIDI to the card (again to stop); q core 1 rests between USB frames or runs on (to compare);");
#ifdef VIZ_HDMI
    log_str("  D how hard the HDMI pins drive the cable (six choices, round and round), H the HDMI picture's shape;");
#endif
    log_str("  any other key: this snapshot");
}

// ---------------------------------------------------------------- the serial port to the Mac

static absolute_time_t reboot_at;
static bool reboot_asked;

void tud_cdc_line_coding_cb(uint8_t itf, cdc_line_coding_t const *coding) {
    (void)itf;
    // The 1200-baud touch: `stty -f /dev/cu.usbmodem... 1200` reboots into the bootloader.
    if (coding->bit_rate == 1200) {
        reboot_asked = true;
        reboot_at = make_timeout_time_ms(100);
    }
}

void tud_cdc_line_state_cb(uint8_t itf, bool dtr, bool rts) {
    (void)itf;
    (void)rts;
    log_open = dtr; // a snapshot when it opens
}

static int fps_shown;

static void keys(void) {
    static char dline[72];   // (test 31) a '!' line from the Mac for the desk, up to its end
    static int dlen = -1;
    while (tud_cdc_available()) {
        int32_t c = tud_cdc_read_char();
        if (c < 0) break;
        if (dlen >= 0) {
            if (c == '\r' || c == '\n') {
                dline[dlen] = 0;
                dlen = -1;
                desk_said(dline);
            } else if (dlen < (int)sizeof dline - 1) {
                dline[dlen++] = (char)c;
            }
            continue;
        }
        if (c == '!') {
            dlen = 0;
            continue;
        }
        if (card_state() == CARD_LENT && (c == 'c' || c == 'l' || c == 'o' || c == 'e' || c == 'x')) {
            say("the card is at the Mac: eject it there, or take it back on its page, first");   // (test 12)
            continue;
        }
        if (fw_busy()) {   // (test 19) nothing changes page, card or FM-1 while a firmware is put on
            if (c != '\r' && c != '\n') say("a firmware is being put on the FM-1: the keys wait");
            continue;
        }
        if (screen == SCR_FW && c == 'u') {   // from the firmware page the card's is its BACK
            leave_fw();
            continue;
        }
        switch (c) {
        case 's': {
            spi_i = (spi_i + 1) % N_SPEEDS;
            uint32_t got = lcd_set_hz(SPEEDS_MHZ[spi_i] * 1000000);
            lcd_resetup(); // in case a speed the screen couldn't take garbled a command
            redraw_all();
            say("screen SPI asked %lu MHz, got %lu.%lu MHz (s again for the next)", (unsigned long)SPEEDS_MHZ[spi_i],
                 (unsigned long)(got / 1000000), (unsigned long)((got / 100000) % 10));
            break;
        }
        case 'p': say("palette %s", land_next_palette()); break;
        case 'g': say("ground %s", land_next_ground()); break;
        case 'h': look_next(); break;   // (test 17)
        case 'f':
            redraw_all();
            log_str("full redraw");
            break;
        case 'd': demo_set(!demo); break;
        case 't': log_touch = !log_touch; say("touch log %s", log_touch ? "on" : "off"); break;
        case 'm': log_midi = !log_midi; say("MIDI log %s", log_midi ? "on" : "off"); break;
        case 'a': log_said = !log_said; say("log of what the FM-1 says %s", log_said ? "on" : "off"); break;
        case 'n': log_knob = !log_knob; say("knob log %s", log_knob ? "on" : "off"); break;
        // The panel: the calibration screen's buttons in finer steps, and on either screen.
        case 'v': cal_button(CAL_VCOM_DN, true); break;
        case 'V': cal_button(CAL_VCOM_UP, true); break;
        case 'r': cal_button(CAL_VRH_DN, true); break;
        case 'R': cal_button(CAL_VRH_UP, true); break;
        case 'y': cal_button(CAL_GAMMA, true); break;
        case '[': panel_changed(cal_field_step(-1)); break;
        case ']': panel_changed(cal_field_step(+1)); break;
        case '-': cal_button(CAL_VAL_DN, true); break;
        case '+': case '=': cal_button(CAL_VAL_UP, true); break;
        case 'w': cal_button(CAL_WARM_DN, true); break;
        case 'W': cal_button(CAL_WARM_UP, true); break;
        case 'b': cal_button(CAL_START, true); break;
        case 'k': cal_button(CAL_CHIP, true); break;
        case 'c': show_cal(); break;
        case 'l': show_land(); break;
        case 'o': show_fm1(); break;
        case 'i':   // (test 13) a silent FM-1 taken for AISLING, or put back
            if (guest_force(&gu)) who_changed();
            else say("key i is for an FM-1 that hasn't answered: this one %s", gu.who == WHO_NONE ? "isn't there" : "has said who it is");
            break;
        case 'P': prof_pick("key P"); break;   // (test 29) the card's profiles looked at again
        case 'N': prof_next(); break;          // (test 29) a silent firmware's next profile, as a tap on its name
        case 'e': show_perf(SCR_FX); break;
        case 'x': show_perf(SCR_XY); break;
        case 'u': show_card(); break;   // (test 12)
        case 'z': show_fw(); break;     // (test 19)
        case 'j': rec_toggle(); break;  // (test 28)
        case 'K': show_desk(); break;       // (test 31)
        case 'L': desk_next_look(); break;  // (test 31)
        case 'q':   // (test 28) core 1's three ways between turns, to compare
            c1_mode = (uint8_t)((c1_mode + 1) % 3);
            __sev();
            say("core 1 %s", C1_MODES[c1_mode]);
            break;
#ifdef VIZ_HDMI
        case 'D': say("HDMI pins: %s", hdmi_next_drive()); break;   // (test 23)
        case 'H': say("HDMI picture: %s", hdmi_next_shape()); break;   // (test 24)
#endif
        case '\r': case '\n': break;
        default: log_snapshot(fps_shown); break;
        }
    }
}

// ---------------------------------------------------------------- the FM-1's screen (test 6)

// WHEREs, only while the FM-1 page is shown: on opening it; when fm1scr says something changed that wasn't all
// said, once the FM-1 has been quiet 400 ms, at most once a second; and every 3 seconds once it has been quiet for
// one, for what it never says as it changes (how far to the next chord, Setup's CPU). (Test 7) And when a knob sent
// from the box hasn't been said back in 300 ms (knobctl's want_where): straight away, at most every 250 ms. Each is
// about 100 packets from the FM-1, a few milliseconds of its USB.
#define WHERE_KNOB_GAP_MS 250u
#define WHERE_QUIET_MS 400u
#define WHERE_GAP_MS 1000u
#define WHERE_EVERY_MS 3000u
#define WHERE_IDLE_MS 1000u

static void want_where_now(void) {
    where_wanted = true;
    where_last_ms = to_ms_since_boot(get_absolute_time());
    fm1.want_where = false;
}

static void where_tick(uint32_t now) {
    if (!fm1_out || gu.who != WHO_AISLING) {   // (test 13) the timed WHEREs follow AISLING's page; a guest gets one, on showing its page
        fm1.want_where = kc.want_where = false;
        return;
    }
    uint32_t quiet = now - said_last_ms, since = now - where_last_ms;
    if (kc.want_where && since >= WHERE_KNOB_GAP_MS) {
        kc.want_where = false;
        want_where_now();
    } else if (fm1.want_where && quiet >= WHERE_QUIET_MS && since >= WHERE_GAP_MS) want_where_now();
    else if (since >= WHERE_EVERY_MS && quiet >= WHERE_IDLE_MS) want_where_now();
}

// The system clock, set at build time (CMakeLists.txt, VIZ_SYS_MHZ): 120 by default, 144 to try. PIO-USB works its
// timing out from it, but it has to be a multiple of 12 MHz; the RP2350 is rated to 150.
#ifndef VIZ_SYS_MHZ
#define VIZ_SYS_MHZ 120
#endif
#ifdef VIZ_HDMI
// (test 23) The HDMI picture sends a bit every tick of the clock and needs 252 Mbit/s: 252 MHz, past the rating.
_Static_assert(VIZ_SYS_MHZ == HDMI_SYS_MHZ, "the HDMI build's clock is 252 MHz");
#define VIZ_PERI_MHZ (VIZ_SYS_MHZ / 2)   // the screen's and the card's SPI from 126, so they go no faster than before
#else
_Static_assert(VIZ_SYS_MHZ % 12 == 0 && VIZ_SYS_MHZ <= 150, "the clock: a multiple of 12 MHz, within the rating");
#define VIZ_PERI_MHZ VIZ_SYS_MHZ
#endif

int main(void) {
    // The SDK leaves the peripherals on the 48 MHz USB clock; the screen's SPI runs from clk_peri, so give it the
    // system clock. At 120 MHz the SPI's 20 is exact (120 / 6); at 144 it's 18 (144 / 8), and `s` gives 24.
#ifdef VIZ_HDMI
    hdmi_before_clock();   // (test 23) the core's voltage up and the flash's clock divided further, first
#endif
    set_sys_clock_khz(VIZ_SYS_MHZ * 1000, true);
    clock_configure(clk_peri, 0, CLOCKS_CLK_PERI_CTRL_AUXSRC_VALUE_CLK_SYS, VIZ_SYS_MHZ * MHZ, VIZ_PERI_MHZ * MHZ);
#ifdef VIZ_HDMI
    hdmi_start();          // the picture, before anything else: it needs nothing from the rest
#endif

    queue_init(&events, sizeof(event_t), 128);
    queue_init(&to_fm1, sizeof(uint8_t), 8);
    queue_init(&said_q, sizeof(said_t), 8);
    queue_init(&swap_q, sizeof(swap_msg_t), 8);   // (test 19)
    fm1scr_init(&fm1);
    guest_init(&gu);   // (test 13)
    knobctl_init(&kc);
    perf_init(&pf);
    tone_set(TONE_START);
    lcd_init(&CAL_START_PANEL);
    land_init(0x9e3779b9u);
#ifdef VIZ_HDMI
    hdmi_picture(land_cells(0), land_cells(1), land_cells(2));   // (test 24)
#endif
    land_set_yield(yield_pump);
    // (test 12) The card, and its settings over the ones above, before anything is drawn. With no card: test 11's.
    card_start();
    card_got("at start-up");
    // The screen is black after lcd_init; the landscape, strip and status line draw on the first frame.

    multicore_reset_core1();
    multicore_launch_core1(core1_main);

    tud_init(0);

    bool snapshot_sent = false;
    int perf_view_was = -1;
    uint64_t last_us = time_us_64(), period_t0 = last_us;
    uint32_t period_frames = 0, status_ms = 0;

    for (;;) {
        usb_service();
        drain_events();
        keys();
        if (screen == SCR_FW) fw_poll(to_ms_since_boot(get_absolute_time()));   // (test 19) its own touch
        else if (screen == SCR_DESK) desk_poll(to_ms_since_boot(get_absolute_time()));   // (test 31) and the desk's
        else poll_touch();
        desk_auto(to_ms_since_boot(get_absolute_time()));
        card_tick(to_ms_since_boot(get_absolute_time()));   // (test 12)
        if (!rec_tick(to_ms_since_boot(get_absolute_time()), rec_bpm())) rec_failed();   // (test 28)
        fw_pass(to_ms_since_boot(get_absolute_time()));     // (test 19)
        if (screen == SCR_CARD) door_tick(to_ms_since_boot(get_absolute_time()));

        // The paint runs on every page, so notes that come during calibration or the FM-1's screen still land. Off the
        // landscape it steps ten times a second and isn't drawn, which leaves the time between steps to touch.
        uint64_t t0 = time_us_64();
        flash_tick(to_ms_since_boot(get_absolute_time()));
        const bool land_drawn = screen == SCR_LAND && pf_shown < 0;
#ifdef VIZ_HDMI
        // (test 25) the big screen is still watching; but an install onto an FM-1 keeps the time it had
        // (test 26) and so does a card lent to the Mac: thirty steps a second left 5 ms in 33 to answer its reads, the
        // card came over at about 100 KB a second and the Mac gave up mounting it
        const uint32_t away_us = (screen == SCR_FW || msc_lent()) ? 100000 : 33333;
#else
        const uint32_t away_us = 100000;
#endif
        if (land_drawn || t0 - last_us >= away_us) {
            float dt = (float)(t0 - last_us) / 16666.7f;
            last_us = t0;
            // After a stall, one big step rather than a jump. Test 2 capped it at 6 frames, which slowed the paint
            // below 10 frames a second; 15 holds it to real time down to 4.
            if (dt > 15) dt = 15;
            if (dt < 0.05f) dt = 0.05f;
            if (demo) demo_tick(t0);
            land_set_bpm((float)bpm_now());
            pump();   // the first of the list's runs, before the step's first row
            land_step(dt);
#ifdef VIZ_HDMI
            // (test 25) Off the landscape nothing else works the colours out, and the HDMI picture is made from
            // them. The tiles it marks aren't sent: coming back to the landscape redraws it all (show_land).
            if (!land_drawn) (void)land_prepare(false);
#endif
        }

        // (test 8) Leaving PERFORM, AISLING lets go every effect a CC holds (ui.c's perf_set): so does the box.
        if (perf_view_was == PERF_VIEW && fm1.view != PERF_VIEW) perf_gone(&pf), status_due = true;
        perf_view_was = fm1.view;
        pf.amounts = fw_amounts > 0;   // (test 9)
        {   // (test 13) no answer for 3 seconds: not AISLING; and a guest's notes held too long are let go
            uint32_t now = to_ms_since_boot(get_absolute_time());
            if (guest_tick(&gu, now)) who_changed();
            for (int n; (n = guest_expire(&gu, now)) >= 0;) land_note_off((uint8_t)guest_layer(&gu, 0, (uint8_t)n), (uint8_t)n);
        }

        if (screen != SCR_LAND) {
            period_t0 = time_us_64();
            period_frames = 0;
            if (screen == SCR_FM1) {   // drawn as soon as it changes: a knob turned shows straight away
                uint32_t now = to_ms_since_boot(get_absolute_time());
                where_tick(now);
                fm1scr_tick(&fm1, now);
                knobctl_tick(&kc, &fm1, now);   // (test 7) the FM-1's answers to the knobs, and what's shown sent
                if (guest_page(&gu)) guest_draw(&gu);   // (test 13) another firmware: what it says, as text
                else if (pf_shown < 0) fm1scr_draw(&fm1, fm1_mounted ? (n_answered ? 2 : 1) : 0, now);
                if (strip_dirty) {
                    strip_dirty = false;
                    draw_strip();
                }
                if (status_due || now - status_ms >= 500) {
                    status_due = false;
                    status_ms = now;
                    draw_status(-1);
                }
            } else if (screen == SCR_DESK) {   // (test 31) what has changed, ten times a second
                uint32_t now = to_ms_since_boot(get_absolute_time());
                if (now - desk_tick_ms >= DESK_TICK_MS) desk_tick_ms = now, desk_tick(now);
            } else if (screen == SCR_FX || screen == SCR_XY) {   // (test 8) drawn as they change
                uint32_t now = to_ms_since_boot(get_absolute_time());
                if (screen == SCR_FX && gpage()) gctl_draw(&gc);   // (test 29)
                else if (screen == SCR_FX) perf_fx_draw(&pf);
                else perf_xy_draw(&pf);
                if (strip_dirty) {
                    strip_dirty = false;
                    draw_strip();
                }
                if (status_due || now - status_ms >= 500) {
                    status_due = false;
                    status_ms = now;
                    draw_status(-1);
                }
            }
        } else if (pf_shown >= 0) {   // a flash over the landscape: the paint steps (above), nothing of it is sent
            period_t0 = time_us_64();
            period_frames = 0;
            if (strip_dirty) {
                strip_dirty = false;
                draw_strip();
            }
            if (status_due) {
                status_due = false;
                draw_status(fps_shown);
            }
        } else {
            uint64_t t1 = time_us_64();
            last_tiles = (uint32_t)land_prepare(force_redraw);
            force_redraw = false;
            uint64_t t15 = time_us_64();
            uint32_t waited = finish_runs();
            take_runs();
            uint64_t t2 = time_us_64();

            frames++;
            period_frames++;
            tiles_sum += last_tiles;
            step_us_sum += (uint32_t)(t1 - t0);
            prep_us_sum += (uint32_t)(t15 - t1);
            rest_us_sum += (uint32_t)(t2 - t15);
            wait_us_sum += waited;
            render_us_sum += render_us;
            render_us = 0;

            if (strip_dirty) {
                strip_dirty = false;
                draw_strip();
            }
            if (t2 - period_t0 >= 500000 || status_due) {
                if (t2 - period_t0 >= 500000) {
                    fps_shown = (int)((period_frames * 1000000ull + (t2 - period_t0) / 2) / (t2 - period_t0));
                    cache_look(t2 - period_t0);   // (test 28)
                    period_frames = 0;
                    period_t0 = t2;
                }
                status_due = false;
                draw_status(fps_shown);
            }
            // Averages over the last few seconds, for the snapshot.
            if (frames >= 64) {
                frames /= 2; tiles_sum /= 2; step_us_sum /= 2; prep_us_sum /= 2; rest_us_sum /= 2;
                wait_us_sum /= 2; render_us_sum /= 2;
            }
        }
        if (want_screen >= 0) {   // a tap: between frames
            int w = want_screen;
            want_screen = -1;
            if (w == SCR_CAL) show_cal();
            else if (w == SCR_CARD) show_card();
            else if (w == SCR_DESK) show_desk();   // (test 31)
            else if (w == SCR_FM1) show_fm1();
            else if (w == SCR_FX || w == SCR_XY) show_perf(w);
            else show_land();
        }

        if (log_open && !snapshot_sent) {
            log_snapshot(fps_shown);
            snapshot_sent = true;
        }
        if (!log_open) snapshot_sent = false;

        tud_cdc_write_flush();

        if (reboot_asked && time_reached(reboot_at)) {
            rec_end("rebooting");   // (test 28)
            lcd_push_wait();
            lcd_text(0, STATUS_Y + 2, "REBOOTING INTO THE BOOTLOADER", 1, C_ORANGE, C_BLACK);
            sleep_ms(50);
            reset_usb_boot(0, 0);
        }
    }
}
