// (test 29) What the box does for a firmware that isn't AISLING, from a text file on the card (2026-12-02, Stephen:
// "could it be made to be compatible with any Firmware? If people included a config?").
//
// Test 13 taught the box to tell AISLING from anything else (guest.h), and since then it sends another firmware
// nothing but the screen reader's HELLO and WHERE: its pieces, knobs, effects and pad are AISLING's CCs, which to
// another firmware are someone else's controls turned at random. A profile says what that firmware's controls are,
// so the box can turn them. One file a firmware, in the card's PROFILES folder, any name ending .TXT:
//
//   match = ZODIAC            the start of the name the firmware gives itself (any case); up to 4 match lines
//   match = silent            ... or: for a firmware that doesn't answer the HELLO at all. With more than one
//                             silent profile, a tap on the firmware's name (its page's top row) tries the next,
//                             and SETTINGS.TXT's silent_profile keeps the one chosen
//   name = SLOOP              what the box calls it (the first match if not said; a silent one has no other name)
//   channel = 1               the MIDI channel the box sends on, 1-16 (1 if not said)
//   layer 1 = drone           channel 1's notes paint the drone (drone, sequence, lead, sequence2); a channel
//                             not named paints by pitch, as test 13's
//   piece 1 = ARIES, pc 0     the strip's cells, 1-8: a name and the program change a tap sends,
//   piece 2 = FILL, cc 64 127 ... or a CC and its value
//   knob 1 = CUTOFF, cc 74    the controls page's knobs, 1-4: a sideways drag sends the CC 0-127
//   knob 2 = RES, cc 71, start 0       where it starts before anything is sent (64 if not said)
//   knob 3 = FOG, cc 20, follow, show 100
//                             (test 30) follow: the firmware's own CC N back (on the profile's channel) moves the
//                             fader, so it stays where the FM-1's knob is; show N: the value shown 0-N, as the
//                             firmware shows it (0-127 if not said)
//   names from reader = HOME  (test 30) the knobs' names from the screen reader: when it says "HOME. A. B. C. D",
//                             A-D are knobs 1-4's names, and "<name> <value>" puts the firmware's own value on one
//   theme = background #101820, text #F3EAD7, accent #FF5F1F, fader #2A2230
//                             (test 30) the controls page's colours (any of the four; the box's own if not said)
//   effect 1 = DELAY, cc 80   the controls page's switches, 1-10: a tap sends 127 (on), a second tap 0 (off)
//   effect 2 = HOLD, cc 64, on 100, off 0
//   pad across = CUTOFF, cc 74   the landscape dragged sideways ...
//   pad up = RES, cc 71          ... and up and down, 0-127 each, as AISLING's pad is
//
// '#' starts a note. Numbers are as the firmware's manual writes them (channels and items from 1, CCs and program
// changes from 0). A line the box can't use is counted and the first one logged; the rest of the file still counts.
//
// The parser and the matching are pure (the host checks build them); profile_find reads the card with FatFs.
#ifndef VIZ_PROFILE_H_INCLUDED
#define VIZ_PROFILE_H_INCLUDED
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PROF_DIR      "PROFILES"
#define PROF_MAX      3072   // the most of a file read: into settings.c's buffer (SETTINGS_MAX), lent
#define PROF_MATCHES  4
#define PROF_PIECES   8      // the strip's cells
#define PROF_KNOBS    4
#define PROF_FX       10     // the controls page's switches (its last two cells are ALL OFF and LANDSCAPE)
#define PROF_LABEL    16     // a name, at most this many characters (longer is cut)
#define PROF_NAME     24     // a match, as guest_t's name

enum { PROF_PITCH = -1 };    // layer[ch]: by pitch (land.c's layers are 0 drone, 1 sequence, 2 lead, 3 sequence 2)
enum { PP_NONE, PP_PC, PP_CC };

typedef struct {
    char label[PROF_LABEL + 1];
    uint8_t kind;            // PP_PC or PP_CC (PP_NONE: an empty cell)
    uint8_t num, val;        // the program change; or the CC and its value
} prof_piece_t;

typedef struct {
    char label[PROF_LABEL + 1];
    bool set;
    uint8_t cc, start;       // knobs: start; effects use on/off below
    uint8_t on, off;
    bool follow;             // (test 30) knobs: the firmware's CC back moves it
    uint16_t show;           // (test 30) knobs: shown 0-show (0: as sent, 0-127)
} prof_ctl_t;

// (test 30) theme's colours, 0xRRGGBB, each only if its bit is in theme_set
enum { PT_BG, PT_TEXT, PT_ACCENT, PT_FADER, PT_N };

typedef struct {
    char file[16];                       // the file it came from, as the card names it ("" from text)
    char name[PROF_NAME];                // its name line ("" if none)
    char match[PROF_MATCHES][PROF_NAME];
    uint8_t n_match;
    bool silent;                         // matches a firmware that doesn't answer
    uint8_t channel;                     // 0-15
    int8_t layer[16];                    // by MIDI channel: 0-3, or PROF_PITCH
    prof_piece_t piece[PROF_PIECES];
    uint8_t n_piece;                     // the last piece given (cells before it may be empty)
    prof_ctl_t knob[PROF_KNOBS];
    uint8_t n_knob;
    prof_ctl_t fx[PROF_FX];
    uint8_t n_fx;
    prof_ctl_t pad[2];                   // across, up
    char names_from[PROF_LABEL + 1];     // (test 30) the reader's word before the knobs' names ("": none)
    uint32_t theme[PT_N];                // (test 30)
    uint8_t theme_set;                   // bit PT_*: that colour given
} profile_t;

typedef struct {
    int bad;              // lines that couldn't be used (a value that isn't one, no '=', a number out of range)
    int unknown;          // names that aren't the profile's
    bool cut;             // the file was longer than PROF_MAX
    int first_line;       // the first bad or unknown line (0: none)
    char first[64];       // and what was wrong with it
} prof_report_t;

void profile_clear(profile_t *p);
// The text into *p (cleared first). Returns true if it can be used: at least one match line.
bool profile_parse(const char *text, size_t len, profile_t *p, prof_report_t *r);
// Does p fit this firmware? name: what it called itself ("" for a silent one).
bool profile_matches(const profile_t *p, const char *name, bool silent);
// Has it anything for the controls page (a knob or an effect)? Anything for the pad?
bool profile_has_page(const profile_t *p);
bool profile_has_pad(const profile_t *p);
// What the box calls it: its name line, else its first match, else "".
const char *profile_name(const profile_t *p);
// A one-line account for the log: "4 pieces, 2 knobs, 3 effects, the pad, 2 layers".
void profile_describe(const profile_t *p, char *out, size_t n);
// The layer name ("drone" ...) for a layer number, for the log.
const char *profile_layer_name(int layer);

// On the card FatFs has mounted: a file in PROFILES that matches, in the order the folder lists them. want ("" or
// NULL: none): the file wanted (its name, any case); next: the match after want rather than want itself. The first
// match when want isn't one (or next runs off the end). 1 found (into *p and *r; *r is that file's), 0 none matches
// (or no folder), -1 the folder couldn't be read.
typedef struct {
    int seen;        // .TXT files looked at
    int unusable;    // ... with no match line
    int matches;     // ... that fit this firmware
} prof_scan_t;
int profile_find(const char *name, bool silent, const char *want, bool next, profile_t *p, prof_report_t *r,
                 prof_scan_t *sc);
const char *profile_error(void);

#endif
