// (test 28) MIDI recording to the card. See rec.h.
#include <stdio.h>
#include <string.h>
#include "ff.h"
#include "rec.h"
#include "settings.h"   // settings_fr_name

#define REC_MAX 9999
#define R_TEMPO 0x01u          // a log record that isn't a message: d1, d2 the tempo
#define R_END   0xFFu          // and the time of STOP
#define R_MARK  0x5Au          // every record's last byte

static FIL lf;                 // the log while recording; the log being read while the file is made
static FIL mf;                 // the .MID being made
static uint8_t wbuf[512];      // records on their way to the log; then the .MID's bytes on their way
static uint8_t rbuf[512];      // the log, read back
static unsigned wn, rn, rat;
static bool on, noted, unsynced, timed;   // timed: the tempo is in the log
static int number, last_number, tempo_bpm;
static uint32_t start_ms, first_ms, sync_ms, notes, tempo_ms;
static char err[48];

static void fail(const char *what, FRESULT fr) { snprintf(err, sizeof err, "%s: %s", what, settings_fr_name(fr)); }

const char *rec_error(void) { return err; }
bool rec_on(void) { return on; }
bool rec_waiting(void) { return on && !noted; }
uint32_t rec_notes(void) { return notes; }
int rec_tempo(uint32_t *after_ms) {
    *after_ms = tempo_bpm && (int32_t)(tempo_ms - first_ms) > 0 ? tempo_ms - first_ms : 0;
    return tempo_bpm;
}
uint32_t rec_seconds(uint32_t now) { return on && noted && (int32_t)(now - first_ms) > 0 ? (now - first_ms) / 1000u : 0; }

void rec_name(int n, bool log, char *out) {
    snprintf(out, REC_NAME_MAX, REC_DIR "/REC%04u.%s", (unsigned)n % 10000u, log ? "LOG" : "MID");
}

static bool put_out(FIL *f) {   // wbuf to f
    UINT done = 0;
    if (!wn) return true;
    FRESULT fr = f_write(f, wbuf, wn, &done);
    if (fr == FR_OK && done != wn) fr = FR_DENIED;   // the card is full
    wn = 0;
    if (fr != FR_OK) {
        fail("write", fr);
        return false;
    }
    return true;
}

// The card has failed under a recording: over, and the log left as it is.
static bool lose(void) {
    f_close(&lf);
    on = false;
    return false;
}

static bool add(uint32_t ms, uint8_t st, uint8_t d1, uint8_t d2) {
    uint8_t *p = &wbuf[wn];
    p[0] = (uint8_t)ms, p[1] = (uint8_t)(ms >> 8), p[2] = (uint8_t)(ms >> 16), p[3] = (uint8_t)(ms >> 24);
    p[4] = st, p[5] = d1, p[6] = d2, p[7] = R_MARK;
    wn += 8;
    unsynced = true;
    return wn < sizeof wbuf || put_out(&lf);
}

bool rec_start(uint32_t now) {
    if (on) return true;
    err[0] = 0;
    FRESULT fr = f_mkdir(REC_DIR);
    if (fr != FR_OK && fr != FR_EXIST) {
        fail(REC_DIR, fr);
        return false;
    }
    // The next number with neither file. From the last one used, so a card of many isn't walked every time.
    char mid[REC_NAME_MAX], log[REC_NAME_MAX];
    FILINFO fi;
    int n = last_number + 1;
    for (;; n++) {
        if (n > REC_MAX) {
            snprintf(err, sizeof err, "no number left in " REC_DIR);
            return false;
        }
        rec_name(n, false, mid);
        rec_name(n, true, log);
        FRESULT a = f_stat(mid, &fi), b = f_stat(log, &fi);
        if (a == FR_NO_FILE && b == FR_NO_FILE) break;
        if ((a != FR_OK && a != FR_NO_FILE) || (b != FR_OK && b != FR_NO_FILE)) {
            fail("look", a != FR_OK && a != FR_NO_FILE ? a : b);
            return false;
        }
    }
    rec_name(n, true, log);
    fr = f_open(&lf, log, FA_WRITE | FA_CREATE_NEW);
    if (fr == FR_OK) fr = f_sync(&lf);
    if (fr != FR_OK) {
        fail("new log", fr);
        return false;
    }
    number = n;
    on = true;
    noted = unsynced = timed = false;
    tempo_bpm = 0;
    wn = 0;
    notes = 0;
    start_ms = sync_ms = now;
    return true;
}

