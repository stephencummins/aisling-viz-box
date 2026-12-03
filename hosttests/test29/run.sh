#!/bin/zsh
# Test 29's host checks (profiles: the box playing a firmware that isn't AISLING), on the Mac, under AddressSanitizer
# + UBSan.
#   zsh run.sh
#
#   the same:   every file of test 28's is in test 29 byte for byte, but for README.md and the files that changed
#               (named below with how many lines); profile.c, profile.h, gctl.c, gctl.h and PROFILES are new
#   check29.c   profile.c's parser and matching (the shipped ZODIAC.TXT, and TEMPLATE.TXT as it comes and with its
#               examples switched on); gctl.c, the controls page and the pad, with no drawing; settings.c's
#               silent_profile line, read and written; profile_find with FatFs as the box builds it, on card images
#               (FAT16, FAT32) made by hdiutil, never attached: the silent profiles in turn, long names, a file
#               longer than the box reads, the card pulled
#   main.c      the lines that tie it in, looked for
#   deliberate breaks of profile.c, gctl.c and settings.c, each to be caught
# Not checked here, because only the board can: the pages as drawn, the touch on the glass, and a real firmware
# answering (or not answering) the HELLO.
set -e
HERE=${0:A:h}
cd $HERE
V=../../viz-test29
V28=../../viz-test28
O=$(mktemp -d)

