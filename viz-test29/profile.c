// (test 29) A firmware's profile, from the card. See profile.h.
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "ff.h"
#include "profile.h"

static const char *const LAYERS[4] = {"drone", "sequence", "lead", "sequence2"};
static const char *const LAYERS_TOO[4] = {"bog", "fields", "sky", "hills"};   // land.c's names for the same four

const char *profile_layer_name(int l) { return l >= 0 && l < 4 ? LAYERS[l] : "by pitch"; }

void profile_clear(profile_t *p) {
    memset(p, 0, sizeof *p);
    for (int i = 0; i < 16; i++) p->layer[i] = PROF_PITCH;
}

// ---------------------------------------------------------------- reading a line

typedef struct {
    const char *s, *e;   // what is left of the value
} cur_t;

static void skip_sp(cur_t *c) {
    while (c->s < c->e && (*c->s == ' ' || *c->s == '\t')) c->s++;
}

// The next comma-separated part, trimmed, into out (at most n - 1 characters; longer is cut).
static bool part(cur_t *c, char *out, size_t n) {
    skip_sp(c);
    if (c->s >= c->e) return false;
    const char *a = c->s, *b = a;
    while (b < c->e && *b != ',') b++;
    c->s = b < c->e ? b + 1 : b;
    while (b > a && (b[-1] == ' ' || b[-1] == '\t')) b--;
    size_t l = (size_t)(b - a);
    if (l >= n) l = n - 1;
    memcpy(out, a, l);
    out[l] = 0;
    return true;
}

// A whole number lo..hi, all of s. False if it isn't one.
static bool number(const char *s, int lo, int hi, int *v) {
    if (!*s) return false;
    int n = 0;
    for (; *s; s++) {
        if (!isdigit((unsigned char)*s)) return false;
        n = n * 10 + (*s - '0');
        if (n > 999) return false;
    }
    if (n < lo || n > hi) return false;
    *v = n;
    return true;
}

// "word N" (e.g. "cc 74"): the word and the number, or false.
static bool word_num(const char *s, const char *word, int lo, int hi, int *v) {
    size_t w = strlen(word);
    if (strncasecmp(s, word, w) || (s[w] != ' ' && s[w] != '\t')) return false;
    s += w;
    while (*s == ' ' || *s == '\t') s++;
    return number(s, lo, hi, v);
}

static bool eq(const char *a, const char *b) { return !strcasecmp(a, b); }

typedef struct {
    prof_report_t *r;
    int line;
} rep_t;

static void bad(rep_t *x, const char *what, const char *name) {
    x->r->bad++;
    if (!x->r->first_line) {
        x->r->first_line = x->line;
        snprintf(x->r->first, sizeof x->r->first, "%s: %s", name, what);
    }
}

static void unknown(rep_t *x, const char *name) {
    x->r->unknown++;
    if (!x->r->first_line) {
        x->r->first_line = x->line;
        snprintf(x->r->first, sizeof x->r->first, "%s: not a profile's", name);
    }
}

// "LABEL, cc N" with the extras a knob or an effect takes ("start N"; "on N", "off N"). knob: which of the two.
static const char *ctl(cur_t *c, prof_ctl_t *k, bool knob) {
    char t[24];
    prof_ctl_t n = {.start = 64, .on = 127, .off = 0};
    if (!part(c, n.label, sizeof n.label) || !n.label[0]) return "no name";
    int v;
    bool cc = false;
    while (part(c, t, sizeof t)) {
        if (word_num(t, "cc", 0, 127, &v)) n.cc = (uint8_t)v, cc = true;
        else if (knob && word_num(t, "start", 0, 127, &v)) n.start = (uint8_t)v;
        else if (!knob && word_num(t, "on", 0, 127, &v)) n.on = (uint8_t)v;
        else if (!knob && word_num(t, "off", 0, 127, &v)) n.off = (uint8_t)v;
        else return knob ? "want cc N (and start N)" : "want cc N (and on N, off N)";
    }
    if (!cc) return "no cc";
    n.set = true;
    *k = n;
    return NULL;
}

