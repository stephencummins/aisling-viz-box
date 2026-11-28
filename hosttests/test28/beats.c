// Test 28's host check of main.c's on_clock and rec_bpm (the recording's tempo), lifted from main.c by run.sh into
// clock.inc, against made-up F8 runs that land on 1 ms USB frames as the box gets them.
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
static uint32_t T;
static uint32_t time_us_32(void) { return T; }
#define __dmb()
static volatile uint32_t clock_last_us, clock_beats16;
static volatile float clock_iv;
#include "clock.inc"

static int fails;
#define OK(x) do { if (!(x)) { fails++; printf("FAIL: line %d: %s\n", __LINE__, #x); } } while (0)

// n F8s at bpm from t0; rec_bpm after each into got[] (if given); the time of the last
static uint32_t run(double bpm, int n, uint32_t t0, int *got) {
    double iv = 60e6 / bpm / 24;
    for (int i = 0; i < n; i++) {
        T = t0 + (uint32_t)(i * iv) / 1000 * 1000 + 1000;
        on_clock();
        if (got) got[i] = rec_bpm();
    }
    return T;
}

// A clock as uneven as the FM-1's may be (each F8 up to 3 ms early or late, then onto its 1 ms frame): the first
// reading of each of 500 runs, which is the one a recording takes. One beat's length, or four's, misses a whole BPM
// in some (four beats at 120: about a third of runs, the probe that brought in the 3 s).
static uint32_t lcg = 12345;
static int uneven(int bpm) {
    int wrong = 0;
    double iv = 60e6 / (bpm * 1.0007) / 24;           // REC0001's clock: 76.05 for 76
    for (int r = 0; r < 500; r++) {
        T += 10000000;
        uint32_t t0 = T;
        int got = 0;
        for (int i = 0; i < 24 * 40 && !got; i++) {
            lcg = lcg * 1664525u + 1013904223u;
            double j = ((lcg >> 8) / 16777216.0 * 2 - 1) * 3000;
            T = t0 + (uint32_t)((i * iv + j + 3000) / 1000) * 1000;
            on_clock();
            got = rec_bpm();
        }
        wrong += got != bpm;
    }
    return wrong;
}

int main(void) {
    static int g[400];
    T = 5000000;
    OK(rec_bpm() == 0);                               // no clock yet
    uint32_t t = run(76, 400, T, g);                  // 76 from a stop: nothing for 3 s (4 beats), then 76 throughout
    OK(g[0] == 0 && g[24] == 0 && g[95] == 0);
    for (int i = 96; i < 400; i++) OK(g[i] == 76);
    T = t + 300000;
    OK(rec_bpm() == 76);
    T = t + 800000;
    OK(rec_bpm() == 0);                               // stopped
    t = run(140, 300, T + 1000000, g);                // a new run: the old one's beats not used
    OK(g[24] == 0 && g[150] == 0 && g[192] == 140 && g[299] == 140);
    run(90.5, 200, t + (uint32_t)(60e6 / 140 / 24), g);   // straight on at a new tempo: the last 3 s tell
    OK(g[0] == 140 && g[199] >= 90 && g[199] <= 91);
    for (double b = 20; b <= 300; b += 0.25) {        // every quarter BPM: within 0.6 once 3 s have run
        T += 5000000;
        T = run(b, 24 * (int)(b * 4 / 60 + 2), T, NULL);
        double d = rec_bpm() - b;
        OK(d >= -0.6 && d <= 0.6);
    }
    for (int b = 60; b <= 160; b += 4) OK(uneven(b) == 0);   // the FM-1's range
    printf("beats: %s\n", fails ? "FAILED" : "ok");
    return fails != 0;
}
