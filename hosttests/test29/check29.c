// Test 29's host checks: profile.c (the parser, the matching, and profile_find on card images made by hdiutil),
// gctl.c (the controls page and the pad, with no drawing: GCTL_NO_LCD) and settings.c's silent_profile line.
//   check29 PROFILES-FOLDER FAT16-IMAGE FAT32-IMAGE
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
    char d[120];
    profile_describe(&p, d, sizeof d);
    SAME(d, "channel 1, 8 pieces, 0 knobs, 0 effects, no pad, 0 layers by channel");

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

// ---------------------------------------------------------------- the controls page
static void the_page(void) {
    profile_t p;
    prof_report_t r;
    const char *t = "match = X\nknob 1 = A, cc 74\nknob 3 = C, cc 71, start 10\n"
                    "effect 1 = E1, cc 80\neffect 4 = E4, cc 64, on 100, off 5\npad up = U, cc 75\n";
    OK(profile_parse(t, strlen(t), &p, &r));
    gctl_t g;
    uint8_t cc;
    gctl_init(&g, &p);
    OK(g.knob[0] == 64 && g.knob[2] == 10 && g.knob[1] == 64);
    OK(gctl_slot(&g, GS_KNOB + 0, &cc) && cc == 74);
    OK(!gctl_slot(&g, GS_KNOB + 1, &cc));
    OK(gctl_slot(&g, GS_FX + 3, &cc) && cc == 64);
    OK(gctl_slot(&g, GS_PAD + 1, &cc) && cc == 75 && !gctl_slot(&g, GS_PAD + 0, &cc));
    OK(gctl_knob_at(0, 0) == 0 && gctl_knob_at(UI_W - 1, 83) == 3 && gctl_knob_at(UI_W, 40) == -1 && gctl_knob_at(10, 84) == -1);
    OK(gctl_cell_at(0, 84) == 0 && gctl_cell_at(UI_W - 1, 84) == 3 && gctl_cell_at(0, 84 + 62) == 4);
    OK(gctl_cell_at(116 * 2, 84 + 2 * 62) == GC_ALLOFF && gctl_cell_at(116 * 3, 84 + 2 * 62) == GC_LAND);
    OK(gctl_cell_at(10, 10) == -1 && gctl_cell_at(10, 84 + 3 * 62) == -1);

    // knob 1 dragged: nothing until 10 across, then 127 for 300
    gctl_touch(&g, 50, 40, true, true);
    gctl_touch(&g, 55, 40, false, true);
    OK(!g.due);
    gctl_touch(&g, 60, 40, false, true);   // the drag begins here: where it is, sent
    OK(g.due == 1u << (GS_KNOB + 0) && g.out[GS_KNOB + 0] == 64);
    g.due = 0;
    gctl_touch(&g, 90, 40, false, true);   // 30 across: 64 + 12
    OK(g.due == 1u << (GS_KNOB + 0) && g.out[GS_KNOB + 0] == 76 && g.knob[0] == 76);
    g.due = 0;
    gctl_touch(&g, 300, 40, false, true);   // far: held till the next agrees
    OK(!g.due && g.n_glitches == 1);
    gctl_touch(&g, 110, 40, false, true);   // back near: taken, the wild one dropped
    OK(g.due && g.out[GS_KNOB + 0] == 64 + 50 * 127 / 300);
    g.due = 0;
    for (int x = 110; x <= 450; x += 30) gctl_touch(&g, x, 40, false, true);
    OK(g.out[GS_KNOB + 0] == 127 && g.knob[0] == 127);
    OK(gctl_release(&g, true, true) == GC_STAY);
    g.due = 0;
    // knob 2 has nothing: no drag, nothing sent
    gctl_touch(&g, 116 + 50, 40, true, true);
    for (int x = 116 + 50; x < 116 + 200; x += 20) gctl_touch(&g, x, 40, false, true);
    OK(!g.due);
    gctl_release(&g, true, true);
    // knob 3 with no FM-1 to send to: refused, its value kept
    uint32_t ref = g.n_refused;
    gctl_touch(&g, 232 + 10, 40, true, false);
    for (int x = 232 + 10; x < 232 + 100; x += 20) gctl_touch(&g, x, 40, false, false);
    OK(!g.due && g.knob[2] == 10 && g.n_refused > ref);
    gctl_release(&g, true, false);

    // the effects: a tap on, a tap off; an empty cell nothing; ALL OFF; a tap that slides off is nothing
    int y = 84 + 31;
    gctl_touch(&g, 58, y, true, true);
    OK(gctl_release(&g, true, true) == GC_STAY);
    OK(g.on[0] && g.due == 1u << GS_FX && g.out[GS_FX] == 127);
    g.due = 0;
    gctl_touch(&g, 3 * 116 + 58, y, true, true);
    gctl_release(&g, true, true);
    OK(g.on[3] && g.out[GS_FX + 3] == 100);
    g.due = 0;
    gctl_touch(&g, 3 * 116 + 58, y, true, true);
    gctl_release(&g, true, true);
    OK(!g.on[3] && g.due == 1u << (GS_FX + 3) && g.out[GS_FX + 3] == 5);
    g.due = 0;
    gctl_touch(&g, 116 + 58, y, true, true);   // effect 2: none
    gctl_release(&g, true, true);
    OK(!g.due && !g.on[1]);
    gctl_touch(&g, 3 * 116 + 58, y, true, true);   // effect 4 on again ...
    gctl_release(&g, true, true);
    g.due = 0;
    gctl_touch(&g, 58, y, true, true);   // ... and a touch on effect 1 slid to effect 2: nothing
    gctl_touch(&g, 58 + 30, y, false, true);
    gctl_touch(&g, 58 + 60, y, false, true);
    gctl_touch(&g, 116 + 30, y, false, true);
    gctl_release(&g, true, true);
    OK(!g.due && g.on[0]);
    gctl_touch(&g, 2 * 116 + 50, 84 + 2 * 62 + 30, true, true);   // ALL OFF
    OK(gctl_release(&g, true, true) == GC_STAY);
    OK(!g.on[0] && !g.on[3] && g.due == ((1u << GS_FX) | (1u << (GS_FX + 3))) && g.out[GS_FX] == 0 && g.out[GS_FX + 3] == 5);
    g.due = 0;
    gctl_touch(&g, 3 * 116 + 50, 84 + 2 * 62 + 30, true, true);   // LANDSCAPE
    OK(gctl_release(&g, true, true) == GC_GO_LAND && !g.due);
    gctl_touch(&g, 58, y, true, false);   // no FM-1: refused
    ref = g.n_refused;
    gctl_release(&g, true, false);
    OK(!g.on[0] && !g.due && g.n_refused == ref + 1);
    gctl_touch(&g, 58, y, true, true);   // a release that isn't good (the touch lost) is no tap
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
    gctl_land_touch(&g, 240, 240, false, true);
    gctl_land_touch(&g, 240, 200, false, true);
    gctl_land_touch(&g, 240, 160, false, true);
    gctl_land_touch(&g, 240, 120, false, true);
    gctl_land_touch(&g, 240, 80, false, true);
    gctl_land_touch(&g, 240, 40, false, true);
    gctl_land_touch(&g, 240, 0, false, true);
    OK(g.out[GS_PAD + 1] == 127);
    uint32_t gl = g.n_glitches;
    gctl_land_touch(&g, 240, 200, false, true);   // a jump: held ...
    OK(g.out[GS_PAD + 1] == 127 && g.n_glitches == gl + 1);
    gctl_land_touch(&g, 245, 205, false, true);   // ... and taken when the next agrees
    OK(g.out[GS_PAD + 1] == (66 * 127 + 135) / 271);
    OK(gctl_land_release(&g, true));
    g.due = 0;
    gctl_land_touch(&g, 100, 100, true, true);   // a tap: not a drag, nothing sent
    gctl_land_touch(&g, 104, 102, false, true);
    OK(!gctl_land_release(&g, true) && !g.due);

    // unplugged: back to the starts, nothing on
    g.on[0] = true;
    gctl_reset(&g);
    OK(g.knob[0] == 64 && g.knob[2] == 10 && !g.on[0] && !g.knob_sent[0] && !g.due);
    // no profile: an empty page, nothing sent
    gctl_init(&g, NULL);
    OK(!gctl_slot(&g, GS_KNOB, &cc));
    gctl_touch(&g, 58, y, true, true);
    OK(gctl_release(&g, true, true) == GC_STAY && !g.due);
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
    the_setting();
    the_card(argv[2]);
    the_card(argv[3]);
    if (fails) printf("%d failed\n", fails);
    return fails != 0;
}