static const char *piece(cur_t *c, prof_piece_t *p) {
    char t[24];
    prof_piece_t n = {0};
    if (!part(c, n.label, sizeof n.label) || !n.label[0]) return "no name";
    if (!part(c, t, sizeof t)) return "want pc N, or cc N V";
    int v, w;
    if (word_num(t, "pc", 0, 127, &v)) {
        n.kind = PP_PC;
        n.num = (uint8_t)v;
    } else {
        // "cc 64 127": the CC, then its value after a space
        char *sp = strrchr(t, ' ');
        if (!sp) return "want pc N, or cc N V";
        *sp = 0;
        if (!word_num(t, "cc", 0, 127, &v) || !number(sp + 1, 0, 127, &w)) return "want pc N, or cc N V";
        n.kind = PP_CC;
        n.num = (uint8_t)v;
        n.val = (uint8_t)w;
    }
    char extra[4];
    if (part(c, extra, sizeof extra)) return "more after the pc or cc";
    *p = n;
    return NULL;
}

// One "name = value" line. name has no trailing space; value's ends are in c.
static void line(profile_t *p, const char *name, cur_t *c, rep_t *x) {
    char v[40];
    int n;
    const char *why = NULL;
    if (eq(name, "match")) {
        cur_t whole = *c;
        skip_sp(&whole);
        size_t l = (size_t)(whole.e - whole.s);
        while (l && (whole.s[l - 1] == ' ' || whole.s[l - 1] == '\t')) l--;
        if (!l) why = "empty";
        else if (l == 6 && !strncasecmp(whole.s, "silent", 6)) p->silent = true;
        else if (p->n_match >= PROF_MATCHES) why = "more than 4";
        else {
            if (l >= PROF_NAME) l = PROF_NAME - 1;
            memcpy(p->match[p->n_match], whole.s, l);
            p->match[p->n_match++][l] = 0;
        }
    } else if (eq(name, "name")) {
        if (!part(c, p->name, sizeof p->name) || !p->name[0]) why = "empty";
    } else if (eq(name, "channel")) {
        if (!part(c, v, sizeof v) || !number(v, 1, 16, &n)) why = "want 1-16";
        else p->channel = (uint8_t)(n - 1);
    } else if (!strncasecmp(name, "layer ", 6) || !strncasecmp(name, "layer\t", 6)) {
        int ch, l = -2;
        const char *s = name + 6;
        while (*s == ' ' || *s == '\t') s++;
        if (!number(s, 1, 16, &ch)) why = "want layer 1-16 (a MIDI channel)";
        else if (!part(c, v, sizeof v)) why = "no layer named";
        else {
            for (int i = 0; i < 4; i++)
                if (eq(v, LAYERS[i]) || eq(v, LAYERS_TOO[i])) l = i;
            if (eq(v, "pitch")) l = PROF_PITCH;
            if (l == -2) why = "want drone, sequence, lead, sequence2 or pitch";
            else p->layer[ch - 1] = (int8_t)l;
        }
    } else if (!strncasecmp(name, "piece ", 6) || !strncasecmp(name, "knob ", 5) || !strncasecmp(name, "effect ", 7)) {
        int which = name[0] == 'p' || name[0] == 'P' ? 0 : name[0] == 'k' || name[0] == 'K' ? 1 : 2;
        int most = which == 0 ? PROF_PIECES : which == 1 ? PROF_KNOBS : PROF_FX;
        const char *s = strchr(name, ' ');
        while (*s == ' ' || *s == '\t') s++;
        if (!number(s, 1, most, &n)) why = which == 0 ? "want piece 1-8" : which == 1 ? "want knob 1-4" : "want effect 1-10";
        else if (which == 0) {
            why = piece(c, &p->piece[n - 1]);
            if (!why && n > p->n_piece) p->n_piece = (uint8_t)n;
        } else if (which == 1) {
            why = ctl(c, &p->knob[n - 1], true);
            if (!why && n > p->n_knob) p->n_knob = (uint8_t)n;
        } else {
            why = ctl(c, &p->fx[n - 1], false);
            if (!why && n > p->n_fx) p->n_fx = (uint8_t)n;
        }
    } else if (eq(name, "pad across") || eq(name, "pad up")) {
        int a = eq(name, "pad up");
        why = ctl(c, &p->pad[a], true);
    } else {
        unknown(x, name);
        return;
    }
    if (why) bad(x, why, name);
}

