// Test 30's host checks (test 29's, with the faders, following, the reader's names and the theme): profile.c (the parser, the matching, and profile_find on card images made by hdiutil),
// gctl.c (the controls page and the pad, with no drawing: GCTL_NO_LCD) and settings.c's silent_profile line.
//   check30 PROFILES-FOLDER FAT16-IMAGE FAT32-IMAGE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ff.h"
#include "diskio.h"
#include "profile.h"
#include "gctl.h"
#include "settings.h"

static int fails;
#define OK(x) do { if (!(x)) { fails++; printf("FAIL: line %d: %s\n", __LINE__, #x); } } while (0)
#define SAME(a, b) do { const char *a_ = (a), *b_ = (b); if (strcmp(a_, b_)) { fails++; \
    printf("FAIL: line %d: %s is \"%s\", not \"%s\"\n", __LINE__, #a, a_, b_); } } while (0)

// ---------------------------------------------------------------- a card in memory
static uint8_t *card;
static uint32_t sectors;
static bool gone;
DSTATUS disk_status(BYTE d) { return gone ? STA_NOINIT : 0; }
DSTATUS disk_initialize(BYTE d) { return disk_status(d); }
DRESULT disk_read(BYTE d, BYTE *b, LBA_t s, UINT n) {
    if (gone || s + n > sectors) return RES_ERROR;
    memcpy(b, card + (size_t)s * 512, (size_t)n * 512);
    return RES_OK;
}
DRESULT disk_write(BYTE d, const BYTE *b, LBA_t s, UINT n) {
    if (gone || s + n > sectors) return RES_ERROR;
    memcpy(card + (size_t)s * 512, b, (size_t)n * 512);
    return RES_OK;
}
DRESULT disk_ioctl(BYTE d, BYTE c, void *b) { return gone ? RES_ERROR : RES_OK; }

static void load_image(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf("FAIL: can't read %s\n", path); exit(1); }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    free(card);
    card = malloc((size_t)n);
    if (fread(card, 1, (size_t)n, f) != (size_t)n) exit(1);
    fclose(f);
    sectors = (uint32_t)(n / 512);
    gone = false;
}

static char *slurp(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb");
    if (!f) { printf("FAIL: can't read %s\n", path); exit(1); }
    static char b[8192];
    *len = fread(b, 1, sizeof b - 1, f);
    b[*len] = 0;
    fclose(f);
    return b;
}

static void put(const char *path, const char *text) {
    FIL f;
    UINT done;
    OK(f_open(&f, path, FA_WRITE | FA_CREATE_ALWAYS) == FR_OK);
    OK(f_write(&f, text, (UINT)strlen(text), &done) == FR_OK && done == strlen(text));
    OK(f_close(&f) == FR_OK);
}

