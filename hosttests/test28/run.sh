#!/bin/zsh
# Test 28's host checks (MIDI recording to the card), on the Mac, under AddressSanitizer + UBSan.
#   zsh run.sh
#
#   the same:   every file of test 26's is in test 28 byte for byte, but for README.md and the files that changed
#               (named below with how many lines); rec.c and rec.h are the only new ones.
#   check28.c   rec.c with FatFs as the box builds it, on card images (FAT16, FAT32) made by hdiutil, never attached:
#               a tune with every awkward case, the tempo coming after the first note (or only before it, or never),
#               an hour with the clock wrapping, numbering round files already there,
#               the power going, the card pulled after every number of writes, a full card
#   beats.c     main.c's on_clock and rec_bpm (lifted from it), the tempo a recording takes, against made-up clocks
#   midi.py     a FAT reader and a MIDI file parser that owe nothing to FatFs or rec.c; fsck_msdos on the cards
#   deliberate breaks of rec.c, each to be caught
# Not checked here, because only the board can: the buttons, the status line, the timing of real playing, and that
# a DAW opens the files.
set -e
HERE=${0:A:h}
cd $HERE
V=../../viz-test28
V26=../../viz-test26
O=$(mktemp -d)

bad=0
for f in $V26/*(.); do
    n=${f:t}
    case $n in
        README.md|CMakeLists.txt|main.c|usb_descriptors.c|card.c|card.h) ;;
        *) cmp -s $f $V/$n || { print -r -- "  DIFFERS: $n"; bad=1 } ;;
    esac
done
for f in $V/*(.); do
    [[ -e $V26/${f:t} || ${f:t} == (rec.c|rec.h) ]] || { print -r -- "  NEW AND NOT EXPECTED: ${f:t}"; bad=1 }
done
for pair in "CMakeLists.txt 32" "usb_descriptors.c 2" "main.c 215" "card.c 2" "card.h 1"; do
    n=${pair% *}; want=${pair#* }
    got=$(diff $V26/$n $V/$n | grep -c '^[<>]' || true)
    if [[ $got != $want ]]; then print -r -- "  $n: $got lines differ from test 26's, $want expected"; bad=1; fi
done
[[ $bad == 0 ]] && print -r -- "the files: as expected" || { print -r -- "FAILED"; exit 1 }

F=(-std=gnu11 -g -O1 -Wall -Wextra -Wno-unused-parameter -fsanitize=address,undefined -fno-sanitize-recover=undefined)
for f in ff.c ffunicode.c; do clang $F -I$V -c $V/$f -o $O/${f:r}.o; done
build() { clang $F -I$V check28.c $1 $O/{ff,ffunicode}.o -o $2 }   # $1 rec.c  $2 out
build $V/rec.c $O/c28

hdiutil create -size 16m -fs "MS-DOS FAT16" -layout MBRSPUD -volname AISLING $O/f16 > /dev/null
hdiutil create -size 64m -fs "MS-DOS FAT32" -layout MBRSPUD -volname AISLING $O/f32 > /dev/null

fsck() {   # $1 image
    local at=$(python3 -I ../test12/fat.py $1 info | sed 's/.*at sector \([0-9]*\):.*/\1/')
    dd if=$1 of=$O/vol.img bs=512 skip=$at 2> /dev/null
    fsck_msdos -n $O/vol.img > $O/fsck.out 2>&1 && ! grep -v '^\*\* ' $O/fsck.out | grep -qiE "orphan|lost|cross|invalid|error|mismatch|out of range"
}
dump() { python3 -I midi.py $1 dump $2 }
expect() {   # $1 what  $2 got  $3 wanted
    [[ $2 == $3 ]] || { print -r -- "FAIL: $1:"; diff <(print -r -- $3) <(print -r -- $2) | head; return 1 }
}

all() {   # $1 program
    local p=$1 i s
    for i in f16 f32; do
        for s in tune tempo long numbers plug full; do $p $s $O/$i.dmg $O/$i.$s || return 1; done
        for s in tune tempo long numbers; do fsck $O/$i.$s || { print "FAIL: $i $s: fsck"; return 1 }; done
        expect "$i tune's files" "$(python3 -I midi.py $O/$i.tune list)" "REC0001.MID REC0002.MID" || return 1
        expect "$i REC0001" "$(dump $O/$i.tune REC0001.MID)" "$(< tune1.want)" || return 1
        expect "$i REC0002" "$(dump $O/$i.tune REC0002.MID)" "$(< tune2.want)" || return 1
        expect "$i tempo's files" "$(python3 -I midi.py $O/$i.tempo list)" "REC0001.MID REC0002.MID REC0003.MID" || return 1
        for n in 1 2 3; do
            expect "$i tempo REC000$n" "$(dump $O/$i.tempo REC000$n.MID)" "$(< tempo$n.want)" || return 1
        done
        dump $O/$i.long REC0001.MID > $O/long.txt || return 1
        expect "$i long: notes on" "$(grep -c ' 9[0-3] ' $O/long.txt)" 20001 || return 1
        # 5,000,000 ms at 120: 4,800,000 ticks; note 19999 on channel 4 at 999,950 ms: 959,952 ticks
        grep -q '^1 4800000 90 60 1$' $O/long.txt && grep -q '^4 959952 93 79 80$' $O/long.txt ||
            { print "FAIL: $i long: the times"; return 1 }
        expect "$i numbers' files" "$(python3 -I midi.py $O/$i.numbers list)" "REC0001.MID REC0002.MID REC0003.MID" || return 1
        expect "$i plug's files" "$(python3 -I midi.py $O/$i.plug list)" "REC0001.LOG" || return 1
        $p recover $O/$i.plug $O/$i.rec || return 1
        fsck $O/$i.rec || { print "FAIL: $i recover: fsck"; return 1 }
        expect "$i recovered files" "$(python3 -I midi.py $O/$i.rec list)" "REC0001.MID REC0002.MID" || return 1
        dump $O/$i.rec REC0001.MID > $O/rec.txt || return 1
        # synced every 3 s of a 20 s recording: no more than the last 3.x s (some 34 notes) lost
        s=$(grep -c ' 90 ' $O/rec.txt)
        (( s >= 160 && s <= 200 )) || { print "FAIL: $i recovered $s notes of 200"; return 1 }
    done
    $p pull $O/f16.dmg $O/pull.out || return 1
}