// The tempo goes in the log once: the first reading from the first note on. The clock may come only after that note
// (the first one on the board said 120, its tempo read at a first note that came before the clock, it seems).
static bool tempo_in(uint32_t ms, int bpm) {
    if (timed || !noted || bpm < 20 || bpm > 999) return true;
    timed = true;
    tempo_bpm = bpm;
    tempo_ms = ms;
    return add(ms, R_TEMPO, (uint8_t)bpm, (uint8_t)(bpm >> 8)) || lose();
}

bool rec_midi(uint32_t ms, uint8_t st, uint8_t d1, uint8_t d2, int bpm) {
    if (!on) return true;
    if (st < 0x80 || (st >= 0xF0 && st != 0xFC)) return true;   // FC (stop) kept: it lets every note go
    if ((int32_t)(ms - start_ms) < 0) return true;              // it was waiting from before REC
    if ((st & 0xF0) == 0x90 && d2) {
        if (!noted) noted = true, first_ms = ms;
        notes++;
    }
    return tempo_in(ms, bpm) && (add(ms, st, d1 & 0x7F, d2 & 0x7F) || lose());
}

bool rec_tick(uint32_t now, int bpm) {
    if (on && !tempo_in(now, bpm)) return false;
    if (!on || !unsynced || now - sync_ms < REC_SYNC_MS) return true;
    sync_ms = now;
    unsynced = false;
    if (!put_out(&lf)) return lose();
    FRESULT fr = f_sync(&lf);
    if (fr != FR_OK) {
        fail("sync", fr);
        return lose();
    }
    return true;
}

// ---------------------------------------------------------------- the log made into a Standard MIDI File

typedef struct {
    uint32_t ms;
    uint8_t st, d1, d2;
} record_t;

static FRESULT read_fr;

static bool rewind_log(void) {
    rn = rat = 0;
    read_fr = f_lseek(&lf, 0);
    return read_fr == FR_OK;
}