// ---------------------------------------------------------------- the parser
static void the_shipped(const char *dir) {
    char path[512];
    size_t len;
    profile_t p;
    prof_report_t r;
    snprintf(path, sizeof path, "%s/ZODIAC.TXT", dir);
    char *t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut);
    SAME(profile_name(&p), "ZODIAC");
    OK(profile_matches(&p, "ZODIAC 1.0.0", false) && profile_matches(&p, "zodiac", false));
    OK(!profile_matches(&p, "AISLING 1.8", false) && !profile_matches(&p, "", true));
    OK(p.channel == 0 && p.n_piece == 8);
    static const char *const SIGNS[8] = {"ARIES", "TAURUS", "GEMINI", "CANCER", "LEO", "VIRGO", "LIBRA", "SCORPIO"};
    for (int i = 0; i < 8; i++) {
        SAME(p.piece[i].label, SIGNS[i]);
        OK(p.piece[i].kind == PP_PC && p.piece[i].num == i);
    }
    OK(!profile_has_page(&p) && !profile_has_pad(&p));
    char d[180];
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 8 pieces, 0 knobs, 0 effects, no pad, 0 layers by channel");

    // (test 30) H1.TXT: the faders following h1's knobs, named by it, shown 0-100, in its own colours
    snprintf(path, sizeof path, "%s/H1.TXT", dir);
    t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut && len <= PROF_MAX);
    SAME(profile_name(&p), "HANDY-1");
    OK(profile_matches(&p, "h1", false) && !profile_matches(&p, "", true));
    SAME(p.names_from, "HOME");
    for (int i = 0; i < 4; i++) OK(p.knob[i].set && p.knob[i].cc == 20 + i && p.knob[i].follow && p.knob[i].show == 100);
    OK(p.pad[0].cc == 20 && p.pad[1].cc == 21 && p.n_fx == 0 && !p.fx[0].set);
    OK(p.theme_set == 0xF);
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 0 pieces, 4 knobs, 0 effects, the pad both ways, 0 layers by channel, 4 following, "
            "names from the reader (HOME), a theme");

    // (test 30) SLOOP.TXT: silent, the selected track's CCs on channel 4, the tracks' channels as layers
    snprintf(path, sizeof path, "%s/SLOOP.TXT", dir);
    t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut && len <= PROF_MAX);
    SAME(profile_name(&p), "SLOOP");
    OK(profile_matches(&p, "", true) && !profile_matches(&p, "h1", false));
    OK(p.channel == 3 && !p.names_from[0] && p.n_fx == 0 && p.theme_set == 0xF);
    OK(p.knob[0].cc == 74 && p.knob[0].start == 64 && p.knob[1].cc == 71 && p.knob[2].cc == 91 && p.knob[3].cc == 94);
    for (int i = 0; i < 4; i++) OK(p.knob[i].set && !p.knob[i].follow);
    OK(p.pad[0].cc == 74 && p.pad[1].cc == 91);
    OK(p.layer[0] == 0 && p.layer[1] == 3 && p.layer[2] == 2 && p.layer[9] == 1 && p.layer[3] == PROF_PITCH);
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 4, 0 pieces, 4 knobs, 0 effects, the pad both ways, 4 layers by channel, a theme");

    // (test 30) JIANT.TXT: silent, track 2's channel, the post filter, drive and sustain; the pad on E1 / E2
    snprintf(path, sizeof path, "%s/JIANT.TXT", dir);
    t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut && len <= PROF_MAX);
    SAME(profile_name(&p), "JIANT");
    OK(profile_matches(&p, "", true) && p.channel == 1 && p.n_fx == 0 && p.theme_set == 0xF);
    OK(p.knob[0].cc == 102 && p.knob[0].start == 127 && p.knob[3].cc == 105 && p.knob[3].start == 90);
    for (int i = 0; i < 4; i++) OK(p.knob[i].set && !p.knob[i].follow && p.knob[i].cc == 102 + i);
    OK(p.pad[0].cc == 16 && p.pad[1].cc == 17);
    OK(p.layer[0] == 1 && p.layer[1] == 2 && p.layer[3] == 0 && p.layer[5] == 3 && p.layer[6] == PROF_PITCH);
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 2, 0 pieces, 4 knobs, 0 effects, the pad both ways, 6 layers by channel, a theme");

    // (test 30) BAUDGIRL.TXT: silent, channel 1, her first eight presets, her MIDI CC bank following (Send CC)
    snprintf(path, sizeof path, "%s/BAUDGIRL.TXT", dir);
    t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut && len <= PROF_MAX);
    SAME(profile_name(&p), "BAUD GIRL");
    OK(profile_matches(&p, "", true) && p.channel == 0 && p.n_fx == 0 && p.theme_set == 0xF && p.n_piece == 8);
    for (int i = 0; i < 8; i++) OK(p.piece[i].kind == PP_PC && p.piece[i].num == i);
    static const uint8_t bg_cc[4] = { 74, 71, 73, 72 };
    for (int i = 0; i < 4; i++) OK(p.knob[i].set && p.knob[i].follow && p.knob[i].cc == bg_cc[i]);
    OK(p.pad[0].cc == 74 && p.pad[1].cc == 71);
    for (int c = 0; c < 16; c++) OK(p.layer[c] == PROF_PITCH);
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 8 pieces, 4 knobs, 0 effects, the pad both ways, 0 layers by channel, 4 following, a theme");

    // (test 30) FMINI.TXT: silent, channel 1, eight presets, its own CC list's filter and mod mix, five switches
    snprintf(path, sizeof path, "%s/FMINI.TXT", dir);
    t = slurp(path, &len);
    OK(profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0 && !r.cut && len <= PROF_MAX);
    SAME(profile_name(&p), "FMINI-1");
    OK(profile_matches(&p, "", true) && p.channel == 0 && p.n_fx == 5 && p.theme_set == 0xF && p.n_piece == 8);
    for (int i = 0; i < 8; i++) OK(p.piece[i].kind == PP_PC && p.piece[i].num == i);
    static const uint8_t fm_cc[4] = { 74, 71, 44, 21 };
    for (int i = 0; i < 4; i++) OK(p.knob[i].set && !p.knob[i].follow && p.knob[i].cc == fm_cc[i]);
    static const uint8_t fm_sw[5] = { 23, 24, 25, 26, 72 };
    for (int i = 0; i < 5; i++) OK(p.fx[i].set && p.fx[i].cc == fm_sw[i] && p.fx[i].on == 127 && p.fx[i].off == 0);
    OK(p.pad[0].cc == 74 && p.pad[1].cc == 22);
    for (int c = 0; c < 16; c++) OK(p.layer[c] == PROF_PITCH);
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 8 pieces, 4 knobs, 5 effects, the pad both ways, 0 layers by channel, a theme");

    // (test 30) the other hub firmwares' profiles, each from its own source: file, name, channel, pieces (pc 0..n-1),
    // effects, the four knobs' CCs (0: none) and which follow, the pad, and the description
    static const struct {
        const char *file, *name;
        uint8_t ch, n_piece, n_fx, cc[4], follow, pad[2];
        const char *desc;
    } hub[] = {
        { "CHORALRT.TXT", "CHORALROOT", 0, 8, 0, { 74, 71, 77, 91 }, 0xF, { 74, 76 }, 
          "channel 1, 8 pieces, 4 knobs, 0 effects, the pad both ways, 3 layers by channel, 4 following, a theme" },
        { "CORALFLW.TXT", "CORALFLOWER", 0, 0, 2, { 1, 11, 2, 5 }, 0x0, { 1, 2 }, 
          "channel 1, 0 pieces, 4 knobs, 2 effects, the pad both ways, 4 layers by channel, a theme" },
        { "FELUCCA.TXT", "FELUCCA", 0, 8, 0, { 74, 71, 94, 91 }, 0x0, { 10, 75 }, 
          "channel 1, 8 pieces, 4 knobs, 0 effects, the pad both ways, 4 layers by channel, a theme" },
        { "X0X.TXT", "X0X", 1, 0, 1, { 16, 17, 18, 19 }, 0xF, { 20, 22 }, 
          "channel 2, 0 pieces, 4 knobs, 1 effect, the pad both ways, 4 layers by channel, 4 following, a theme" },
        { "DINGHY.TXT", "DINGHY", 0, 0, 1, { 7, 1, 0, 0 }, 0x1, { 1, 7 }, 
          "channel 1, 0 pieces, 2 knobs, 1 effect, the pad both ways, 0 layers by channel, 1 following, a theme" },
        { "B3ORGAN.TXT", "B3 ORGAN", 0, 8, 6, { 11, 1, 93, 91 }, 0x0, { 1, 11 }, 
          "channel 1, 8 pieces, 4 knobs, 6 effects, the pad both ways, 0 layers by channel, a theme" },
        { "DOCK.TXT", "FM1-DOCK", 0, 8, 1, { 74, 71, 73, 72 }, 0xF, { 74, 1 }, 
          "channel 1, 8 pieces, 4 knobs, 1 effect, the pad both ways, 0 layers by channel, 4 following, a theme" },
    };
    for (size_t h = 0; h < sizeof hub / sizeof hub[0]; h++) {
        snprintf(path, sizeof path, "%s/%s", dir, hub[h].file);
        t = slurp(path, &len);
        OK(profile_parse(t, len, &p, &r));
        if (r.bad || r.unknown || r.cut) printf("FAIL: %s: %d bad, %d unknown, line %d: %s\n", hub[h].file, r.bad,
                                                r.unknown, r.first_line, r.first), fails++;
        OK(len <= PROF_MAX);
        SAME(profile_name(&p), hub[h].name);
        OK(profile_matches(&p, "", true) && p.channel == hub[h].ch && p.theme_set == 0xF);
        OK(p.n_piece == hub[h].n_piece && p.n_fx == hub[h].n_fx);
        for (int i = 0; i < hub[h].n_piece; i++) OK(p.piece[i].kind == PP_PC && p.piece[i].num == i);
        for (int i = 0; i < hub[h].n_fx; i++) OK(p.fx[i].set && p.fx[i].on == 127 && p.fx[i].off == 0);
        for (int i = 0; i < 4; i++) {
            OK(p.knob[i].set == (hub[h].cc[i] != 0));
            if (hub[h].cc[i]) OK(p.knob[i].cc == hub[h].cc[i] && p.knob[i].follow == ((hub[h].follow >> i) & 1));
        }
        OK(p.pad[0].cc == hub[h].pad[0] && p.pad[1].cc == hub[h].pad[1]);
        profile_describe(&p, d, sizeof d);
        SAME(d, hub[h].desc);
    }

    // The template: every line a note, so nothing is used from it and nothing is wrong with it.
    snprintf(path, sizeof path, "%s/TEMPLATE.TXT", dir);
    t = slurp(path, &len);
    OK(!profile_parse(t, len, &p, &r));
    OK(r.bad == 0 && r.unknown == 0);
    // ... and with every '#' at a line's start taken off, its examples are a good profile.
    static char un[8192];
    size_t m = 0;
    int examples = 0;
    for (size_t i = 0; i < len; i++) {
        bool start = i == 0 || t[i - 1] == '\n';
        if (start && t[i] == '#' && i + 1 < len && t[i + 1] != ' ' && t[i + 1] != '\n' && t[i + 1] != '#') {
            examples++;
            continue;
        }
        if (start && t[i] == '#') {   // a note stays a note
            while (i < len && t[i] != '\n') i++;
            if (i < len) un[m++] = '\n';
            continue;
        }
        un[m++] = t[i];
    }
    OK(examples >= 10);
    bool ok = profile_parse(un, m, &p, &r);
    OK(ok);
    if (r.bad || r.unknown) printf("FAIL: the template's examples: %d bad, %d unknown, line %d: %s\n", r.bad,
                                   r.unknown, r.first_line, r.first), fails++;
    OK(profile_has_page(&p) && profile_has_pad(&p));
    OK(p.knob[2].follow && p.knob[2].show == 100 && p.names_from[0] && p.theme_set == 0xF);   // (test 30)
}