bad=0
for f in $V28/*(.); do
    n=${f:t}
    case $n in
        README.md|CMakeLists.txt|main.c|usb_descriptors.c|guest.c|guest.h|settings.c|settings.h) ;;
        *) cmp -s $f $V/$n || { print -r -- "  DIFFERS: $n"; bad=1 } ;;
    esac
done
for f in $V/*(.); do
    [[ -e $V28/${f:t} || ${f:t} == (profile.c|profile.h|gctl.c|gctl.h) ]] || { print -r -- "  NEW AND NOT EXPECTED: ${f:t}"; bad=1 }
done
[[ $(cd $V/PROFILES && print -r -- *(.)) == "H1.TXT TEMPLATE.TXT ZODIAC.TXT" ]] || { print -r -- "  PROFILES: not H1.TXT, TEMPLATE.TXT and ZODIAC.TXT"; bad=1 }
for pair in "CMakeLists.txt 34" "usb_descriptors.c 2" "main.c 280" "guest.c 26" "guest.h 9" "settings.c 19" "settings.h 6"; do
    n=${pair% *}; want=${pair#* }
    got=$(diff $V28/$n $V/$n | grep -c '^[<>]' || true)
    if [[ $got != $want ]]; then print -r -- "  $n: $got lines differ from test 28's, $want expected"; bad=1; fi
done
cmp -s $V28/README.md $V/README.md && { print -r -- "  README.md: still test 28's"; bad=1 }
[[ $bad == 0 ]] && print -r -- "the files: as expected" || { print -r -- "FAILED"; exit 1 }

m=$V/main.c
for l in 'int k = profile_find("", true, was, true, &prof, &prof_rep, &sc);' \
         'snprintf(prof.file, sizeof prof.file, "%s", was);' \
         "else if (ok && screen == SCR_FM1 && gu.who == WHO_SILENT && prof_choices >= 2 && touch_y < GUEST_HEAD_H &&" \
         'int k = profile_find(gu.name, silent, silent ? sel_silent : NULL, false, &prof, &prof_rep, &sc);' \
         'memcpy(s->silent_prof, sel_silent, sizeof s->silent_prof);   // (test 29)' \
         'memcpy(sel_silent, s->silent_prof, sizeof sel_silent);' \
         "case 'P': prof_pick(\"key P\"); break;" "case 'N': prof_next(); break;"; do
    grep -qF -- $l $m || { print -r -- "FAIL: main.c hasn't: $l"; exit 1 }
done
grep -q '"AISLING viz test 29"' $V/usb_descriptors.c || { print -r -- "FAIL: the USB name"; exit 1 }
print -r -- "main.c: tied in"

F=(-std=gnu11 -g -O1 -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -fno-sanitize-recover=undefined)
mkdir -p $O/obj
for f in ff.c ffunicode.c tone.c; do clang $F -I../test12/stub -I$V -c $V/$f -o $O/obj/${f:r}.o; done
# settings.c takes lcd.c's gamma table, and nothing else of lcd.c's: the table, lifted from it
{ print -r -- '#include "lcd.h"'; grep '^const uint8_t PANEL_GAMMA_BITS\[' $V/lcd.c } > $O/gamma.c
(( $(wc -l < $O/gamma.c) == 2 )) || { print -r -- "FAIL: PANEL_GAMMA_BITS not found in lcd.c"; exit 1 }
clang $F -I../test12/stub -I$V -c $O/gamma.c -o $O/obj/gamma.o
build() {   # $1 folder with profile.c gctl.c settings.c  $2 out
    clang $F -DGCTL_NO_LCD -I../test12/stub -I$1 -I$V check29.c $1/profile.c $1/gctl.c $1/settings.c $O/obj/*.o -o $2
}
OWN=(profile.c gctl.c settings.c)
mkdir -p $O/src
cp $V/${^OWN} $O/src/
build $O/src $O/c29

hdiutil create -size 16m -fs "MS-DOS FAT16" -layout MBRSPUD -volname AISLING $O/f16 > /dev/null
hdiutil create -size 64m -fs "MS-DOS FAT32" -layout MBRSPUD -volname AISLING $O/f32 > /dev/null
run() { $1 $V/PROFILES $O/f16.dmg $O/f32.dmg }
run $O/c29 || { print -r -- "FAILED: test 29's checks"; exit 1 }
print -r -- "the profiles, the page, the setting, the cards: as expected"

print -r -- "-- deliberate breaks, each to be caught"
B=(
    "profile.c@if (l \&\& !strncasecmp(name, p->match\[i\], l)) return true;@if (l \&\& !strncmp(name, p->match[i], l)) return true;@a match minding case"
    "profile.c@if (silent || !name || !name\[0\]) return silent \&\& p->silent;@if (silent || !name || !name[0]) return silent;@a named profile for a silent firmware"
    "profile.c@if (silent || !name || !name\[0\]) return silent \&\& p->silent;@if (silent || !name || !name[0]) return p->silent;@a silent profile for a firmware with no name that answered"
    "profile.c@else p->channel = (uint8_t)(n - 1);@else p->channel = (uint8_t)n;@the channel not from 1"
    "profile.c@(next ? passed : is_want)@(is_want)@the next not the next"
    "profile.c@strlen(fno.fname) < 16 \&\& !strchr(fno.fname, ' ')@strlen(fno.fname) < 16@a name with a space kept"
    "profile.c@        while (len \&\& buf\[len - 1\] != '\\\\n') len--;@        ;@a cut line half read"
    "profile.c@(AM_DIR | AM_HID | AM_SYS)@(AM_HID | AM_SYS)@a folder read as a profile"
    "profile.c@else profile_clear(p), memset(r, 0, sizeof \*r);@else memset(r, 0, sizeof *r);@a profile left in p when none fits"
    "profile.c@if (!took\[0\] \&\& first\[0\])@if (0)@no first when the one wanted is gone"
    "profile.c@else if (!knob \&\& word_num(t, \"off\", 0, 127, \&v)) n.off = (uint8_t)v;@else if (!knob \&\& word_num(t, \"off\", 0, 127, \&v)) n.on = (uint8_t)v;@an effect's off taken as on"
    "profile.c@            if (l == -2) why@            if (0) why@a layer that isn't one taken"
    "profile.c@        else if (p->n_match >= PROF_MATCHES) why = \"more than 4\";@        else if (p->n_match > PROF_MATCHES) why = \"more than 4\";@a fifth match run over"
    "gctl.c@        if (g->k >= 0 \&\& !p->knob\[g->k\].set) g->k = -1;@@a knob with nothing dragged"
    "gctl.c@    if (!g->l_drag \&\& (abs(x - g->lx0) >= GC_LAND_PX@    if (!g->l_drag \&\& (abs(x - g->lx0) >= 0@a tap on the landscape sent"
    "gctl.c@g->on\[c\] ? p->fx\[c\].on : p->fx\[c\].off@p->fx[c].on@an effect's second tap sent on"
    "gctl.c@    bool tap = ok \&\& c >= 0 \&\& !g->cell_left \&\& g->k < 0;@    bool tap = ok \&\& c >= 0 \&\& g->k < 0;@a touch slid off taken as a tap"
    "gctl.c@int v\[2\] = {axis(x, GC_LAND_W, false), axis(y, GC_LAND_H, true)};@int v[2] = {axis(x, GC_LAND_W, false), axis(y, GC_LAND_H, false)};@the pad's up upside down"
    "gctl.c@        g->cand = true;@        g->cand = false;@a wild reading not held"
    "gctl.c@        if (!live) {@        if (0) {@a knob sent with no FM-1"
    "settings.c@    if (strcmp(a->silent_prof, b->silent_prof)) return false;   // (test 29)@@the chosen profile not saved"
    "settings.c@            s->silent_prof\[0\] = 0;@@first not taken"
    "settings.c@strchr(v, '/') || strchr(v, ' ') ||@strchr(v, '/') ||@a name with a space taken"
)
caught=0
for b in $B; do
    parts=("${(@s:@:)b}")
    f=${parts[1]}; from=${parts[2]}; to=${parts[3]}; what=${parts[4]}
    mkdir -p $O/b; cp $O/src/*.c $O/b/
    sed "s@$from@$to@" $O/src/$f > $O/b/$f
    cmp -s $O/b/$f $O/src/$f && { print -r -- "FAIL: break didn't apply: $what"; exit 1 }
    build $O/b $O/mut 2> $O/mut.err || { cat $O/mut.err; print -r -- "FAIL: break doesn't build: $what"; exit 1 }
    if run $O/mut > $O/mut.out 2>&1; then
        print -r -- "FAIL: not caught: $what"; exit 1
    else
        caught=$((caught + 1)); print -r -- "caught: $what"
    fi
done
print -r -- "breaks caught: $caught of ${#B}"
rm -rf $O
print -r -- "test 29: as expected"
