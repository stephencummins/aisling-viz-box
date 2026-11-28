// Test 28's host check of rec.c: FatFs as the box builds it, on a card image held in memory. Each scene writes the
// image out for midi.py (which owes nothing to FatFs) and fsck_msdos to read.
//   check28 SCENE IMG OUT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ff.h"
#include "diskio.h"
#include "rec.h"

static uint8_t *card;
static uint32_t sectors;
static long writes_left = -1;   // sector writes before the card is pulled (-1: it stays)
static bool gone;

DSTATUS disk_status(BYTE d) { return gone ? STA_NOINIT : 0; }
DSTATUS disk_initialize(BYTE d) { return disk_status(d); }
DRESULT disk_read(BYTE d, BYTE *b, LBA_t s, UINT n) {
    if (gone || s + n > sectors) return RES_ERROR;
    memcpy(b, card + (size_t)s * 512, (size_t)n * 512);
    return RES_OK;
}
DRESULT disk_write(BYTE d, const BYTE *b, LBA_t s, UINT n) {
    for (UINT i = 0; i < n; i++) {
        if (writes_left == 0) gone = true;
        if (gone || s + i >= sectors) return RES_ERROR;
        if (writes_left > 0) writes_left--;
        memcpy(card + (size_t)(s + i) * 512, b + (size_t)i * 512, 512);
    }
    return RES_OK;
}
DRESULT disk_ioctl(BYTE d, BYTE c, void *b) { return gone ? RES_ERROR : RES_OK; }

// rec.c takes only this from settings.c, whose own checks are test 12's
const char *settings_fr_name(int fr) { static char b[16]; snprintf(b, sizeof b, "FatFs %d", fr); return b; }

static int fails;
#define OK(x) do { if (!(x)) { fails++; printf("FAIL: line %d: %s (%s)\n", __LINE__, #x, rec_error()); } } while (0)
static FATFS fs;
static void mount(void) { gone = false; writes_left = -1; OK(f_mount(&fs, "", 1) == FR_OK); }

// A little tune: two layers, a control change, a program change, pressure, a note struck twice, one left held, and
// things that must not be written. 100 BPM: a quarter note is 600 ms and 480 ticks.
static void tune(uint32_t t) {
    OK(rec_midi(t - 5, 0x90, 1, 100, 100));          // from before REC: left out
    OK(rec_midi(t + 100, 0xB1, 74, 33, 0));          // before the first note: at tick 0
    OK(rec_waiting());
    OK(rec_midi(t + 500, 0x90, 60, 100, 100));       // the first note: tick 0
    OK(!rec_waiting());
    OK(rec_midi(t + 800, 0x91, 40, 90, 140));        // a later tempo changes nothing
    OK(rec_midi(t + 1100, 0x80, 60, 20, 140));
    OK(rec_midi(t + 1100, 0xC0, 5, 99, 0));
    OK(rec_midi(t + 1200, 0xD1, 70, 0, 0));
    OK(rec_midi(t + 1250, 0xE0, 1, 64, 0));
    OK(rec_midi(t + 1300, 0xF8, 0, 0, 0));
    OK(rec_midi(t + 1300, 0xFA, 0, 0, 0));
    OK(rec_midi(t + 1400, 0x91, 40, 80, 0));         // struck again while held
    OK(rec_midi(t + 1500, 0x81, 99, 0, 0));          // an off for a note never on
    OK(rec_midi(t + 1600, 0x92, 70, 0, 0));          // velocity 0 on a channel with no notes: no track
    OK(rec_midi(t + 1700, 0x90, 64, 50, 0));
    OK(rec_midi(t + 2300, 0x90, 64, 0, 0));          // velocity 0 is an off
}