static void the_parser(void) {
    profile_t p;
    prof_report_t r;
    const char *t =
        "\xEF\xBB\xBF# a note\r\n"
        "match = SLOOP   \r\n"                      // 2
        "Match=sloop-x # a second, a note after\n"   // 3
        "match = silent\n"                           // 4
        "name = Sloop Synth\n"                       // 5
        "channel = 10\n"                             // 6
        "layer  2 = lead\n"                          // 7
        "layer 3 = Fields\n"                         // 8
        "layer 4 = pitch\n"                          // 9
        "piece 1 = ONE, pc 0\n"                      // 10
        "piece 3 = FILL, cc 64 127\n"                // 11
        "knob 1 = CUTOFF, cc 74\n"                   // 12
        "knob\t4 = RES, cc 71, start 0\n"            // 13
        "effect 1 = DELAY, cc 80\n"                  // 14
        "effect 10 = HOLD, cc 64, on 100, off 3\n"   // 15
        "pad across = CUTOFF, cc 74\n"               // 16
        "pad   up = RES, cc 71, start 5\n"           // 17
        "channel = 17\n"                             // 18 bad (first)
        "knob 5 = X, cc 1\n"                         // 19 bad
        "piece 2 = X\n"                              // 20 bad
        "piece 2 = X, pc 128\n"                      // 21 bad
        "piece 2 = X, pc 1, more\n"                  // 22 bad
        "effect 2 = X, cc 1, start 3\n"              // 23 bad: start is a knob's
        "knob 2 = X, cc 1, on 3\n"                   // 24 bad: on is an effect's
        "knob 3 = , cc 1\n"                          // 25 bad
        "layer 2 = sky2\n"                           // 26 bad
        "colour = red\n"                             // 27 unknown
        "just words\n"                               // 28 bad
        "match = A\nmatch = B\nmatch = C\n"          // 29-31: the 5th is bad
        "   \t\n"
        "effect 3 = X, cc 99";                       // 33: no newline at the end
    OK(profile_parse(t, strlen(t), &p, &r));
    OK(r.first_line == 18);
    if (r.bad != 11 || r.unknown != 1) printf("FAIL: %d bad, %d unknown (11, 1 wanted)\n", r.bad, r.unknown), fails++;
    OK(strstr(r.first, "channel") != NULL);
    OK(p.n_match == 4 && p.silent);
    SAME(p.match[0], "SLOOP");
    SAME(p.match[1], "sloop-x");
    SAME(p.match[3], "B");
    SAME(profile_name(&p), "Sloop Synth");
    OK(p.channel == 9);
    OK(p.layer[1] == 2 && p.layer[2] == 1 && p.layer[3] == PROF_PITCH && p.layer[0] == PROF_PITCH);
    OK(p.n_piece == 3 && p.piece[1].kind == PP_NONE);
    OK(p.piece[0].kind == PP_PC && p.piece[0].num == 0);
    OK(p.piece[2].kind == PP_CC && p.piece[2].num == 64 && p.piece[2].val == 127);
    OK(p.knob[0].set && p.knob[0].cc == 74 && p.knob[0].start == 64);
    OK(p.knob[3].set && p.knob[3].cc == 71 && p.knob[3].start == 0 && !p.knob[1].set && !p.knob[2].set);
    OK(p.n_knob == 4);
    OK(p.fx[0].set && p.fx[0].cc == 80 && p.fx[0].on == 127 && p.fx[0].off == 0);
    OK(p.fx[9].set && p.fx[9].on == 100 && p.fx[9].off == 3 && !p.fx[1].set);
    OK(p.fx[2].set && p.fx[2].cc == 99 && p.n_fx == 10);
    OK(p.pad[0].set && p.pad[0].cc == 74 && p.pad[1].set && p.pad[1].start == 5);
    char d[120];
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 10, 2 pieces, 2 knobs, 3 effects, the pad both ways, 2 layers by channel");

    OK(profile_matches(&p, "SLOOP 2.1", false) && profile_matches(&p, "Sloop", false));
    OK(profile_matches(&p, "", true));
    OK(profile_matches(&p, "b", false));   // a match is the start of the name
    OK(!profile_matches(&p, "SLOO", false) && !profile_matches(&p, "ZODIAC", false));

    // a silent-only profile fits no named firmware, and a named one no silent firmware
    const char *s = "match = silent\nname = Baud Girl\n";
    OK(profile_parse(s, strlen(s), &p, &r));
    OK(profile_matches(&p, NULL, true) && !profile_matches(&p, "BAUD GIRL", false) && !profile_matches(&p, "", false));
    SAME(profile_name(&p), "Baud Girl");
    s = "match = JIANT\n";
    OK(profile_parse(s, strlen(s), &p, &r));
    OK(!profile_matches(&p, "", true) && profile_matches(&p, "jiant fm", false));
    SAME(profile_name(&p), "JIANT");
    // nothing to match: not used, whatever else it has
    s = "name = X\nknob 1 = A, cc 1\n";
    OK(!profile_parse(s, strlen(s), &p, &r));
    // a long name is cut, not run over
    s = "match = ABCDEFGHIJKLMNOPQRSTUVWXYZ0123\npiece 1 = ABCDEFGHIJKLMNOPQRSTUVWXYZ, pc 1\n";
    OK(profile_parse(s, strlen(s), &p, &r));
    OK(strlen(p.match[0]) == PROF_NAME - 1 && strlen(p.piece[0].label) == PROF_LABEL);
}