bool profile_parse(const char *text, size_t len, profile_t *p, prof_report_t *r) {
    profile_clear(p);
    memset(r, 0, sizeof *r);
    rep_t x = {.r = r};
    const char *s = text, *end = text + len;
    while (s < end) {
        const char *nl = memchr(s, '\n', (size_t)(end - s));
        const char *le = nl ? nl : end;
        x.line++;
        const char *h = memchr(s, '#', (size_t)(le - s));
        const char *e = h ? h : le;
        while (e > s && (e[-1] == '\r' || e[-1] == ' ' || e[-1] == '\t')) e--;
        while (s < e && (*s == ' ' || *s == '\t' || (unsigned char)*s == 0xEF || (unsigned char)*s == 0xBB ||
                         (unsigned char)*s == 0xBF))   // spaces, and a BOM some editors put first
            s++;
        if (s < e) {
            const char *q = memchr(s, '=', (size_t)(e - s));
            char name[24];
            if (!q) {
                size_t l = (size_t)(e - s) < sizeof name - 1 ? (size_t)(e - s) : sizeof name - 1;
                memcpy(name, s, l);
                name[l] = 0;
                bad(&x, "no '='", name);
            } else {
                const char *ne = q;
                while (ne > s && (ne[-1] == ' ' || ne[-1] == '\t')) ne--;
                size_t l = (size_t)(ne - s);
                if (l >= sizeof name) {
                    memcpy(name, s, sizeof name - 1);
                    name[sizeof name - 1] = 0;
                    unknown(&x, name);
                } else {
                    memcpy(name, s, l);
                    name[l] = 0;
                    // "pad   up" and "layer  2" are the same names: inner runs of spaces made one
                    char *w = name;
                    for (char *rd = name; *rd; rd++)
                        if (!((*rd == ' ' || *rd == '\t') && w > name && w[-1] == ' ')) *w++ = *rd == '\t' ? ' ' : *rd;
                    *w = 0;
                    cur_t c = {q + 1, e};
                    line(p, name, &c, &x);
                }
            }
        }
        s = nl ? nl + 1 : end;
    }
    return p->n_match > 0 || p->silent;
}

bool profile_matches(const profile_t *p, const char *name, bool silent) {
    if (silent || !name || !name[0]) return silent && p->silent;
    for (int i = 0; i < p->n_match; i++) {
        size_t l = strlen(p->match[i]);
        if (l && !strncasecmp(name, p->match[i], l)) return true;
    }
    return false;
}

bool profile_has_page(const profile_t *p) {
    for (int i = 0; i < PROF_KNOBS; i++)
        if (p->knob[i].set) return true;
    for (int i = 0; i < PROF_FX; i++)
        if (p->fx[i].set) return true;
    return false;
}

bool profile_has_pad(const profile_t *p) { return p->pad[0].set || p->pad[1].set; }

const char *profile_name(const profile_t *p) { return p->name[0] ? p->name : p->n_match ? p->match[0] : ""; }

void profile_describe(const profile_t *p, char *out, size_t n) {
    int pieces = 0, knobs = 0, fx = 0, layers = 0;
    for (int i = 0; i < PROF_PIECES; i++) pieces += p->piece[i].kind != PP_NONE;
    for (int i = 0; i < PROF_KNOBS; i++) knobs += p->knob[i].set;
    for (int i = 0; i < PROF_FX; i++) fx += p->fx[i].set;
    for (int i = 0; i < 16; i++) layers += p->layer[i] != PROF_PITCH;
    snprintf(out, n, "channel %u, %d piece%s, %d knob%s, %d effect%s, %s, %d layer%s by channel", p->channel + 1u,
             pieces, pieces == 1 ? "" : "s", knobs, knobs == 1 ? "" : "s", fx, fx == 1 ? "" : "s",
             !profile_has_pad(p) ? "no pad" : p->pad[0].set && p->pad[1].set ? "the pad both ways"
                                          : p->pad[0].set                     ? "the pad across"
                                                                              : "the pad up",
             layers, layers == 1 ? "" : "s");
}

// ---------------------------------------------------------------- the card

#ifndef PROF_NO_CARD
#include "settings.h"
#define buf (settings_text_buf())   // SETTINGS_MAX + 1 bytes, lent (the HDMI build has no RAM for another)
_Static_assert(PROF_MAX <= SETTINGS_MAX, "a profile is read into settings' buffer");
static FIL file;
static DIR dir;
static FILINFO fno;
static const char *err = "none";