all $O/c28 || { print -r -- "FAILED: test 28's checks"; exit 1 }

{ awk '/^static void on_clock\(void\) \{/,/^}/' $V/main.c; awk '/^static int rec_bpm\(void\) \{/,/^}/' $V/main.c } > $O/clock.inc
[[ $(grep -c '^}' $O/clock.inc) == 2 ]] || { print -r -- "FAIL: on_clock and rec_bpm not found in main.c"; exit 1 }
clang $F -I$O beats.c -o $O/beats && $O/beats || { print -r -- "FAILED: the clock's tempo"; exit 1 }
cp $O/clock.inc $O/clock.good
for brk in "s/        clock_beats16 = 0;//@the last run's tempo kept at a stop" "s/< 3000000u \&\& k < b/< 0u \&\& k < b/;s/span >= 3000000u ||/span >= 0u ||/@one beat, not the last 3 s" \
           "s/time_us_32() - last > 700000 || //@a stopped clock's tempo still given"; do
    sed "${brk%%@*}" $O/clock.good > $O/clock.inc
    cmp -s $O/clock.inc $O/clock.good && { print -r -- "FAIL: clock break didn't apply: ${brk#*@}"; exit 1 }
    clang $F -I$O beats.c -o $O/beats && ! $O/beats > /dev/null || { print -r -- "FAIL: not caught: ${brk#*@}"; exit 1 }
    print -r -- "caught: ${brk#*@}"
done

print -r -- "-- deliberate breaks, each to be caught"
N=("velocity 0 taken for a note-on" "held notes left on at the end" "a track's length not patched"
   "system messages written" "a program change given two data bytes" "an old file written over"
   "never synced" "the log not deleted" "a note struck again not let go first" "the tempo taken as 120"
   "all notes off ignored" "a delta time's top byte lost"
   "only a tempo logged before the first note used" "a tempo from before the first note taken"
   "the clock between messages missed" "a later tempo taken")
E=(
    's/if ((st \& 0xF0) == 0x90 \&\& d2) {/if ((st \& 0xF0) == 0x90) {/'
    's/        let_go(ticks(last, zero, bpm), ch);//'
    's/f_write(\&mf, n, 4, \&done) != FR_OK || done != 4 ||/(done = 4, 0) ||/'
    's/if (r.st < 0x80 || r.st >= 0xF0 || (r.st \& 15) != ch) continue;/if (r.st < 0x80 || (r.st < 0xF0 \&\& (r.st \& 15) != ch)) continue;/;s/(st >= 0xF0 \&\& st != 0xFC)/(0)/'
    's/if (kind != 0xC0 \&\& kind != 0xD0) byte(r.d2);/byte(r.d2);/'
    's/if (a == FR_NO_FILE \&\& b == FR_NO_FILE) break;/break;/;s/FA_WRITE | FA_CREATE_NEW/FA_WRITE | FA_CREATE_ALWAYS/'
    's/now - sync_ms < REC_SYNC_MS/1/'
    's/        FRESULT fr = f_unlink(log);/        FRESULT fr = FR_OK;/'
    's/                if (is_held(r.d1)) note(at, ch, r.d1, 0, false);.*//'
    's/if (!tempo \&\& b >= 20 \&\& b <= 999) bpm = b, tempo = true;//'
    's/if (kind == 0xB0 \&\& (r.d1 == 120 || r.d1 == 123)) let_go(at, ch);//'
    's/for (int s = 21; s > 0; s -= 7)/for (int s = 14; s > 0; s -= 7)/'
    's/if (!tempo \&\& b >= 20/if (!any \&\& b >= 20/'
    's/if (timed || !noted || bpm < 20/if (timed || bpm < 20/'
    's/    if (on \&\& !tempo_in(now, bpm)) return false;//'
    's/if (timed || !noted || bpm < 20/if (!noted || bpm < 20/'
)
caught=0
for i in {1..${#N}}; do
    sed "${E[$i]}" $V/rec.c > $O/rec.c
    cmp -s $O/rec.c $V/rec.c && { print -r -- "FAIL: break $i didn't apply: ${N[$i]}"; exit 1 }
    build $O/rec.c $O/mut 2> $O/mut.err || { cat $O/mut.err; print -r -- "FAIL: break $i doesn't build"; exit 1 }
    if all $O/mut > $O/mut.out 2>&1; then
        print -r -- "FAIL: not caught: ${N[$i]}"; exit 1
    else
        caught=$((caught + 1)); print -r -- "caught: ${N[$i]}"
    fi
done
print -r -- "breaks caught: $caught of ${#N}"
rm -rf $O
print -r -- "test 28: as expected"