// ---------------------------------------------------------------- the controls page (test 30: faders)
static void the_page(void) {
    profile_t p;
    prof_report_t r;
    const char *t = "match = X\nknob 1 = A, cc 74\nknob 3 = C, cc 71, start 10\n"
                    "effect 1 = E1, cc 80\neffect 4 = E4, cc 64, on 100, off 5\neffect 7 = E7, cc 90\npad up = U, cc 75\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_t g;
    uint8_t cc;
    gctl_init(&g, &p);
    OK(g.knob[0] == 64 && g.knob[2] == 10 && g.knob[1] == 64);
    OK(gctl_slot(&g, GS_KNOB + 0, &cc) && cc == 74);
    OK(!gctl_slot(&g, GS_KNOB + 1, &cc));
    OK(gctl_slot(&g, GS_FX + 3, &cc) && cc == 64);
    OK(gctl_slot(&g, GS_PAD + 1, &cc) && cc == 75 && !gctl_slot(&g, GS_PAD + 0, &cc));
    // three effects and ALL OFF: one row of four along the bottom, the faders above it
    OK(g.n_cell == 4 && g.n_row == 1 && g.fader_h == GC_PAGE_H - GC_ROW1_H);
    int fh = g.fader_h, ry = fh + GC_ROW1_H / 2;
    OK(gctl_knob_at(&g, 0, 0) == 0 && gctl_knob_at(&g, UI_W - 1, fh - 1) == 3 && gctl_knob_at(&g, UI_W, 40) == -1);
    OK(gctl_knob_at(&g, 10, fh) == -1 && gctl_knob_at(&g, 10, -1) == -1);
    OK(gctl_cell_at(&g, 0, fh) == 0 && gctl_cell_at(&g, 116, ry) == 3 && gctl_cell_at(&g, 2 * 116, ry) == 6);
    OK(gctl_cell_at(&g, UI_W - 1, GC_PAGE_H - 1) == GC_ALLOFF);
    OK(gctl_cell_at(&g, 10, fh - 1) == -1 && gctl_cell_at(&g, 10, GC_PAGE_H) == -1 && gctl_cell_at(&g, UI_W, ry) == -1);
    int x, y, w, h;
    OK(gctl_cell_rect(&g, 3, &x, &y, &w, &h) && x == 116 && y == fh && w == 116 && h == GC_ROW1_H);
    OK(!gctl_cell_rect(&g, 1, &x, &y, &w, &h));   // effect 2: not in the profile, not shown

    // fader 1 dragged: nothing until 8 up or down, then the track's length for 0-127, up is more
    int len = fh - GC_TRACK_T - GC_TRACK_B;
    gctl_touch(&g, 50, 150, true, true);
    gctl_touch(&g, 50, 145, false, true);
    OK(!g.due);
    gctl_touch(&g, 50, 142, false, true);   // the drag begins here: where it is, sent
    OK(g.due == 1u << (GS_KNOB + 0) && g.out[GS_KNOB + 0] == 64);
    g.due = 0;
    gctl_touch(&g, 80, 142, false, true);   // sideways: nothing (a fader goes up and down)
    gctl_touch(&g, 90, 142, false, true);
    OK(!g.due);
    gctl_touch(&g, 60, 102, false, true);   // 40 up
    OK(g.due == 1u << (GS_KNOB + 0) && g.out[GS_KNOB + 0] == 64 + 40 * 127 / len && g.knob[0] == g.out[GS_KNOB + 0]);
    g.due = 0;
    uint32_t gl = g.n_glitches;
    gctl_touch(&g, 50, 30, false, true);   // far: held till the next agrees
    OK(!g.due && g.n_glitches == gl + 1);
    gctl_touch(&g, 50, 97, false, true);   // back near: taken, the wild one dropped
    OK(g.due && g.out[GS_KNOB + 0] == 64 + 45 * 127 / len);
    g.due = 0;
    for (int yy = 97; yy >= -40; yy -= 30) gctl_touch(&g, 50, yy, false, true);
    OK(g.out[GS_KNOB + 0] == 127 && g.knob[0] == 127);
    for (int yy = -40; yy <= 271; yy += 30) gctl_touch(&g, 50, yy, false, true);   // and down past the bottom
    OK(g.out[GS_KNOB + 0] == 0 && g.knob[0] == 0);
    OK(gctl_release(&g, true, true) == GC_STAY);
    g.due = 0;
    // fader 2 has nothing: no drag, nothing sent
    gctl_touch(&g, 116 + 50, 150, true, true);
    for (int yy = 150; yy > 20; yy -= 20) gctl_touch(&g, 116 + 50, yy, false, true);
    OK(!g.due);
    gctl_release(&g, true, true);
    // fader 3 with no FM-1 to send to: refused, its value kept
    uint32_t ref = g.n_refused;
    gctl_touch(&g, 232 + 10, 150, true, false);
    for (int yy = 150; yy > 60; yy -= 20) gctl_touch(&g, 232 + 10, yy, false, false);
    OK(!g.due && g.knob[2] == 10 && g.n_refused > ref);
    gctl_release(&g, true, false);
    // a touch on a fader that ends on a switch is no tap
    gctl_touch(&g, 58, fh - 5, true, true);
    gctl_touch(&g, 58, ry, false, true);
    gctl_release(&g, true, true);
    OK(!g.on[0] && !g.due);

    // the effects: a tap on, a tap off; ALL OFF; a tap that slides off is nothing
    gctl_touch(&g, 58, ry, true, true);
    OK(gctl_release(&g, true, true) == GC_STAY);
    OK(g.on[0] && g.due == 1u << GS_FX && g.out[GS_FX] == 127);
    g.due = 0;
    gctl_touch(&g, 116 + 58, ry, true, true);
    gctl_release(&g, true, true);
    OK(g.on[3] && g.out[GS_FX + 3] == 100);
    g.due = 0;
    gctl_touch(&g, 116 + 58, ry, true, true);
    gctl_release(&g, true, true);
    OK(!g.on[3] && g.due == 1u << (GS_FX + 3) && g.out[GS_FX + 3] == 5);
    g.due = 0;
    gctl_touch(&g, 116 + 58, ry, true, true);   // effect 4 on again ...
    gctl_release(&g, true, true);
    g.due = 0;
    gctl_touch(&g, 58, ry, true, true);   // ... and a touch on effect 1 slid to effect 4: nothing
    gctl_touch(&g, 58 + 30, ry, false, true);
    gctl_touch(&g, 58 + 60, ry, false, true);
    gctl_touch(&g, 116 + 30, ry, false, true);
    gctl_release(&g, true, true);
    OK(!g.due && g.on[0]);
    gctl_touch(&g, 3 * 116 + 50, ry, true, true);   // ALL OFF
    OK(gctl_release(&g, true, true) == GC_STAY);
    OK(!g.on[0] && !g.on[3] && g.due == ((1u << GS_FX) | (1u << (GS_FX + 3))) && g.out[GS_FX] == 0 && g.out[GS_FX + 3] == 5);
    g.due = 0;
    // (no LANDSCAPE) a tap on the faders goes back to the picture: on a fader, on an empty one, with a little wobble
    gctl_touch(&g, 50, 150, true, true);
    OK(gctl_release(&g, true, true) == GC_GO_LAND && !g.due);
    gctl_touch(&g, 116 + 50, 150, true, true);
    gctl_touch(&g, 116 + 55, 154, false, true);
    OK(gctl_release(&g, true, true) == GC_GO_LAND && !g.due);
    gctl_touch(&g, 50, 150, true, true);   // a touch lost is no tap
    OK(gctl_release(&g, false, true) == GC_STAY);
    gctl_touch(&g, 50, 150, true, true);   // slid sideways on a fader: no tap, nothing sent
    gctl_touch(&g, 60, 150, false, true);
    gctl_touch(&g, 70, 150, false, true);
    OK(gctl_release(&g, true, true) == GC_STAY && !g.due);
    gctl_touch(&g, 2 * 116 + 50, ry, true, true);   // a switch's tap is no "back"
    OK(gctl_release(&g, true, true) == GC_STAY);
    gctl_touch(&g, 2 * 116 + 50, ry, true, true);
    gctl_release(&g, true, true);
    g.due = 0;
    gctl_touch(&g, 58, ry, true, false);   // no FM-1: refused
    ref = g.n_refused;
    gctl_release(&g, true, false);
    OK(!g.on[0] && !g.due && g.n_refused == ref + 1);
    gctl_touch(&g, 58, ry, true, true);   // a release that isn't good (the touch lost) is no tap
    gctl_release(&g, false, true);
    OK(!g.on[0] && !g.due);

    // the pad: only up is in this profile, 0 at the bottom, 127 at the top
    gctl_land_touch(&g, 200, 200, true, true);
    gctl_land_touch(&g, 205, 195, false, true);
    OK(!g.due);
    gctl_land_touch(&g, 200, 230, false, true);   // 30 down: a drag
    OK(g.due == 1u << (GS_PAD + 1) && g.out[GS_PAD + 1] == (41 * 127 + 135) / 271);
    g.due = 0;
    gctl_land_touch(&g, 220, 250, false, true);
    gctl_land_touch(&g, 240, 271, false, true);
    OK(g.out[GS_PAD + 1] == 0);
    for (int yy = 240; yy >= 0; yy -= 40) gctl_land_touch(&g, 240, yy, false, true);
    gctl_land_touch(&g, 240, 0, false, true);
    OK(g.out[GS_PAD + 1] == 127);
    gl = g.n_glitches;
    gctl_land_touch(&g, 240, 200, false, true);   // a jump: held ...
    OK(g.out[GS_PAD + 1] == 127 && g.n_glitches == gl + 1);
    gctl_land_touch(&g, 245, 205, false, true);   // ... and taken when the next agrees
    OK(g.out[GS_PAD + 1] == (66 * 127 + 135) / 271);
    OK(gctl_land_release(&g, true));
    OK(g.knob[2] == 10);   // the pad's CC is no knob's: no fader moved
    g.due = 0;
    gctl_land_touch(&g, 100, 100, true, true);   // a tap: not a drag, nothing sent
    gctl_land_touch(&g, 104, 102, false, true);
    OK(!gctl_land_release(&g, true) && !g.due);

    // unplugged: back to the starts, nothing on
    g.on[0] = true;
    gctl_reset(&g);
    OK(g.knob[0] == 64 && g.knob[2] == 10 && !g.on[0] && !g.knob_sent[0] && !g.due);
    // no profile: an empty page (no switches: the faders' places the whole page), nothing sent; a tap goes back
    gctl_init(&g, NULL);
    OK(!gctl_slot(&g, GS_KNOB, &cc) && g.n_cell == 0 && g.n_row == 0 && g.fader_h == GC_PAGE_H);
    OK(gctl_cell_at(&g, 10, ry) == -1 && gctl_cell_at(&g, 10, GC_PAGE_H - 1) == -1 && !gctl_cell_rect(&g, 0, &x, &y, &w, &h));
    gctl_touch(&g, 58, 100, true, true);
    for (int yy = 100; yy > 20; yy -= 20) gctl_touch(&g, 58, yy, false, true);
    OK(gctl_release(&g, true, true) == GC_STAY && !g.due);
    gctl_touch(&g, 58, GC_PAGE_H - 2, true, true);
    OK(gctl_release(&g, true, true) == GC_GO_LAND && !g.due);
    // one effect: no ALL OFF
    const char *t1 = "match = X\neffect 2 = E, cc 80\n";
    OK(profile_parse(t1, strlen(t1), &p, &r));
    gctl_init(&g, &p);
    OK(g.n_cell == 1 && g.n_row == 1 && gctl_cell_at(&g, UI_W - 1, ry) == 1);
}