int main(int argc, char **argv) {
    const char *scene = argv[1];
    FILE *f = fopen(argv[2], "rb");
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    rewind(f);
    card = malloc((size_t)len);
    sectors = (uint32_t)(len / 512);
    if (fread(card, 512, sectors, f) != sectors) return 2;
    fclose(f);
    mount();

    if (!strcmp(scene, "tune")) {
        OK(rec_start(10000));
        OK(rec_on() && rec_waiting() && rec_seconds(20000) == 0);
        tune(10000);
        OK(rec_notes() == 4);
        OK(rec_seconds(15500) == 5);
        uint32_t after = 9;
        OK(rec_tempo(&after) == 100 && after == 0);
        OK(rec_stop(13500) == 1);
        OK(!rec_on());
        OK(rec_stop(13600) == 0);
        OK(rec_midi(14000, 0x90, 1, 1, 0));          // off: nothing
        // nothing played: nothing kept, and the number not spent
        OK(rec_start(20000));
        OK(rec_midi(20100, 0xB0, 1, 2, 0));
        OK(rec_stop(20200) == 0);
        // no clock: 120. All notes off lets go; so does MIDI stop, on every channel.
        OK(rec_start(30000));
        OK(rec_midi(30000, 0x90, 60, 100, 0));
        OK(rec_midi(30000, 0x93, 61, 100, 0));
        OK(rec_midi(30500, 0xB0, 123, 0, 0));
        OK(rec_midi(31000, 0xFC, 0, 0, 0));
        OK(rec_stop(32000) == 2);
        OK(rec_tempo(&after) == 0);
    } else if (!strcmp(scene, "tempo")) {            // the clock's tempo coming after the first note, or never
        uint32_t after = 9;
        // 1: a reading before the first note isn't the take's; none at it; the first after it is taken (76: a
        // quarter note 789,473 us), and a later one isn't
        OK(rec_start(0));
        OK(rec_tick(50, 140));
        OK(rec_midi(100, 0xB0, 1, 2, 130));
        OK(rec_midi(1000, 0x90, 60, 100, 0));
        OK(rec_tempo(&after) == 0);
        OK(rec_midi(1500, 0x80, 60, 0, 1500));       // out of range: not a tempo
        OK(rec_midi(2000, 0x90, 62, 100, 76));
        OK(rec_midi(2600, 0x90, 64, 100, 90));
        OK(rec_tick(3000, 88));
        OK(rec_tempo(&after) == 76 && after == 1000);
        OK(rec_stop(4000) == 1);
        // 2: the clock only between messages: rec_tick has it (88: 681,818 us)
        OK(rec_start(10000));
        OK(rec_midi(10100, 0x90, 60, 100, 0));
        OK(rec_tick(10200, 0));
        OK(rec_tick(10300, 88));
        OK(rec_midi(10400, 0x80, 60, 0, 0));
        OK(rec_tempo(&after) == 88 && after == 200);
        OK(rec_stop(11000) == 2);
        // 3: a clock only before the first note, and nothing that is a tempo after it: 120
        OK(rec_start(20000));
        OK(rec_tick(20050, 140));
        OK(rec_midi(20100, 0xB0, 1, 2, 130));
        OK(rec_midi(20200, 0x90, 60, 100, 0));
        OK(rec_tick(20250, 10));
        OK(rec_midi(20300, 0x80, 60, 0, 0));
        OK(rec_tick(20400, 0));
        OK(rec_stop(21000) == 3);
        OK(rec_tempo(&after) == 0);
    } else if (!strcmp(scene, "long")) {             // many sectors, long gaps, the millisecond clock wrapping
        uint32_t t = 0xFFFFF000u;
        OK(rec_start(t));
        for (int i = 0; i < 20000; i++) {
            int ch = i % 4, k = 30 + i % 50;
            OK(rec_midi(t + (uint32_t)i * 50, (uint8_t)(0x90 | ch), (uint8_t)k, 80, 120));
            OK(rec_midi(t + (uint32_t)i * 50 + 25, (uint8_t)(0x80 | ch), (uint8_t)k, 0, 120));
            OK(rec_tick(t + (uint32_t)i * 50 + 30, 120));
        }
        OK(rec_midi(t + 5000000u, 0x90, 60, 1, 0));  // nearly 67 minutes on: a long delta
        OK(rec_stop(t + 5001000u) == 1);
    } else if (!strcmp(scene, "numbers")) {          // what's there already is never written over
        FIL x;
        UINT n;
        OK(f_mkdir("MIDI") == FR_OK);
        OK(f_open(&x, "MIDI/REC0001.MID", FA_WRITE | FA_CREATE_NEW) == FR_OK);
        f_write(&x, "mine", 4, &n);
        f_close(&x);
        OK(rec_start(0));
        OK(rec_midi(1, 0x90, 60, 1, 0));
        OK(rec_stop(2) == 2);
        OK(rec_start(10));
        OK(rec_midi(11, 0x90, 60, 1, 0));
        OK(rec_stop(12) == 3);
        char b[8] = {0};
        OK(f_open(&x, "MIDI/REC0001.MID", FA_READ) == FR_OK && f_read(&x, b, 8, &n) == FR_OK && n == 4);
        OK(!memcmp(b, "mine", 4));
        f_close(&x);
    } else if (!strcmp(scene, "plug")) {             // the power goes: the card as it was at that moment
        OK(rec_start(0));
        for (int i = 0; i < 200; i++) {
            OK(rec_midi((uint32_t)i * 100, 0x90, (uint8_t)(i % 100), 90, 120));
            OK(rec_midi((uint32_t)i * 100 + 50, 0x80, (uint8_t)(i % 100), 0, 120));
            OK(rec_tick((uint32_t)i * 100 + 60, 120));
        }
        writes_left = 0;                             // and nothing more reaches it: written out as it stands
    } else if (!strcmp(scene, "recover")) {
        OK(rec_recover() == 1);
        OK(rec_recover() == 0);
        OK(rec_start(0));                            // the next number is free
        OK(rec_midi(1, 0x90, 60, 1, 0));
        OK(rec_stop(2) == 2);
    } else if (!strcmp(scene, "pull")) {             // the card pulled after every number of writes in turn
        uint8_t *clean = malloc((size_t)sectors * 512);
        memcpy(clean, card, (size_t)sectors * 512);
        int told = 0, finished = 0;
        for (long w = 0; w < 80; w++) {
            memcpy(card, clean, (size_t)sectors * 512);
            mount();
            OK(rec_recover() == 0);
            writes_left = w;
            bool ok = rec_start(0);
            for (int i = 0; ok && i < 150; i++) {
                ok = rec_midi((uint32_t)i * 100, 0x90, 60, 90, 120) && rec_midi((uint32_t)i * 100 + 50, 0x80, 60, 0, 120);
                ok = ok && rec_tick((uint32_t)i * 100 + 60, 120);
            }
            int r = ok ? rec_stop(20000) : -1;
            OK(!rec_on());
            if (r > 0) finished++;
            else told++;
            OK(r > 0 || gone);                       // a failure only because the card went
            mount();                                 // put back: what was left is made into files without fault
            OK(rec_recover() >= 0);
            OK(rec_recover() == 0);                  // and no log is left over
        }
        OK(told > 5 && finished > 5);
    } else if (!strcmp(scene, "full")) {
        FIL x;
        OK(f_open(&x, "BIG", FA_WRITE | FA_CREATE_NEW) == FR_OK);
        static uint8_t z[4096];
        UINT n = sizeof z;
        while (n == sizeof z) f_write(&x, z, sizeof z, &n);
        f_close(&x);
        bool ok = rec_start(0);
        for (int i = 0; ok && i < 5000; i++) ok = rec_midi((uint32_t)i, 0x90, 60, 90, 120);
        OK(!ok && !rec_on() && rec_error()[0]);
    }

    gone = false;
    f_mount(NULL, "", 0);
    f = fopen(argv[3], "wb");
    fwrite(card, 512, sectors, f);
    fclose(f);
    printf("%s: %s\n", scene, fails ? "FAILED" : "ok");
    return fails != 0;
}