static const char *fr_name(FRESULT fr) {
    return fr == FR_NO_PATH ? "no PROFILES folder" : fr == FR_DISK_ERR ? "disk error" : fr == FR_NOT_READY ? "card not ready"
         : fr == FR_NOT_ENABLED ? "not mounted" : fr == FR_NO_FILESYSTEM ? "no FAT filesystem" : "FatFs error";
}

static bool is_txt(const char *n) {
    size_t l = strlen(n);
    return l > 4 && !strcasecmp(n + l - 4, ".TXT");
}

// One file into *p and *r (true: it parsed with a match line). *cut: it was longer than PROF_MAX.
static bool read_one(const char *shortn, profile_t *p, prof_report_t *r) {
    char path[sizeof PROF_DIR + 14];
    snprintf(path, sizeof path, "%s/%.12s", PROF_DIR, shortn);
    if (f_open(&file, path, FA_READ) != FR_OK) return false;
    UINT got = 0;
    FSIZE_t size = f_size(&file);
    FRESULT rf = f_read(&file, buf, PROF_MAX, &got);
    f_close(&file);
    if (rf != FR_OK) return false;
    size_t len = got;
    bool cut = size > PROF_MAX;
    if (cut)
        while (len && buf[len - 1] != '\n') len--;
    bool ok = profile_parse(buf, len, p, r);
    r->cut = cut;
    return ok;
}

int profile_find(const char *name, bool silent, const char *want, bool next, profile_t *p, prof_report_t *r,
                 prof_scan_t *sc) {
    char w[sizeof p->file];   // want may be p->file itself, which is cleared next
    snprintf(w, sizeof w, "%s", want ? want : "");
    want = w;
    memset(sc, 0, sizeof *sc);
    profile_clear(p);
    memset(r, 0, sizeof *r);
    FRESULT fr = f_opendir(&dir, PROF_DIR);
    if (fr == FR_NO_PATH || fr == FR_NO_FILE) {
        err = "no PROFILES folder";
        return 0;
    }
    if (fr != FR_OK) {
        err = fr_name(fr);
        return -1;
    }
    // Every file is read, so the matches are counted; the one taken is read again at the end (one profile_t here).
    char first[13] = "", first_long[16] = "", took[13] = "", took_long[16] = "";
    bool passed = false;
    while ((fr = f_readdir(&dir, &fno)) == FR_OK && fno.fname[0]) {
        if ((fno.fattrib & (AM_DIR | AM_HID | AM_SYS)) || fno.fname[0] == '.' || !is_txt(fno.fname)) continue;
        const char *shortn = fno.altname[0] ? fno.altname : fno.fname;   // the 8.3 name: always fits
        // the long name if it fits p->file and SETTINGS.TXT's silent_profile takes it (no space), else the 8.3
        const char *longn = strlen(fno.fname) < 16 && !strchr(fno.fname, ' ') ? fno.fname : shortn;
        sc->seen++;
        if (!read_one(shortn, p, r)) {
            sc->unusable++;
            continue;
        }
        if (!profile_matches(p, name, silent)) continue;
        sc->matches++;
        bool is_want = want[0] && (eq(fno.fname, want) || eq(shortn, want));
        if (!first[0]) snprintf(first, sizeof first, "%s", shortn), snprintf(first_long, sizeof first_long, "%s", longn);
        if (!took[0] && (next ? passed : is_want)) snprintf(took, sizeof took, "%s", shortn), snprintf(took_long, sizeof took_long, "%s", longn);
        if (is_want) passed = true;
    }
    f_closedir(&dir);
    if (fr != FR_OK) {
        err = fr_name(fr);
        profile_clear(p);
        memset(r, 0, sizeof *r);
        return -1;
    }
    if (!took[0] && first[0]) memcpy(took, first, sizeof took), memcpy(took_long, first_long, sizeof took_long);
    int found = took[0] && read_one(took, p, r) && profile_matches(p, name, silent);
    if (found) snprintf(p->file, sizeof p->file, "%s", took_long);
    else profile_clear(p), memset(r, 0, sizeof *r);
    err = "none";
    return found;
}

const char *profile_error(void) { return err; }
#endif
