# AISLING visualiser, test 28

Test 26, with one thing added: **the box records the FM-1's MIDI to the card**, as a file a DAW opens.
(Test 27, the clock, was dropped and isn't in this.)

Stephen: "write the MIDI recording feature for the VOXBOX". It records the notes the FM-1 sends, not its sound. A
file opened in Ableton plays back through whatever instrument it's given. To play it on the FM-1, send it back out.

## Using it

- On the FM-1, MIDI out must be on (its setup), as it already is for the box to follow the notes.
- **Tap `[ REC ]` at the left end of the status line** (the landscape, the FM-1's page, the effects, the pad).
  It turns red: `STOP WAIT` until the first note, then `STOP 1:23` counting from that note. Tap again to stop.
  For a few seconds it then says `SAVED 0001` (or `NO NOTES` if none came, and nothing is kept). The rest of the
  status line still opens calibration (MENU), as before.
- Or key `j` in the log, once to start and again to stop.
- The files go in a `MIDI` folder on the card: `REC0001.MID`, `REC0002.MID` and so on. A number already on the
  card is never written over.

## What the file is

- **Format 1, a track a channel.** A first track holds the tempo, then each channel that played has its own track,
  named "Channel 1", "Channel 2" and so on. AISLING's layers are channels, so they arrive in a DAW as separate clips.
- **It starts at the first note**, not at the tap.
- **The tempo is MIDI clock's: its first reading from the first note on** (120 if no clock came during the take), at
  480 ticks a quarter note. A reading is the clock's mean over its last 3 seconds (4 beats at 76), so the first
  comes 3 seconds after the clock starts. The FM-1 sends clock only while it plays (from its Start to its Stop). The
  log says what was taken, at STOP: `record: tempo 76 BPM, the clock's 11300 ms after the first note`, or
  `record: no MIDI clock during the take, so the file says 120 BPM`. The times are the real times. If the
  tempo changes during the take, the notes are still where they were played, but they drift off the bar lines.
- Notes, note offs, control changes, program changes, pressure and pitch bend are written; clock, start/stop and
  SysEx aren't. Notes still held at STOP (or at an all-notes-off, or MIDI stop) are let go there, so nothing hangs.

## How it's done (rec.c, rec.h, main.c, card.c)

- Core 1, which talks to the FM-1, stamps each message with the time it came (in the event's spare words). Core 0
  may be a frame or more behind, so a stamp taken there would blur the timing.
- While it records, rec.c writes each message as 8 bytes to `MIDI/REC0001.LOG`, a sector at a time, and syncs the
  file every 3 seconds. At STOP the log is read back twice and made into the `.MID`, then deleted. That costs about
  1.2 KB of RAM. The HDMI build has 9.6 KB between the program and the stacks (test 26 had 10.9), but about 7.3 KB
  of that is taken at start-up for the queues between the cores and the timers, so **about 2.3 KB is really spare**
  (worked out from the sizes, not measured on the board).
- The tempo: `on_clock` in main.c (core 1) keeps the times of the clock's last 16 beats. At each beat it takes the
  mean over the fewest of them that span 3 seconds (all 16, above 320 BPM). One beat's length is a few
  milliseconds out (the FM-1's own unevenness and the box's 1 ms USB frame). On a made-up clock with each F8 up to
  3 ms off, a mean over four beats still missed a whole BPM in some runs (a third of them at 120); over 3 seconds,
  none did. `rec_bpm` gives the mean, or 0 if the clock stopped more than 700 ms ago or hasn't run 3 seconds.
  rec.c writes the first reading it is given from the first note on, from a message or from its regular tick (the
  clock may come between messages). Before test 28's second build it took the reading at the first note only.
- **Power or card pulled while recording:** the log stays. The next time the box gets the card (start-up, LOOK
  AGAIN, back from the Mac) it makes the file from the log, losing at most the last 3 seconds.
- A recording is stopped and its file made before anything else takes the card or the FM-1: MOUNT ON MAC, LOOK
  AGAIN, the firmware page, the FM-1 unplugged, and the 1200-baud reboot. REC won't start with no card, a card on
  the Mac, or a firmware being installed.
- If a write fails, the recording ends there (`REC FAILED`, and the reason in the log). A card that stopped
  answering is then marked gone, as a failed save does (`card_check`, new in card.c).
- The log says how many messages were dropped during the take, if any were (the queue between the cores was full).
- The status line's screen SPI speed gave its room to REC. It is still in the log's snapshot.

How to build, load and go back is in [test 24's README](../viz-test24/README.md), with `viz_test28` for
`viz_test24`.

## Checked on the Mac

`zsh hosttests/test28/run.sh`: every other file the same as test 26's, apart from the counted lines. rec.c runs
with FatFs as the box builds it on FAT16 and FAT32 card images, under AddressSanitizer and UBSan. Each result is
read back by `midi.py` (a FAT reader and a MIDI file parser that owe nothing to FatFs or rec.c) and by
`fsck_msdos`:

- a short tune with the awkward cases (a note from before REC, velocity 0 as an off, a note struck again while
  held, an off with no on, a program change's one data byte, clock and start messages, a tempo change, a note held
  at STOP, all-notes-off, MIDI stop), against the file worked out by hand;
- 20,000 notes over four channels, the millisecond clock wrapping mid-take, and a gap of 67 minutes;
- numbering round a file already there, which is left alone;
- the power going mid-take, then the file made from the log on the next mount (160 to 200 of its 200 notes);
- the card pulled after each of the first 80 sector writes in turn: each card put back, what was left made into
  files without fault, and no log left over;
- a full card;
- the tempo: a reading before the first note left out, none at the note, the first one after it taken and later
  ones not; a clock that came only between messages (taken by the tick); and only readings before the note or out
  of range (120);
- main.c's own `on_clock` and `rec_bpm` (lifted out by run.sh), on made-up clocks landing on 1 ms USB frames:
  nothing for the first 3 seconds of a clock, then 76 throughout; 0 once it stops; a new run not using the old
  one's beats; within 0.6 of every quarter BPM from 20 to 300; and an uneven clock (each F8 up to 3 ms off), 500
  runs at every fourth BPM from 60 to 160 (the FM-1's range), every first reading right;
- 16 deliberate breaks of rec.c and 3 of the clock code, all caught.

Built (the third build, 28 Nov): `build144/viz_test28.uf2` (427520 bytes) and `build252/viz_test28.uf2`
(438272 bytes, HDMI). No warnings. On the board since 28 Nov (below).

## The third build: core 1 waits in RAM

The second build's rest didn't rest (see "The second build on the board", below). In the third, at the end of each
turn core 1 goes into `c1_wait`, which is in RAM (0x20000110 in both builds, checked in the disassembly: no calls
out, no flash). It waits for an event (`__wfe`), and whatever wakes it, it goes back to waiting until the USB
frame's timer has run. It sees that as Pico-PIO-USB's frame alarm (hardware alarm 2 of timer 0) being set for the
next frame. There's a 1.1 ms limit, looked at whenever something wakes it (the frame's interrupt does, every
millisecond; nothing in this build stops that timer). So core 1 runs its loop from flash about once a
millisecond, whatever keeps waking it.

`q` now steps through three ways, so one load compares them all. The board starts in the first:

| `q` | Core 1 between turns |
|---|---|
| start | waits in RAM for the next USB frame (the third build's) |
| once | pauses once a turn (the second build's rest) |
| twice | runs on (as up to the first build) |

The snapshot line now counts the pauses that ended as well as the turns:

    core 1 waits in RAM for the next USB frame ('q' for the next): 1000 turns a second, 214000 pauses ended; the flash cache ...

(numbers made up). Waiting, the turns should be about 1,000 a second. The pauses ended tell how often something
wakes core 1: about 1,000 a second if only the frame's interrupt does, far more if something else keeps setting
the event (not found in the code, below).

The third build is a new layout again, so compare the three ways within the one load, not with the second build.
Keep the scene the same for every snapshot (the landscape, the same palette, no blooms), wait five seconds after
each `q`, and note the prepare time as well as the step (it read 23 ms on the second build against 6 before,
unexplained). Then:

| Waits in RAM | Runs on | What it means |
|---|---|---|
| about 22 ms a step, misses far fewer | about 45 ms | core 1 in the cache was the cause |
| about 22 ms | about 22 ms | the layout moved and missed the clash: nothing learned about core 1 |
| about 45 ms, turns about 1,000, misses still about 588,000 | about 45 ms | not core 1: core 0's paint misses on its own, in this layout |

The misses are the number to watch: 588,000 a second at a few tenths of a microsecond each (recalled, not
measured) is about the extra 0.3 s a second the step takes.

## The second build: two fixes

Stephen: "fix both in test 28". (Fix 1 as below was the second build's; the third replaces its rest, and `q`
and the snapshot line are now as above. Fix 2 is the same in both.)

**1. The half-speed paint (and so the card that wouldn't mount).** Core 1 rests when it has nothing to do. At
the end of each turn round its loop it waits for an interrupt (`__wfe`). The USB frame's interrupt comes every
millisecond and does the transfers. Core 0 adding to a queue (an SEV) wakes it too. So it should turn about twice a
millisecond, not nonstop (on the board it didn't: below). While a firmware is being put on the FM-1 it runs on as
before.

Why this, deduced and not measured: in the HDMI build the paint runs from flash, through the 16 KB cache both cores
share. Core 1's loop runs from flash too, nonstop. Test 28's layout, it seems, put the two where they fight over
the same cache lines, and test 26's happened not to. Resting core 1 should end the fight whatever the layout, so
the next edit that moves the code shouldn't bring it back. Putting the paint in RAM instead would need more than
the 2.3 KB spare.

The cost: core 0's plain flags to core 1 (a control change due, the FM-1's page wanted) wait at most a millisecond
for the next frame. The FM-1's messages are handled, and stamped, as they were: straight after the interrupt that
brought them.

What to look for: the start-up log's step time back near test 26's 22 ms and 34 frames a second on the landscape,
and the lent card mounting on the Mac. **To compare on the spot: key `q` in the log** switches core 1 between
resting and running on. The snapshot (any key that isn't one) has a new line:

    core 1 rests between USB frames ('q' for the other): 2000 turns a second; the flash cache 99.1% hits, 40000 misses a second

(numbers made up). Resting, the turns should be at least 2,000 a second (two a USB frame; more when core 0 adds
to a queue); running on, many times that. After a `q`, wait about five seconds before the next snapshot: the step
time is an average over the last few seconds. The cache counts are both cores', cleared every half second. Then:

| Resting | Running on | What it means |
|---|---|---|
| about 22 ms a step, fewer misses | about 44 ms, more misses | the guess is right: that was the cause |
| about 22 ms | about 22 ms | this layout happens to miss the clash: nothing learned, and resting is insurance |
| about 44 ms | about 44 ms | the guess is wrong: the cause is elsewhere |

**2. The tempo.** As above: the first clock reading from the first note on, not the reading at the note, and a
mean over 3 seconds, not four beats. What AISLING 1.6.1's source says (`amb.c`): the FM-1 sends clock only while
it plays, from its Start to its Stop, with MIDI out on (and not while it follows a clock from outside), as cable
0, single byte, as the box reads it. So REC0001's first 8 seconds, it seems, came before the FM-1's Start (perhaps
played on its keys), with no clock until the chord and the sixteenths. Worked out, not tried: the second build
would have written 76 for that take, from a reading about 11 seconds in. A take with no Start in it still says
120, and the log line says which it was.

## On the board (2026-11-28)

Loaded on Stephen's word (the HDMI build). It starts, meets the FM-1 and finds the card. **One recording made:
`SAVED 0001`.** Then **the lent card would not mount on the Mac**: the Mac's check of it passed, then FSKit gave up
activating it after 20 seconds (error 60, timed out), twice, having read about 3.8 MB each time (the FAT of a 32 GB
card is about 3.8 MB): the box answered at about 190 KB a second. The Mac wrote nothing.

The likely reason: **the paint steps at half test 26's speed**, 44 to 46 ms a step and 19 frames a second on the
landscape, where test 26 on the same box, same palette, no blooms, was 22 ms and 34 (the start-up log showed it
and it was missed). Test 28 changes nothing in the step's timing window, and `land_step`, `land_prepare` and
`pump` compile to the same instructions as test 26's; only their addresses moved (0x5F4 bytes later). In the HDMI
build the paint runs from flash (hot.h), through the cache core 1 shares, so the guess is that the new layout
misses that cache far more. **Test 26 loaded again the same evening, on the same box: 22 ms, 34 frames a second.**
So it is test 28's build. Test 26 went back on the board (since then, the second build has: below).

With test 26 on, the lent card mounted on the Mac, and `MIDI/REC0001.MID` (1,955 bytes, no log
left) read back clean through `midi.py`'s parser: format 1, a tempo track and channels 1 to 3, 26.1 seconds from the
first note.

| Channel | What was in it |
|---|---|
| 1 | one chord, D2 D3 A3 C4 F4 (D minor 7, the chord the FM-1's screen showed), held from 8.1 s to STOP |
| 2 | 164 notes on D3, A3 and D4, a sixteenth apart, velocities 77 to 120, from 8.1 s |
| 3 | 45 notes from G4 to C6, all in D minor, velocity 90, from the first note |

- **The tempo says 120, not 76.** Worked out from the code, not seen: 120 is what rec.c writes when `bpm_now()`
  gives 0, as it does with no MIDI clock in the 700 ms before the first note. That first note (channel 3) came
  8.1 s before the chord and the sixteenths, so the tempo was read before the piece was fully going. If the FM-1
  only sends clock once it is, every take that starts this way will say 120. The better way: take the tempo from
  the first clock reading during the take, not at the first note (done in the second build, above). AISLING's
  source says the FM-1 sends clock only while it plays (above). Messages dropped in this take: the STOP log wasn't kept, but all 92 of channel 2's
  sixteenths are there with no gap. The notes are at their real times, so at 120 the bar lines
  don't fall on the music. A copy with the tempo set to 76 and the ticks scaled to match (same real times) was made
  on the Mac, not on the card: `REC0001-76bpm.MID`.
- **The timing:** channel 2's 92 sixteenths fit a steady 76.05 BPM, each within 3 ms of it (median 1.3 ms). How
  much of that is the FM-1 and how much the box isn't known.
- Not opened in Ableton. REC0002 was (below).

## The third build on the board (2026-11-28)

Loaded on Stephen's word ("load"), the HDMI build, verified. It starts, meets the FM-1 ("DUB-1 FM-1", MIDI in and
out open) and reads the card (30436 MB, "SD32G"). **The paint is back to full speed.** All three ways in the same
load, on the same scene (the landscape, palette heather, ground vellum, no blooms, no MIDI), each snapshot five
seconds or more after its `q`:

| | Waits in RAM (start) | Pauses once a turn | Runs on |
|---|---|---|---|
| core 1's turns a second | 999 | 237,951 | 239,930 |
| pauses ended a second | 2,000 | 237,951 | 0 |
| flash cache misses a second | about 31,000 | 483,937 | 485,692 |
| hits | 99.9% | 99.6% | 99.6% |
| step | 20 to 21 ms | 44 to 45 ms | 46 ms |
| prepare | 5 ms | 10 ms | 11 ms |
| frames a second (landscape) | 37 | 17 | 17 |

So **core 1 in the flash cache was the cause** (the first row of the table above), and waiting in RAM puts it
right: a little better than test 26's 22 ms and 34 frames. The pauses: waiting in RAM, about two a USB frame end
(the frame's interrupt). Pausing once a turn, every pause ends at once, so whatever sets core 1's event comes from
its own turn round the loop (an SEV sets the core's own event as well as the other's), not from core 0. Which call,
isn't known. Left waiting in RAM.

**The lent card mounted on the Mac** (MOUNT ON MAC, the same evening), as "NO NAME", FAT32, 30 GB free: `MIDI/REC0001.MID`
(1,955 bytes), `SETTINGS.TXT` and `FM1/`. The box's log then: "ON THE MAC", the Mac had read 4,631 KB and written
1,501 KB (macOS's own `.fseventsd`; nothing of the box's was changed), and the paint still at 37 frames a second.

**A second take, REC0002, says 76 BPM: fix 2 works.** Recorded by Stephen with the FM-1's clock running (the box
counted 1,070 clocks, 370 notes, none dropped; the log wasn't being read, so its "record:" lines, with when the
tempo was taken, were lost). Read on the Mac after an eject and MOUNT ON MAC (copied off, nothing written):
`MIDI/REC0002.MID`, 2,696 bytes, parsed clean by `midi.py`'s parser: format 1, 480 ticks a beat, tempo 789,473
microseconds a beat (76.00), 30.2 seconds.

| Channel | What was in it |
|---|---|
| 1 | one chord of five notes, 36 to 64, at 10.3 s |
| 2 | 278 notes from the first note: 153 sixteenths in a row, not one missing |
| 3 | 37 notes, 70 to 81, velocity 90, from 2.5 s |

Channel 2's sixteenths fit a steady 76.04 BPM, a median of 0.6 ms off it, 5.8 at most. Written at 76, a take
drifts from the grid by about 0.05%: some 15 ms over these 30 seconds. REC0001 was still there, unchanged.

In the earlier session the card went back to the box without an eject on the Mac. The Mac then kept a mount it
couldn't reach (`diskutil` hung on it) until it was ejected in Finder. Eject first.

**Opened in Ableton Live 12** (Stephen, the same evening). REC0002, dragged into the Arrangement, came in as three
MIDI tracks, "Channel 1" to "Channel 3": the Drone, the Sequence and the Lead. Skellig's Sequence 2 is at level 0
and sends nothing, so there's no channel 4; the first track, the tempo, isn't a track in Live. The set's tempo
became 76.00, from the file. Channel 2's clip runs 10 bars (38¼ beats, rounded up to a bar). In its piano roll, its
figures keep the same place against the grid from bar 1 to bar 10: by eye, nothing drifts.

The key list's `q` line still has the second build's wording; left so the source matches the board.

## The second build on the board (2026-11-28)

Loaded on Stephen's word ("load"), the HDMI build. It starts, meets the FM-1 and reads the card (30436 MB,
"SD32G"). **Fix 1 didn't work as built: core 1 doesn't rest.**

| | Resting (`q`) | Running on |
|---|---|---|
| core 1's turns a second | 214,713 | 219,285 |
| step | 45 ms | 45 ms |
| frames a second (landscape) | 14 | 14 |
| flash cache misses a second | about 588,000 | about 588,000 |
| hits | 99.5% | 99.5% |

So the `__wfe` comes straight back nearly every turn: something keeps setting core 1's event. Which, isn't known.
The SEVs in this build were gone through (the alarm pool's interrupt, the queues, `mutex_exit` and what calls it,
`sleep_until`, the core 1 launch; RP2350's spin locks don't SEV) and none fires every turn. And the guess wasn't
tested, since core 1 never stopped.

Against the guess: **test 26's core 1 runs on too**, yet test 26 steps at 22 ms. So core 1 can't be the whole cause.
Test 28's `.text` is 8,120 bytes bigger, which moves everything after it; `land.c` compiles the same. A count of
which hot functions share cache sets, from the disassembly, was inconclusive. "Prepare" read 23 ms against 6 before,
on what may have been a different scene.

Fix 2 is untried: it needs a take with the FM-1's Start in it. The card on the Mac is untried: it needs MOUNT ON MAC.
Nothing is committed.

## Untried, and what to look for

Of the list below, the REC tap, the timing, MIDI clock and Ableton have been tried, on two takes (see above). The
rest haven't:

- the REC tap and its status line (the line's other parts moved right to make room);
- the timing of real playing (the files should line up with what was played, give or take a millisecond; a
  26-second take: within 3 ms of a steady tempo; a 30-second one: within 5.8 ms, median 0.6);
- MIDI clock: the first take had none at its first note, so it says 120. The second build takes the first reading
  during the take, 3 seconds after the FM-1's Start at the soonest: REC0002 says 76;
- the card's write every 3 seconds (a sync takes tens of milliseconds and may show as a brief stutter in
  the landscape);
- that Ableton opens the files and puts each layer on its own track: it does, with the tempo (Live 12);
- STOP, and the start-up making of a cut-short take, hold core 0 while the file is made: on a long take perhaps
  a second or two with the screen still;
- the tempo is one reading in whole BPM (a mean over 3 seconds), so a clock a fraction of a BPM off puts a long
  take off the grid (REC0001's ran at 76.05, so written as 76 it is a sixteenth out after about 5 minutes);
- the recording carries on, with nothing to show it, on the calibration and card pages; and the time on the
  status line stands still while a flash is over the landscape.

Not run: test 12's checks of the card block of main.c. `card_got` and `card_do` each gained a line (stop the
recording, make a cut-short one); the rest of that block is test 26's.

## The way back

Test 26's `build252/viz_test26.uf2`.