// ---------------------------------------------------------------- (test 30) the switches in two rows
static void the_rows(void) {
    profile_t p;
    prof_report_t r;
    const char *t = "match = X\nknob 1 = A, cc 1\neffect 1 = E1, cc 80\neffect 2 = E2, cc 81\neffect 3 = E3, cc 82\n"
                    "effect 5 = E5, cc 84\neffect 9 = E9, cc 88\neffect 10 = E10, cc 89\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_t g;
    gctl_init(&g, &p);
    // six effects and ALL OFF: seven, in two rows of four, the eighth place empty
    OK(g.n_cell == 7 && g.n_row == 2 && g.fader_h == GC_PAGE_H - 2 * GC_ROW2_H);
    int fh = g.fader_h, r1 = fh + GC_ROW2_H / 2, r2 = fh + GC_ROW2_H + GC_ROW2_H / 2;
    OK(gctl_cell_at(&g, 10, r1) == 0 && gctl_cell_at(&g, 3 * 116 + 10, r1) == 4);
    OK(gctl_cell_at(&g, 10, r2) == 8 && gctl_cell_at(&g, 116 + 10, r2) == 9 && gctl_cell_at(&g, 232 + 10, r2) == GC_ALLOFF);
    OK(gctl_cell_at(&g, 3 * 116 + 10, r2) == -1);
    gctl_touch(&g, 3 * 116 + 10, r2, true, true);   // the empty place: nothing
    OK(gctl_release(&g, true, true) == GC_STAY && !g.due);
    gctl_touch(&g, 3 * 116 + 10, r1, true, true);   // effect 5, from where it is shown
    gctl_release(&g, true, true);
    OK(g.on[4] && g.due == 1u << (GS_FX + 4) && g.out[GS_FX + 4] == 127);
    // all ten and ALL OFF: two rows of six, the last place empty
    t = "match = X\neffect 1 = A, cc 1\neffect 2 = A, cc 1\neffect 3 = A, cc 1\neffect 4 = A, cc 1\n"
        "effect 5 = A, cc 1\neffect 6 = A, cc 1\neffect 7 = A, cc 1\neffect 8 = A, cc 1\neffect 9 = A, cc 1\n"
        "effect 10 = A, cc 1\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_init(&g, &p);
    OK(g.n_cell == 11 && g.n_row == 2);
    OK(gctl_cell_at(&g, UI_W - 1, r1) == 5 && gctl_cell_at(&g, 0, r2) == 6 && gctl_cell_at(&g, 4 * UI_W / 6 + 10, r2) == GC_ALLOFF);
    OK(gctl_cell_at(&g, UI_W - 1, r2) == -1);
    int x, y, w, h;
    OK(gctl_cell_rect(&g, GC_ALLOFF, &x, &y, &w, &h) && x + w == 5 * UI_W / 6 && y + h == GC_PAGE_H);
    // six: one row
    t = "match = X\neffect 1 = A, cc 1\neffect 2 = A, cc 1\neffect 3 = A, cc 1\neffect 4 = A, cc 1\n"
        "effect 5 = A, cc 1\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_init(&g, &p);
    OK(g.n_cell == 6 && g.n_row == 1);
}

