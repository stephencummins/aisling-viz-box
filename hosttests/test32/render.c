// Draws the desk page on the Mac with the box's own desk.c: one PPM per look, then checks that drawing only what
// changed leaves the same picture as drawing it all again.
#include "desk.h"
#include <stdio.h>
#include <string.h>

static uint16_t fb[DESK_W * DESK_H];
static long rows_out;
void desk_out(int x, int y, int w, const uint16_t *px) {
    if (x < 0 || y < 0 || w < 1 || x + w > DESK_W || y >= DESK_H) { printf("OUT OF THE SCREEN %d %d %d\n", x, y, w); return; }
    memcpy(fb + y * DESK_W + x, px, (size_t)w * 2);
    rows_out++;
}
uint16_t desk_tone(uint16_t c) { return c; }
static uint16_t lent[DESK_SCRATCH / 2];
void *desk_scratch(void) { memset(lent, 0xA5, sizeof lent); return lent; }   // nothing may be kept there between calls

static void save(const char *path) {
    FILE *f = fopen(path, "wb");
    fprintf(f, "P6 %d %d 255\n", DESK_W, DESK_H);
    for (int i = 0; i < DESK_W * DESK_H; i++) {
        uint16_t c = fb[i];
        unsigned char p[3] = {(unsigned char)((c >> 11) * 255 / 31), (unsigned char)(((c >> 5) & 63) * 255 / 63),
                              (unsigned char)((c & 31) * 255 / 31)};
        fwrite(p, 1, 3, f);
    }
    fclose(f);
}
static const char *FIRST[] = {"!L 0|Southend", "!L 1|Plays", "!L 2|AISLING", "!L 3|Mini", "!T 2026-12-14 21:47:05", "!W 6|light rain|rain|Dry by 23:00", "!H 02:14",
                              "!N 20:30|Session at the Railway Hotel", "!P 5214|38", "!A 1206|9", "!M 11|1"};
static const char *LATER[] = {"!L 1|Listens", "!L 3|","!W -2|snow showers|snow|Clear by 04:00", "!H 14:41", "!N New|Only Murders in the Building and then some more",
                              "!P 1005300|0", "!A 1207|10", "!M 30|0"};

int main(int argc, char **argv) {
    const char *dir = argc > 1 ? argv[1] : ".";
    static uint16_t part[DESK_W * DESK_H];
    int bad = 0;
    for (int t = 0; t < DESK_THEMES; t++) {
        char path[512];
        desk_init();
        desk_set_theme(t);
        memset(fb, 0, sizeof fb);
        desk_show(0);   // before the Mac has said anything
        snprintf(path, sizeof path, "%s/desk-%d-empty.ppm", dir, t);
        save(path);
        for (unsigned i = 0; i < sizeof FIRST / sizeof *FIRST; i++)
            if (!desk_line(FIRST[i], 1000)) printf("NOT UNDERSTOOD: %s\n", FIRST[i]), bad++;
        desk_tick(1000);
        snprintf(path, sizeof path, "%s/desk-%d.ppm", dir, t);
        save(path);
        // later: other values, and the clock past midnight into a new month's day
        for (unsigned i = 0; i < sizeof LATER / sizeof *LATER; i++)
            if (!desk_line(LATER[i], 2000)) printf("NOT UNDERSTOOD: %s\n", LATER[i]), bad++;
        rows_out = 0;
        desk_tick(1000 + 3 * 3600 * 1000);   // 00:47 on Tuesday 15 December
        long rows = rows_out;
        memcpy(part, fb, sizeof fb);
        memset(fb, 0, sizeof fb);
        desk_show(1000 + 3 * 3600 * 1000);
        snprintf(path, sizeof path, "%s/desk-%d-later.ppm", dir, t);
        save(path);
        if (memcmp(part, fb, sizeof fb)) printf("%s: drawing what changed DIFFERS from drawing it all\n", desk_theme_name()), bad++;
        else printf("%s: drawing what changed (%ld rows) = drawing it all (%d rows)\n", desk_theme_name(), rows, DESK_H);
    }
    // What moves: step by step for half a minute (and one long jump), drawing what changed must match drawing it all.
    // With a folder for frames as the second argument, every other step of the first 15 seconds is saved too.
    for (int t = 0; t < DESK_THEMES; t++) {
        desk_init();
        desk_set_theme(t);
        for (unsigned i = 0; i < sizeof FIRST / sizeof *FIRST; i++) desk_line(FIRST[i], 0);
        memset(fb, 0, sizeof fb);
        desk_show(0);
        int wrong = 0;
        long most = 0;
        for (uint32_t ms = 100; ms <= 33000; ms += ms == 30000 ? 3000 : 100) {
            rows_out = 0;
            desk_tick(ms);
            if (rows_out > most && ms != 33000) most = rows_out;
            memcpy(part, fb, sizeof fb);
            if (argc > 2 && ms <= 15000 && ms % 200 == 0) {
                char path[512];
                snprintf(path, sizeof path, "%s/f-%d-%03u.ppm", argv[2], t, (unsigned)(ms / 200));
                save(path);
            }
            desk_show(ms);
            if (memcmp(part, fb, sizeof fb)) wrong++;
        }
        if (wrong) printf("%s: moving, %d steps DIFFER from drawing it all\n", desk_theme_name(), wrong), bad++;
        else printf("%s: moving, every step as drawing it all (at most %ld rows in a step)\n", desk_theme_name(), most);
    }
    if (desk_line("!T 2026-02-30 10:00:00", 0) || desk_line("!W x|a|b|c", 0) || desk_line("!Q 1", 0) || desk_line("!L 4|x", 0) || desk_line("", 0))
        printf("A BAD LINE WAS TAKEN\n"), bad++;
    printf(bad ? "FAILED\n" : "all as expected\n");
    return bad != 0;
}