// The next record. False at the end, at a damaged one (what a pulled plug leaves), or if the card failed (read_fr).
static bool next(record_t *r) {
    if (rat + 8 > rn) {
        UINT got = 0;
        read_fr = f_read(&lf, rbuf, sizeof rbuf, &got);
        if (read_fr != FR_OK) return false;
        rn = got;
        rat = 0;
        if (rn < 8) return false;
    }
    const uint8_t *p = &rbuf[rat];
    if (p[7] != R_MARK) return false;
    r->ms = (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
    r->st = p[4], r->d1 = p[5], r->d2 = p[6];
    rat += 8;
    return true;
}

static bool out_ok;
static uint32_t track_len, track_tick;
static uint8_t held[16];       // the notes of the track being written that are on, a bit each

static void byte(uint8_t b) {
    wbuf[wn++] = b;
    track_len++;
    if (wn == sizeof wbuf && !put_out(&mf)) out_ok = false;
}

static void bytes(const void *p, unsigned n) {
    for (unsigned i = 0; i < n; i++) byte(((const uint8_t *)p)[i]);
}

static void delta(uint32_t tick) {
    uint32_t d = tick > track_tick ? tick - track_tick : 0;
    track_tick += d;
    if (d > 0x0FFFFFFF) d = 0x0FFFFFFF;
    for (int s = 21; s > 0; s -= 7)
        if (d >> s) byte((uint8_t)(0x80 | ((d >> s) & 0x7F)));
    byte((uint8_t)(d & 0x7F));
}

static FSIZE_t length_at;

static void track_begin(void) {
    bytes("MTrk", 4);
    if (!put_out(&mf)) out_ok = false;
    length_at = f_tell(&mf);
    bytes("\0\0\0\0", 4);
    track_len = track_tick = 0;
    memset(held, 0, sizeof held);
}

static void track_end(uint32_t tick) {
    delta(tick);
    bytes("\xFF\x2F\x00", 3);
    if (!put_out(&mf)) out_ok = false;
    FSIZE_t end = f_tell(&mf);
    uint8_t n[4] = {(uint8_t)(track_len >> 24), (uint8_t)(track_len >> 16), (uint8_t)(track_len >> 8), (uint8_t)track_len};
    UINT done = 0;
    if (f_lseek(&mf, length_at) != FR_OK || f_write(&mf, n, 4, &done) != FR_OK || done != 4 ||
        f_lseek(&mf, end) != FR_OK) {
        snprintf(err, sizeof err, "write: a track's length");
        out_ok = false;
    }
}

static bool is_held(int k) { return held[k >> 3] & (1u << (k & 7)); }

static void note(uint32_t tick, int ch, int k, int vel, bool down) {
    delta(tick);
    byte((uint8_t)((down ? 0x90 : 0x80) | ch));
    byte((uint8_t)k);
    byte((uint8_t)vel);
    if (down) held[k >> 3] |= (uint8_t)(1u << (k & 7));
    else held[k >> 3] &= (uint8_t)~(1u << (k & 7));
}

static void let_go(uint32_t tick, int ch) {
    for (int k = 0; k < 128; k++)
        if (is_held(k)) note(tick, ch, k, 0, false);
}

static uint32_t ticks(uint32_t ms, uint32_t zero, int bpm) {
    if ((int32_t)(ms - zero) <= 0) return 0;
    return (uint32_t)((uint64_t)(ms - zero) * REC_TPQ * (unsigned)bpm / 60000u);
}

// Log n made into file n. 1 made, 0 no note in it (no file), -1 it couldn't be (err).
static int make(int n) {
    char log[REC_NAME_MAX], mid[REC_NAME_MAX];
    rec_name(n, true, log);
    rec_name(n, false, mid);
    FRESULT fr = f_open(&lf, log, FA_READ);
    if (fr != FR_OK) {
        fail("open log", fr);
        return -1;
    }
    // Once through for where it starts and ends, its tempo, and which channels played.
    record_t r;
    uint32_t zero = 0, last = 0, count = 0;
    int bpm = 120;
    unsigned channels = 0;
    bool any = false, tempo = false;
    if (!rewind_log()) goto bad_read;
    while (next(&r)) {
        if (r.st == R_TEMPO) {   // the first, wherever it is: it may come after the first note
            int b = r.d1 | r.d2 << 8;
            if (!tempo && b >= 20 && b <= 999) bpm = b, tempo = true;
            continue;
        }
        if ((r.st & 0xF0) == 0x90 && r.d2) {
            if (!any) zero = r.ms, any = true;
            channels |= 1u << (r.st & 15);
        }
        last = r.ms;
    }
    if (read_fr != FR_OK) goto bad_read;
    if (!any) {
        f_close(&lf);
        return 0;
    }
    for (unsigned c = channels; c; c &= c - 1) count++;
    fr = f_open(&mf, mid, FA_WRITE | FA_CREATE_ALWAYS);
    if (fr != FR_OK) {
        fail("new file", fr);
        f_close(&lf);
        return -1;
    }
    out_ok = true;
    wn = 0;
    {
        uint8_t h[14] = {'M', 'T', 'h', 'd', 0, 0, 0, 6, 0, 1, 0, (uint8_t)(count + 1), REC_TPQ >> 8, REC_TPQ & 255};
        bytes(h, sizeof h);
        uint32_t us = 60000000u / (unsigned)bpm;
        uint8_t t[7] = {0, 0xFF, 0x51, 3, (uint8_t)(us >> 16), (uint8_t)(us >> 8), (uint8_t)us};
        track_begin();
        bytes(t, sizeof t);
        track_end(ticks(last, zero, bpm));
    }
    for (int ch = 0; ch < 16 && out_ok; ch++) {
        if (!(channels & (1u << ch))) continue;
        track_begin();
        char name[16];
        int len = snprintf(name, sizeof name, "Channel %d", ch + 1);
        uint8_t h[4] = {0, 0xFF, 0x03, (uint8_t)len};
        bytes(h, sizeof h);
        bytes(name, (unsigned)len);
        if (!rewind_log()) goto bad_both;
        while (out_ok && next(&r)) {
            uint32_t at = ticks(r.ms, zero, bpm);
            if (r.st == 0xFC) {
                let_go(at, ch);
                continue;
            }
            if (r.st < 0x80 || r.st >= 0xF0 || (r.st & 15) != ch) continue;
            int kind = r.st & 0xF0;
            if (kind == 0x90 && r.d2) {
                if (is_held(r.d1)) note(at, ch, r.d1, 0, false);   // struck again: let go first
                note(at, ch, r.d1, r.d2, true);
            } else if (kind == 0x80 || kind == 0x90) {
                if (is_held(r.d1)) note(at, ch, r.d1, kind == 0x80 ? r.d2 : 0, false);
            } else {
                delta(at);
                byte(r.st);
                byte(r.d1);
                if (kind != 0xC0 && kind != 0xD0) byte(r.d2);
                if (kind == 0xB0 && (r.d1 == 120 || r.d1 == 123)) let_go(at, ch);
            }
        }
        if (read_fr != FR_OK) goto bad_both;
        let_go(ticks(last, zero, bpm), ch);
        track_end(ticks(last, zero, bpm));
    }
    f_close(&lf);
    fr = f_close(&mf);
    if (fr != FR_OK) {
        fail("close", fr);
        return -1;
    }
    return out_ok ? 1 : -1;
bad_both:
    f_close(&mf);
bad_read:
    fail("read log", read_fr);
    f_close(&lf);
    return -1;
}

// Log n made into its file, and the log deleted once there's no more need of it.
static int finish(int n) {
    int k = make(n);
    if (k >= 0) {
        char log[REC_NAME_MAX];
        rec_name(n, true, log);
        FRESULT fr = f_unlink(log);
        if (fr != FR_OK) {
            fail("delete log", fr);
            return -1;
        }
    }
    return k;
}

int rec_stop(uint32_t now) {
    if (!on) return 0;
    bool ok = !noted || add(now, R_END, 0, 0);
    ok = ok && put_out(&lf);
    FRESULT fr = f_close(&lf);
    on = false;
    if (ok && fr != FR_OK) fail("close log", fr), ok = false;
    if (!ok) return -1;
    int k = finish(number);
    if (k > 0) last_number = number;
    return k > 0 ? number : k;
}

// "REC0001.LOG": 1. Anything else: 0.
static int log_number(const char *s) {
    if (strlen(s) != 11 || memcmp(s, "REC", 3) || strcmp(s + 7, ".LOG")) return 0;
    int n = 0;
    for (int i = 3; i < 7; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
        n = n * 10 + (s[i] - '0');
    }
    return n;
}

int rec_recover(void) {
    if (on) return 0;
    last_number = 0;   // another card, perhaps
    int made = 0;
    for (;;) {   // one at a time, the folder looked through afresh: it changes as each is done
        DIR d;
        FILINFO fi;
        FRESULT fr = f_opendir(&d, REC_DIR);
        if (fr == FR_NO_PATH || fr == FR_NO_FILE) return made;
        if (fr != FR_OK) {
            fail(REC_DIR, fr);
            return -1;
        }
        int n = 0;
        while (!n && f_readdir(&d, &fi) == FR_OK && fi.fname[0]) n = log_number(fi.fname);
        f_closedir(&d);
        if (!n) return made;
        int k = finish(n);
        if (k < 0) return -1;
        made += k;
    }
}