// ---------------------------------------------------------------- (test 30) following, and the reader's names
static void the_firmware(void) {
    profile_t p;
    prof_report_t r;
    const char *t = "match = h1\nchannel = 2\nnames from reader = HOME\n"
                    "knob 1 = KNOB 1, cc 20, follow, show 100\nknob 2 = KNOB 2, cc 21, follow, show 100\n"
                    "knob 3 = KNOB 3, cc 22, show 100\nknob 4 = KNOB 4, cc 23, follow\n"
                    "pad across = KNOB 1, cc 20\n";
    OK(profile_parse(t, strlen(t), &p, &r) && r.bad == 0 && r.unknown == 0);
    gctl_t g;
    gctl_init(&g, &p);
    char v[16];
    // before anything: the profile's names, the starts, not known
    SAME(gctl_name(&g, 0), "KNOB 1");
    gctl_value(&g, 0, v, sizeof v);
    SAME(v, "50");   // 64 of 127, shown of 100 as h1 takes it: (64 * 100 + 63) / 127
    gctl_value(&g, 3, v, sizeof v);
    SAME(v, "64");   // no show: 0-127
    OK(!g.knob_sent[0]);

    // following: the CC on the profile's channel moves a following knob; another channel, CC or knob doesn't
    g.dirty = 0;
    OK(gctl_follow(&g, 1, 20, 127));
    OK(g.knob[0] == 127 && g.knob_sent[0] && !g.due && (g.dirty >> 12 & 1u));
    gctl_value(&g, 0, v, sizeof v);
    SAME(v, "100");
    OK(!gctl_follow(&g, 0, 21, 0) && g.knob[1] == 64);   // channel 1: not the profile's
    OK(!gctl_follow(&g, 1, 22, 0) && g.knob[2] == 64);   // knob 3 doesn't follow
    OK(!gctl_follow(&g, 1, 74, 0));
    OK(gctl_follow(&g, 1, 23, 5) && g.knob[3] == 5);
    gctl_value(&g, 0, v, sizeof v);
    // h1's own sums, both ways: its 0-100 out as (k * 127 + 50) / 100, back in as (v * 100 + 63) / 127
    for (int k = 0; k <= 100; k++) {
        gctl_follow(&g, 1, 20, (uint8_t)((k * 127 + 50) / 100));
        gctl_value(&g, 0, v, sizeof v);
        if (atoi(v) != k) { printf("FAIL: h1's %d shown as %s\n", k, v); fails++; break; }
    }
    // not while it's being dragged: the finger wins
    gctl_touch(&g, 50, 150, true, true);
    gctl_touch(&g, 50, 140, false, true);
    OK(g.k == 0 && g.k_drag);
    uint8_t held = g.knob[0];
    OK(!gctl_follow(&g, 1, 20, 3) && g.knob[0] == held);
    gctl_release(&g, true, true);
    OK(gctl_follow(&g, 1, 20, 3) && g.knob[0] == 3);
    g.due = 0;
    // the pad across is knob 1's CC: its fader goes with it
    gctl_land_touch(&g, 0, 100, true, true);
    gctl_land_touch(&g, 30, 100, false, true);
    gctl_land_touch(&g, 60, 100, false, true);
    OK(g.out[GS_PAD] == g.knob[0] && g.knob[0] == (60 * 127 + 239) / 479 && g.knob_sent[0]);
    gctl_land_release(&g, true);
    g.due = 0;

    // the reader: the names
    const char *s = "HOME. FOG. DREAD. SHIVER. DEPTH";
    g.dirty = 0;
    OK(gctl_said(&g, s, strlen(s)));
    SAME(gctl_name(&g, 0), "FOG");
    SAME(gctl_name(&g, 3), "DEPTH");
    OK((g.dirty >> 12 & 0xFu) == 0xFu);
    OK(!g.knob_sent[0] && !g.knob_sent[3]);   // another instrument's knobs: their values not known yet
    // the same names again (a WHERE): nothing new, nothing forgotten
    gctl_follow(&g, 1, 20, 64);
    g.dirty = 0;
    OK(gctl_said(&g, s, strlen(s)));
    OK(g.knob_sent[0] && !g.dirty);
    // a value: "<name> <value>", any case, shown as said
    s = "fog 42";
    OK(gctl_said(&g, s, strlen(s)));
    gctl_value(&g, 0, v, sizeof v);
    SAME(v, "42");
    s = "SHIVER 7 ST";
    OK(gctl_said(&g, s, strlen(s)));
    gctl_value(&g, 2, v, sizeof v);
    SAME(v, "7 ST");
    s = "DEPTHS 9";   // a name is a whole word
    OK(!gctl_said(&g, s, strlen(s)));
    s = "DEPTH ";     // no value
    OK(!gctl_said(&g, s, strlen(s)));
    s = "FOG 1234567890123";   // cut to fit
    OK(gctl_said(&g, s, strlen(s)));
    OK(strlen(g.said[0]) == GC_SAID - 1);
    // the fader moved (by hand, or followed): what was said is out of date
    gctl_follow(&g, 1, 20, 127);
    gctl_value(&g, 0, v, sizeof v);
    SAME(v, "100");
    // what isn't the names or a value
    s = "h1. HAUNT. GHOST";
    OK(!gctl_said(&g, s, strlen(s)));
    s = "PAGE. A. B. C. D";
    OK(!gctl_said(&g, s, strlen(s)));
    SAME(gctl_name(&g, 0), "FOG");
    s = "HOMEWARD. A. B";
    OK(!gctl_said(&g, s, strlen(s)));
    // the text isn't NUL-ended: only n of it is read
    char raw[] = {'H', 'O', 'M', 'E', '.', ' ', 'Z', 'A', 'P', '.', ' ', 'W', 'O', 'B', 'B', 'L', 'E', 'X', 'X'};
    OK(gctl_said(&g, raw, 17));
    SAME(gctl_name(&g, 0), "ZAP");
    SAME(gctl_name(&g, 1), "WOBBLE");
    SAME(gctl_name(&g, 2), "KNOB 3");   // not said: the profile's
    // more than four: the first four; a name too long: cut
    s = "HOME. A. B. C. D. E";
    OK(gctl_said(&g, s, strlen(s)));
    SAME(gctl_name(&g, 3), "D");
    s = "HOME. ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    OK(gctl_said(&g, s, strlen(s)));
    OK(strlen(gctl_name(&g, 0)) == PROF_LABEL);
    // unplugged: the names the profile's again
    gctl_reset(&g);
    SAME(gctl_name(&g, 0), "KNOB 1");
    // a profile without names_from takes nothing from the reader
    t = "match = X\nknob 1 = FOG, cc 20\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_init(&g, &p);
    s = "FOG 42";
    OK(!gctl_said(&g, s, strlen(s)));
    s = "HOME. A. B. C. D";
    OK(!gctl_said(&g, s, strlen(s)));
    OK(!gctl_follow(&g, 0, 20, 5) && g.knob[0] == 64);   // nor follows, unless it says so
    // no profile: nothing
    gctl_init(&g, NULL);
    OK(!gctl_said(&g, s, strlen(s)) && !gctl_follow(&g, 0, 20, 5));
}

