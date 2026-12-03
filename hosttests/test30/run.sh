#!/bin/zsh
# Test 30's host checks (the controls page as four faders that follow the firmware, named by its screen reader, in
# the profile's colours), on the Mac, under AddressSanitizer + UBSan.
#   zsh run.sh
#
#   the same:   every file of test 29's is in test 30 byte for byte, but for README.md and the files that changed
#               (named below with how many lines)
#   check30.c   test 30's checks, the page's now as faders over a row (or two) of switches; and test 30's: follow,
#               show, names from reader and theme read (good and bad), a colour told from a note; the faders
#               following the firmware's CCs (its channel, not while dragged, h1's 0-100 both ways); the reader's
#               names and values; the pad moving a knob's fader; H1.TXT, SLOOP.TXT, JIANT.TXT, BAUDGIRL.TXT, FMINI.TXT, the other hub firmwares' and TEMPLATE.TXT's examples
#   main.c      the lines that tie it in, looked for
#   deliberate breaks of profile.c, gctl.c and settings.c, each to be caught
# Not checked here, because only the board can: the faders as drawn, the touch on the glass, and h1 itself.
set -e
HERE=${0:A:h}
cd $HERE
V=../../viz-test30
V29=../../viz-test29
O=$(mktemp -d)

bad=0
for f in $V29/*(.) $V29/PROFILES/*(.); do
    n=${f#$V29/}
    case $n in
        README.md|CMakeLists.txt|main.c|usb_descriptors.c|profile.c|profile.h|gctl.c|gctl.h|PROFILES/H1.TXT|PROFILES/SLOOP.TXT|PROFILES/TEMPLATE.TXT) ;;
        *) cmp -s $f $V/$n || { print -r -- "  DIFFERS: $n"; bad=1 } ;;
    esac
done
for f in $V/*(.) $V/PROFILES/*(.); do
    [[ -e $V29/${f#$V/} || ${f#$V/} == PROFILES/SLOOP.TXT || ${f#$V/} == PROFILES/JIANT.TXT || ${f#$V/} == PROFILES/BAUDGIRL.TXT || ${f#$V/} == PROFILES/FMINI.TXT || ${f#$V/} == PROFILES/CHORALRT.TXT || ${f#$V/} == PROFILES/CORALFLW.TXT || ${f#$V/} == PROFILES/FELUCCA.TXT || ${f#$V/} == PROFILES/X0X.TXT || ${f#$V/} == PROFILES/DINGHY.TXT || ${f#$V/} == PROFILES/B3ORGAN.TXT || ${f#$V/} == PROFILES/DOCK.TXT ]] || { print -r -- "  NEW AND NOT EXPECTED: ${f#$V/}"; bad=1 }
done
for pair in "CMakeLists.txt 30" "usb_descriptors.c 2" "main.c 29" "profile.c 74" "profile.h 16" "gctl.c 233" "gctl.h 79" \
            "PROFILES/H1.TXT 30" "PROFILES/TEMPLATE.TXT 15"; do
    n=${pair% *}; want=${pair#* }
    got=$(diff $V29/$n $V/$n | grep -c '^[<>]' || true)
    if [[ $got != $want ]]; then print -r -- "  $n: $got lines differ from test 29's, $want expected"; bad=1; fi
done
[[ -e $V/PROFILES/JIANT.TXT ]] || { print -r -- "  PROFILES/JIANT.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/BAUDGIRL.TXT ]] || { print -r -- "  PROFILES/BAUDGIRL.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/FMINI.TXT ]] || { print -r -- "  PROFILES/FMINI.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/CHORALRT.TXT ]] || { print -r -- "  PROFILES/CHORALRT.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/CORALFLW.TXT ]] || { print -r -- "  PROFILES/CORALFLW.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/FELUCCA.TXT ]] || { print -r -- "  PROFILES/FELUCCA.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/X0X.TXT ]] || { print -r -- "  PROFILES/X0X.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/DINGHY.TXT ]] || { print -r -- "  PROFILES/DINGHY.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/B3ORGAN.TXT ]] || { print -r -- "  PROFILES/B3ORGAN.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/DOCK.TXT ]] || { print -r -- "  PROFILES/DOCK.TXT: missing"; bad=1 }
[[ -e $V/PROFILES/SLOOP.TXT ]] || { print -r -- "  PROFILES/SLOOP.TXT: missing"; bad=1 }
cmp -s $V29/README.md $V/README.md && { print -r -- "  README.md: still test 29's"; bad=1 }
[[ $bad == 0 ]] && print -r -- "the files: as expected" || { print -r -- "FAILED"; exit 1 }

m=$V/main.c
for l in 'if (!own && gpage() && kind == 0xB0 && gctl_follow(&gc, ch, d1, d2) && log_knob)' \
         'if (gpage() && gctl_said(&gc, sd.text, sd.n)) {   // (test 30)' \
         '} else if (gpage() && prof.names_from[0] && now - where_last_ms >= NAMES_WHERE_GAP_MS) {' \
         'if (prof.names_from[0] && gu.who == WHO_GUEST) want_where_now();' \
         'char d[180];' \
         'int k = profile_find("", true, was, true, &prof, &prof_rep, &sc);' \
         "case 'P': prof_pick(\"key P\"); break;" "case 'N': prof_next(); break;"; do
    grep -qF -- $l $m || { print -r -- "FAIL: main.c hasn't: $l"; exit 1 }
done
grep -q '"AISLING viz test 30"' $V/usb_descriptors.c || { print -r -- "FAIL: the USB name"; exit 1 }
print -r -- "main.c: tied in"

F=(-std=gnu11 -g -O1 -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -fno-sanitize-recover=undefined)
mkdir -p $O/obj
for f in ff.c ffunicode.c tone.c; do clang $F -I../test12/stub -I$V -c $V/$f -o $O/obj/${f:r}.o; done
# settings.c takes lcd.c's gamma table, and nothing else of lcd.c's: the table, lifted from it
{ print -r -- '#include "lcd.h"'; grep '^const uint8_t PANEL_GAMMA_BITS\[' $V/lcd.c } > $O/gamma.c
(( $(wc -l < $O/gamma.c) == 2 )) || { print -r -- "FAIL: PANEL_GAMMA_BITS not found in lcd.c"; exit 1 }
clang $F -I../test12/stub -I$V -c $O/gamma.c -o $O/obj/gamma.o
build() {   # $1 folder with profile.c gctl.c settings.c  $2 out
    clang $F -DGCTL_NO_LCD -I../test12/stub -I$1 -I$V check30.c $1/profile.c $1/gctl.c $1/settings.c $O/obj/*.o -o $2
}
OWN=(profile.c gctl.c settings.c)
mkdir -p $O/src
cp $V/${^OWN} $O/src/
build $O/src $O/c30

hdiutil create -size 16m -fs "MS-DOS FAT16" -layout MBRSPUD -volname AISLING $O/f16 > /dev/null
hdiutil create -size 64m -fs "MS-DOS FAT32" -layout MBRSPUD -volname AISLING $O/f32 > /dev/null
run() { $1 $V/PROFILES $O/f16.dmg $O/f32.dmg }
run $O/c30 || { print -r -- "FAILED: test 30's checks"; exit 1 }
print -r -- "the profiles, the faders, the reader, the setting, the cards: as expected"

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
    # (test 30)
    "profile.c@else if (knob \&\& eq(t, \"follow\")) n.follow = true;@else if (eq(t, \"follow\")) n.follow = true;@follow taken on an effect"
    "profile.c@word_num(t, \"show\", 1, 999, \&v)@word_num(t, \"show\", 0, 999, \&v)@show 0 taken"
    "profile.c@if (\*h == '#' \&\& (h == first || !colour_at(h, le))) return h;@if (*h == '#' \&\& !colour_at(h, le)) return h;@a colour commented out read"
    "profile.c@if (\*h == '#' \&\& (h == first || !colour_at(h, le))) return h;@if (*h == '#') return h;@a colour taken as a note"
    "profile.c@        if (k < 0) return want;@        if (k < 0) continue;@a theme with a wrong part half kept"
    "profile.c@|| strchr(v, '.')) why@) why@a '.' in the names' word taken"
    "profile.c@    p->theme_set |= set;@    p->theme_set = set;@a second theme line undoing the first"
    "gctl.c@    g->n_row = n == 0 ? 0 : n <= GC_PER_ROW ? 1 : 2;@    g->n_row = n == 0 ? 0 : n < GC_PER_ROW ? 1 : 2;@six switches in two rows"
    "gctl.c@    if (n >= 2) g->order\[n++\] = GC_ALLOFF;@    if (n) g->order[n++] = GC_ALLOFF;@ALL OFF with one effect"
    "gctl.c@    bool back = ok \&\& c < 0 \&\& !g->moved \&\& g->ty0 < g->fader_h;@    bool back = c < 0 \&\& !g->moved \&\& g->ty0 < g->fader_h;@a lost touch going back"
    "gctl.c@ \&\& !g->moved \&\& g->ty0 < g->fader_h;@ \&\& !g->moved;@an empty switch place going back"
    "gctl.c@    if (abs(x - g->x0) >= GC_START_PX || abs(y - g->ty0) >= GC_START_PX) g->moved = true;@    if (abs(y - g->ty0) >= GC_START_PX) g->moved = true;@a sideways slide going back"
    "gctl.c@(g->y0 - y) \* 127@(y - g->y0) * 127@a fader upside down"
    "gctl.c@    if (ch != p->channel || v > 127) return false;@    if (v > 127) return false;@followed on any channel"
    "gctl.c@!k->set || !k->follow || k->cc != cc@!k->set || k->cc != cc@a knob that doesn't follow, following"
    "gctl.c@ || (g->k == i \&\& g->k_drag)) continue;@) continue;@followed while dragged"
    "gctl.c@    g->said\[i\]\[0\] = 0;@@a said value kept once the fader moved"
    "gctl.c@g->knob_sent\[i\] = false, g->said\[i\]\[0\] = 0;@g->said[i][0] = 0;@values kept as known when the names change"
    "gctl.c@ \&\& text\[w\] == '.') {@) {@HOMEWARD taken as names"
    "gctl.c@strncasecmp(text, nm, l)@strncmp(text, nm, l)@a value's name minding case"
    "gctl.c@ || text\[l\] != ' ') continue;@) continue;@DEPTHS taken as DEPTH"
    "gctl.c@(g->knob\[i\] \* k->show + 63) / 127@g->knob[i] * k->show / 127@a value not shown as h1 takes it"
    "gctl.c@            if (p->knob\[i\].set \&\& p->knob\[i\].cc == p->pad\[a\].cc) knob_is@            if (0) knob_is@the pad not moving its knob's fader"
    "gctl.c@    memset(g->name, 0, sizeof g->name);@@the reader's names kept once unplugged"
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
print -r -- "test 30: as expected"