// ---------------------------------------------------------------- (test 30) the new lines, read
static void the_new_lines(void) {
    profile_t p;
    prof_report_t r;
    const char *t =
        "match = X\n"                                                    // 1
        "knob 1 = A, cc 1, follow, show 100\n"                           // 2
        "knob 2 = B, cc 2, FOLLOW\n"                                     // 3
        "knob 3 = C, cc 3, show 999, start 0\n"                          // 4
        "names  from reader = home\n"                                    // 5
        "theme = background #0C1B1F, TEXT #e6f2ee\n"                     // 6
        "theme = fader #22383E\n"                                        // 7: adds to it
        "knob 4 = D, cc 4, show 0\n"                                     // 8 bad (first)
        "knob 4 = D, cc 4, show 1000\n"                                  // 9 bad
        "effect 1 = E, cc 5, follow\n"                                   // 10 bad: follow is a knob's
        "names from reader = HO.ME\n"                                    // 11 bad
        "names from reader = ABCDEFGHIJKLMNOPQ\n"                        // 12 bad: 17
        "names from reader =\n"                                          // 13 bad
        "theme = background 0C1B1F\n"                                    // 14 bad: no #
        "theme = background #0C1B1\n"                                    // 15 bad: five
        "theme = background #0C1B1G\n"                                   // 16 bad: not hex
        "theme = border #000000\n"                                       // 17 bad
        "theme = accent #FF0000, glow #00FF00\n"                         // 18 bad, and the accent not kept
        "theme =\n"                                                      // 19 bad
        "theme = #FF0000\n";                                             // 20 bad
    OK(profile_parse(t, strlen(t), &p, &r));
    if (r.bad != 13 || r.unknown != 0) printf("FAIL: %d bad, %d unknown (13, 0 wanted)\n", r.bad, r.unknown), fails++;
    OK(r.first_line == 8);
    OK(p.knob[0].follow && p.knob[0].show == 100);
    OK(p.knob[1].follow && !p.knob[1].show);
    OK(!p.knob[2].follow && p.knob[2].show == 999 && p.knob[2].start == 0);
    OK(!p.knob[3].set && !p.fx[0].set);
    SAME(p.names_from, "home");
    OK(p.theme_set == ((1u << PT_BG) | (1u << PT_TEXT) | (1u << PT_FADER)));
    OK(p.theme[PT_BG] == 0x0C1B1F && p.theme[PT_TEXT] == 0xE6F2EE && p.theme[PT_FADER] == 0x22383E);
    char d[180];
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 0 pieces, 3 knobs, 0 effects, no pad, 0 layers by channel, 2 following, "
            "names from the reader (home), a theme");
    // a colour is no note; a note after it still is; a line that starts '#' is a note, colour or not
    t = "match = X\ntheme = accent #FF0000 # mine, not h1's\n#theme = text #00FF00\n  #ABCDEF\n"
        "knob 1 = A, cc 1 # a note #with a hash\n";
    OK(profile_parse(t, strlen(t), &p, &r) && r.bad == 0 && r.unknown == 0);
    OK(p.theme_set == 1u << PT_ACCENT && p.theme[PT_ACCENT] == 0xFF0000 && p.knob[0].cc == 1);
    t = "match = X\ntheme = accent #FF0000#00FF00\n";   // no space between: not two colours
    OK(profile_parse(t, strlen(t), &p, &r) && r.bad == 1);
    // the description cut short is still a string
    char sh[40];
    profile_describe(&p, sh, sizeof sh);
    OK(strlen(sh) == sizeof sh - 1);
}

// ---------------------------------------------------------------- SETTINGS.TXT's silent_profile
static void the_setting(void) {
    settings_t s, a;
    settings_report_t r;
    memset(&s, 0, sizeof s);
    const char *t = "silent_profile = BAUD.TXT\n";
    settings_parse(t, strlen(t), &s, &r);
    OK((r.got & SET_SILENT) && r.bad == 0);
    SAME(s.silent_prof, "BAUD.TXT");
    a = s;
    t = "silent_profile = first\n";
    settings_parse(t, strlen(t), &s, &r);
    OK((r.got & SET_SILENT) && !s.silent_prof[0]);
    OK(!settings_same(&a, &s));
    s = a;
    const char *badv[] = {"A.T", "TOO_LONG_NAME.TXT", "PROFILES/A.TXT", "A B.TXT", "A\\B.TXT"};
    for (int i = 0; i < 5; i++) {
        char l[64];
        snprintf(l, sizeof l, "silent_profile = %s\n", badv[i]);
        settings_parse(l, strlen(l), &s, &r);
        if (r.bad != 1 || (r.got & SET_SILENT) || strcmp(s.silent_prof, "BAUD.TXT"))
            printf("FAIL: silent_profile = %s taken\n", badv[i]), fails++;
    }
    // what the box writes, it reads back: a name, and first
    static char out[SETTINGS_MAX + 1];
    for (int k = 0; k < 2; k++) {
        if (k) s.silent_prof[0] = 0;
        size_t n = settings_format(&s, "x", out, sizeof out);
        OK(n > 0);
        settings_t b;
        memset(&b, 0, sizeof b);
        snprintf(b.silent_prof, sizeof b.silent_prof, "STALE.TXT");
        settings_parse(out, n, &b, &r);
        OK(r.got & SET_SILENT);
        SAME(b.silent_prof, s.silent_prof);
        OK(strstr(out, k ? "silent_profile = first\n" : "silent_profile = BAUD.TXT\n") != NULL);
    }
}

// ---------------------------------------------------------------- profile_find on a card
static void the_card(const char *img) {
    load_image(img);
    static FATFS fs;
    OK(f_mount(&fs, "", 1) == FR_OK);
    profile_t p;
    prof_report_t r;
    prof_scan_t sc;
    OK(profile_find("ZODIAC", false, NULL, false, &p, &r, &sc) == 0);   // no folder
    SAME(profile_error(), "no PROFILES folder");

    OK(f_mkdir("PROFILES") == FR_OK);
    OK(profile_find("ZODIAC", false, NULL, false, &p, &r, &sc) == 0 && sc.seen == 0);
    // in the order the folder will list them
    put("PROFILES/ZODIAC.TXT", "match = ZODIAC\npiece 1 = ARIES, pc 0\n");
    put("PROFILES/A_SIL.TXT", "match = silent\nname = One\n");
    put("PROFILES/NOTES.MD", "match = silent\n");                       // not .TXT: not looked at
    put("PROFILES/BAD.TXT", "name = nothing to match\n");                // unusable
    put("PROFILES/b_sil.txt", "match = silent\nname = Two\n");
    put("PROFILES/Long Silent Name.TXT", "match = silent\nname = Three\n");
    put("PROFILES/Sp Ace.txt", "match = silent\nname = Four\n");        // short, but a space: its 8.3 name
    OK(f_mkdir("PROFILES/SUB.TXT") == FR_OK);                            // a folder: not looked at
    put("PROFILES/SLOOP.TXT", "match = SLOOP\n");
    // a long one: the lines after PROF_MAX aren't read, and the line PROF_MAX cuts isn't half read
    static char big[PROF_MAX + 400];
    size_t n = (size_t)snprintf(big, sizeof big, "match = BIG\n");
    while (n + 40 < PROF_MAX) n += (size_t)snprintf(big + n, sizeof big - n, "# padding, padding, padding\n");
    big[n++] = '#';
    while (n < PROF_MAX - 11) big[n++] = ' ';
    big[n++] = '\n';   // the knob's line starts 10 before the end of what is read
    n += (size_t)snprintf(big + n, sizeof big - n, "knob 1 = CUT, cc 74, start 99\nknob 2 = LATE, cc 75\n");
    put("PROFILES/BIG.TXT", big);

    OK(profile_find("ZODIAC 1.0", false, "", false, &p, &r, &sc) == 1);
    SAME(p.file, "ZODIAC.TXT");
    SAME(profile_name(&p), "ZODIAC");
    OK(p.piece[0].kind == PP_PC);
    if (sc.seen != 8 || sc.unusable != 1 || sc.matches != 1)
        printf("FAIL: %s: seen %d, unusable %d, matches %d (8, 1, 1 wanted)\n", img, sc.seen, sc.unusable, sc.matches), fails++;
    OK(profile_find("sloop", false, NULL, false, &p, &r, &sc) == 1);
    SAME(p.file, "SLOOP.TXT");
    OK(profile_find("AISLING 1.8", false, NULL, false, &p, &r, &sc) == 0 && sc.matches == 0);
    OK(!p.file[0] && !p.n_match);   // nothing left in it

    OK(profile_find("BIG", false, NULL, false, &p, &r, &sc) == 1);
    OK(r.cut && !p.knob[0].set && !p.knob[1].set && r.bad == 0);   // nothing half read

    // the silent ones: A_SIL, b_sil, Long Silent Name, Sp Ace
    OK(profile_find("", true, NULL, false, &p, &r, &sc) == 1 && sc.matches == 4);
    SAME(p.file, "A_SIL.TXT");
    SAME(profile_name(&p), "One");
    OK(profile_find("", true, "B_SIL.TXT", false, &p, &r, &sc) == 1);   // any case
    SAME(profile_name(&p), "Two");
    SAME(p.file, "b_sil.txt");
    OK(profile_find("", true, "A_SIL.TXT", true, &p, &r, &sc) == 1);    // the next
    SAME(profile_name(&p), "Two");
    OK(profile_find("", true, p.file, true, &p, &r, &sc) == 1);   // want is p's own file: kept before p is cleared
    SAME(profile_name(&p), "Three");
    OK(strlen(p.file) == 12 && strchr(p.file, '~'));   // too long: the 8.3 name
    char three[16];
    snprintf(three, sizeof three, "%s", p.file);
    OK(profile_find("", true, three, false, &p, &r, &sc) == 1);   // ... and it is found again by it
    SAME(profile_name(&p), "Three");
    OK(profile_find("", true, three, true, &p, &r, &sc) == 1);
    SAME(profile_name(&p), "Four");
    OK(!strchr(p.file, ' '));
    // what SETTINGS.TXT keeps, it takes back
    settings_t s;
    settings_report_t sr;
    memset(&s, 0, sizeof s);
    char line[64];
    snprintf(line, sizeof line, "silent_profile = %s\n", p.file);
    settings_parse(line, strlen(line), &s, &sr);
    OK(sr.bad == 0 && !strcmp(s.silent_prof, p.file));
    OK(profile_find("", true, p.file, true, &p, &r, &sc) == 1);   // off the end: the first again
    SAME(profile_name(&p), "One");
    OK(profile_find("", true, "GONE.TXT", false, &p, &r, &sc) == 1);   // gone: the first
    SAME(profile_name(&p), "One");
    OK(profile_find("", true, "GONE.TXT", true, &p, &r, &sc) == 1);
    SAME(profile_name(&p), "One");
    OK(profile_find("", true, "ZODIAC.TXT", false, &p, &r, &sc) == 1);   // not a silent one: the first
    SAME(profile_name(&p), "One");

    // the card pulled: -1, and nothing kept
    gone = true;
    OK(profile_find("", true, NULL, false, &p, &r, &sc) == -1 && !p.file[0]);
    gone = false;
    f_unmount("");
}

// rec.c and the rest aren't here; settings.c is, whole
int main(int argc, char **argv) {
    if (argc != 4) return 2;
    the_shipped(argv[1]);
    the_parser();
    the_page();
    the_rows();
    the_firmware();
    the_new_lines();
    the_setting();
    the_card(argv[2]);
    the_card(argv[3]);
    if (fails) printf("%d failed\n", fails);
    return fails != 0;
}
