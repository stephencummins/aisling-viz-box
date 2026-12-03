# AISLING visualiser, test 30

Test 29 with a new controls page. The four knobs are now four tall faders side by side, like a mixer. They follow
the FM-1, take their names from the firmware's screen reader, and can be drawn in a profile's own colours.

Stephen: "Haunt, Pip, etc have their own names for the perametres. A bar you can drag any of the 4 on the
touchscreen would be nice. Or any other UI suggestion. Aim is to give people an SDK so they can add their own."

## The page

- **Four faders** fill the page from the top down to the switches (or to the bottom, when there are none), one per column (116 pixels wide). Put a finger
  anywhere in a column and drag up or down. The fader moves from where it is (there's no jump when you touch it),
  and the length of the track covers the whole 0-127. Its CC goes out as it moves. A fader with no knob in the
  profile is left empty and sends nothing.
- Each fader shows its **name** and its **value**, and a track filled from the bottom. A value is shown **grey** when
  the box doesn't know it yet: before it has been sent or heard back, or after the names change (another
  instrument).
- **The switches** run along the bottom: the profile's effects that are set, then ALL OFF when there are two or
  more. Six or fewer fit in one row, and up to eleven go in two rows, which makes the faders shorter. A profile
  with no effects has no row, and the faders take the whole page. A tap works as in test 29: on, off, all off.
- **Back to the picture:** a tap on the faders, that is a touch that moves less than 8 pixels. There's no LANDSCAPE
  switch any more (Stephen: "Take out Stop and ALL off too. and landscape ... unless they are needed?").
- **The pad** on the landscape works as in test 29. A pad axis on a knob's CC moves that knob's fader too.

## New profile lines

```
knob 1 = CUTOFF, cc 74, follow, show 100
                      follow:   the firmware's own CC coming back moves the fader (its knob turned on the FM-1)
                      show 100: the value shown as 0-100, as the firmware shows it (1-999; 0-127 if not said)
names from reader = HOME
                      the faders take the firmware's own names from its screen reader: "HOME. A. B. C. D"
                      names them, and "A 42" is knob 1's value as the firmware says it
theme = background #0C1B1F, text #E6F2EE, accent #3FD8B8, fader #22383E
                      the page in the profile's colours (any of the four; the box's own for the rest)
```

A `#` still starts a note, except that a `#` followed by six hex digits and then a comma, a space or the end of the
line is a colour. A line that starts with `#` is always a note, so the template's examples stay switched off. A
wrong theme line keeps none of its colours. Two theme lines add together.

## h1 (Handy-1)

`PROFILES/H1.TXT` is written from h1's code (app.c):

- h1's four knobs send CC 20-23 on channel 1, as `(k × 127 + 50) / 100` from its 0-100. The same CCs coming in set
  them, as `(v × 100 + 63) / 127`, and are not echoed back. So `follow` is safe, and `show 100` gives the number h1
  shows (the host checks prove this round trip for every value 0-100).
- h1's reader says `HOME. <four names>` on a WHERE and when the page changes, but not when the instrument changes
  (then it says only `COZY. TINE`). So the box asks for a WHERE when the controls page opens, and again whenever
  the reader says something that is neither names nor a knob's value (at most every 1.5 s). Each instrument (Haunt,
  Pip, …) has its own names. Found on the board: Cozy kept the last instrument's names until this.
- When the instrument changes, h1 changes its knobs without sending their CCs. The faders go grey (not known) when
  the names change and come back as soon as a knob is turned on either side.
- The pad: across is knob 1, up is knob 2. No switches, so the faders take the whole page. h1's sustain pedal
  (CC 64) and mod wheel (CC 1) are left out (both are off in h1 until its MIDI page turns them on), and so is STOP
  (CC 123).
- The colours are the box's choice for h1, not h1's own.

## SLOOP

`PROFILES/SLOOP.TXT` is written from SLOOP 2.8.5's README, GUIDE.md and `firmware/src/seq.c` (isod89/sloop-fm1, GPL;
nothing copied, only its MIDI chart):

- SLOOP doesn't answer the box's HELLO, so the profile is `match = silent`.
- It sends on channel 4, which SLOOP plays on the **selected** track (GLO > MIDI > OTHER = SEL, the default), so the
  faders set whichever track ALGORITHM has picked: FILTER (CC 74, starts at 64 = off), RES (71), REVERB (91) and
  DELAY (94), from the Felucca 1.1.5 CC map SLOOP uses. These are not the four knobs on SLOOP's screen, which change
  with its page and engine. (MIDI LEARN onto CC 20-23 was tried on paper and dropped, Stephen, 2 Dec.)
- SLOOP sends no CCs back, so nothing follows: a fader is grey until it is moved on the box, and SLOOP's own knobs
  never move the faders.
- The pad: across is the filter (low-pass to high-pass), up the reverb. No switches: SLOOP's REMOTE buttons (CC
  102-115) need a press and a release for each tap, and are off until GLO > MIDI 3 turns them on.
- The landscape's layers by channel: 1 (808 BOOM in a new project) the drone, 2 (RHODES) sequence 2, 3 (LOFI FLUTE)
  the lead, 10 (the drums) the sequence.
- The colours are the box's choice, not SLOOP's.

## JIANT

`PROFILES/JIANT.TXT` is written from JIANT FM V10.8.78's README and `firmware/src` (`midi_control.c`, `seq.c`,
`params.c`; juanjiant-bit/JIANT, GPL; nothing copied, only its MIDI chart and its starting values):

- Silent to the box's HELLO, so `match = silent`. With SLOOP.TXT on the card too, a tap on the firmware's name
  (the top of its page) switches between the two, and SETTINGS.TXT keeps the choice.
- Channel 2. JIANT's ROUT (GLO > SYSTEM) is CH1-6 by default: channels 1-6 play tracks 1-6 and 7-16 are ignored,
  so the faders set track 2 (VOICE at power-on). With ROUT = SEL every channel plays the selected track.
- The faders extend JIANT's screen rather than mirror it (Stephen, 2 Dec: "I like the idea this extends the UI,
  not just mirrors it"): CUTOFF (CC 102, starts at 127, open), RES (103), DRIVE (104) and SUSTAIN (105, starts at
  90): the post filter, drive and sustain that every engine has.
- The pad: the engine's own first two values, E1 and E2 (CC 16 and 17), whatever the engine.
- JIANT sends no CCs back, so nothing follows. Its notes reach the box only with MENU > CONTROL > MIDI OUT = ALL,
  each track on its channel: layers 1 (DRUM-X) the sequence, 2 (VOICE) the lead, 3 (ANIMAL) and 6 (FM6 EP)
  sequence 2, 4 (LOFI BYTEBEAT) and 5 (ANALOG BASS) the drone.
- The colours are the box's choice, not JIANT's.

## Baud Girl

`PROFILES/BAUDGIRL.TXT` is written from Baud Girl FM-1+VA version 102's online manual (baudgirl.com; not open
source, so only its MIDI chart's numbers are used):

- Silent to the box, so `match = silent`; a tap on the firmware's name cycles SLOOP, JIANT and BAUD GIRL.
- Channel 1 (her MIDI Channel is All by default). The strip is her first eight presets (PC 0-7 = presets 1-8).
- The faders are her own MIDI CC bank's four: CUTOFF 74 (brightness on FM), RES 71 (feedback on FM), ATTACK 73,
  RELEASE 72, all `follow`. Unlike SLOOP and JIANT she can send: with GLO > MIDI > Send CC = On (it starts Off) a
  parameter changed on her panel goes out as its CC, so turning her cutoff moves the box's CUTOFF fader.
- The pad: cutoff across, resonance up. No switches: her effects' on/off CCs are on her FX Channel (2), and a
  profile sends on one channel. No layers by channel: everything she plays is on channel 1.
- She can't be installed from the box (no Felucca update loader); M-Flasher only, and back the same way.
- The CC numbers are from a read of the manual's MIDI section that was summarised, not quoted; untried.
- On the board (FMb, 2 Dec): the box never met her over USB (no mount, the port started again as "unmet"), though the
  Mac sees her as an ordinary MIDI device (4C4A:C755, audio interfaces 0-2, MIDI 3-4). Cause not found; Stephen left
  it there and FMb went back to AISLING. The profile is untried.
- The colours are the box's choice, not hers.

## FMini-1

`PROFILES/FMINI.TXT` is written from FMini-1 v2.6.0's `firmware/src` (`fmini_app.c`, `ui_fmini.c`, `midi_control.c`;
ruppert/fmini-1, GPL; nothing copied, only its CC list):

- Silent to the box, so `match = silent`; a tap on the firmware's name cycles SLOOP, JIANT, BAUD GIRL and FMINI-1.
- Channel 1: its MIDI IN and CHANNEL are ALL by default. The strip is its first eight presets (PC 0-7).
- The CCs are those its GLO > MIDI SETTINGS > MIDI CC list gives out of the box; a line changed there stops answering.
- The faders put the filter beside the modulation mix, which its screen keeps on separate pages: CUTOFF (74),
  EMPHASIS (71), CONTOUR (44), MOD MIX (21). It sends no CCs back on the FM-1, so nothing follows.
- The pad: cutoff across, LFO RATE (22) up.
- Five switches, the Minimoog's own: MOD OSC (23), MOD FLT (24), GLIDE (25), LFO SQR (26), HIGH PASS (72), on from
  64. They're kept in each preset, so after a preset change a switch can need two taps.
- No layers by channel: one part, and every channel plays it.
- The colours are the box's choice (walnut and orange), not its own beige.
- Untried.

## The other hub firmwares

Written on 2 Dec for Stephen to try the next day, all from each firmware's own source (GPL; nothing copied, only its
MIDI chart). All are `match = silent`, so a tap on the firmware's name cycles every silent profile on the card. The
colours are the box's choice, after each firmware's own where it has one. All untried.

| File | Firmware | Channel | Faders | Follow needs | Pad (across, up) | Strip | Switches |
|---|---|---|---|---|---|---|---|
| `CHORALRT.TXT` | ChoralRoot 0.46 | 1 (chords) | CUTOFF 74, RES 71, LFO DEPTH 77, REVERB 91 | Options > MIDI CC = In + Out | cutoff, LFO RATE 76 | PC 0-7 (0 INIT) | none |
| `CORALFLW.TXT` | CoralFlower 0.7.1 | 1 (chords) | MOD WHEEL 1, EXPRESSION 11, BREATH 2, GLIDE TIME 5 | never sends CCs | mod wheel, breath | none (PC ignored) | SUSTAIN 64, GLIDE 65 |
| `FELUCCA.TXT` | Felucca 1.8.4 | 1 (T1) | CUTOFF 74, RES 71, DELAY 94, REVERB 91 | never sends CCs | PAN 10, DECAY 75 | PC 0-7 | none |
| `X0X.TXT` | X0X 1.3.1 | 2 (303A) | CUTOFF 16, RESO 17, ENV MOD 18, DECAY 19 | GLO > CC OUT = KNOBS | ACCENT 20, DRIVE 22 | none (PC ignored) | SQUARE 21 |
| `DINGHY.TXT` | Dinghy 0.6.1 | 1 (OMNI) | VOLUME 7, VIBRATO 1 (two only) | VOLUME: GLO > SELECT > VIBE LINK = ON | vibrato, volume | none | SUSTAIN 64 |
| `B3ORGAN.TXT` | setBfree B3 Organ 0.7.3 | 1 (upper) | SWELL 11, LESLIE 1, DRIVE 93, REVERB 91 | never sends CCs | Leslie, swell | PC 0-7 = programs 1-8 | VIBRATO 31, PERC 80, PERC SOFT 81, PERC FAST 82, PERC 2ND 83, OVERDRIVE 65 |
| `DOCK.TXT` | fm1-dock 1.0.1 | 1 (ALL) | CUTOFF 74, RES 71, ATTACK 73, RELEASE 72 | OPTIONS > KNOBS CC = ON | cutoff, MOD 1 | PC 0-7, the module's sounds | SUSTAIN 64 |

- ChoralRoot: a PC past the engine's pool is ignored. Its notes go out by default (chords 1, bass 2), so the
  landscape gets layers.
- CoralFlower: it has no CCs for its sound, so the faders are its performance controls (what they do depends on
  each sound's modulation). Layers: chords 1, bass 2, LAYER 3, DRUMS 10.
- Felucca: CC 74 / 71 are each engine's own (T1's ANALOG: cutoff and resonance); some engines have one or neither.
- X0X: the faders use 16 / 17, not the 74 / 71 aliases, because only 16 / 17 are sent back. Its notes go out only
  with GLO > NOTES OUT on.
- B3 Organ: no drawbars, because their CCs run backwards (127 pushes one in). LESLIE has three zones: slow,
  stopped, fast. Six switches plus ALL OFF make two rows.
- fm1-dock: the box can't change the module (that's SysEx). The faders' four CCs are the same in all three
  modules of the standard package, and they're exactly what the dock's knobs send with KNOBS CC on.
- Skiff was left out: its only firmware is a Happy Birthday practice piece.

`PROFILES/TEMPLATE.TXT` documents the new lines with switched-off examples.

## How it's done

- `gctl.c`, `gctl.h`: rewritten for the faders, the rows of switches, `gctl_follow` (a CC from the firmware),
  `gctl_said` (the reader's words), `gctl_name` and `gctl_value`, and the theme in the drawing.
- `profile.c`, `profile.h`: `follow`, `show`, `names from reader`, `theme`, and the note rule for colours. The
  log's description adds `, 4 following, names from the reader (HOME), a theme`.
- `main.c`: CCs from the FM-1 go to `gctl_follow`, and the reader's words to `gctl_said`, while a profile's page is
  up. Opening the page asks for a WHERE when the profile takes names from the reader. Key `n` logs each follow and
  each name or value heard.

### RAM

Test 30 uses 244 bytes more than test 29 (the names, the said values and the layout in the page; the names' word
and the colours in the profile).

| Build | Between the program and the stacks | Left after start-up (about) |
|---|---|---|
| standard (`build144`) | 7.4 KB (7,552 bytes) | 0.26 KB |
| HDMI (`build252`) | 7.8 KB (8,000 bytes) | 0.66 KB |

As in test 29, the start-up figure is worked out from the queue sizes, not measured on the board. The standard
build is now close to the edge: an out-of-memory panic at start-up would point here.

## Checked on the Mac

`hosttests/test30/run.sh`, under AddressSanitizer and UBSan:

- every file of test 29's is the same, apart from those changed (with their line counts); main.c's new lines are
  there;
- test 29's checks, with the page now faders over the switches: drags up and down, clamped, a wild reading held,
  an empty fader, no FM-1, a touch that slides off a switch, the switches in one row and in two (with the empty
  places doing nothing), none at all, one (no ALL OFF), and a tap on the faders going back (not a slide, a lost
  touch, a switch or an empty switch place);
- the new lines, good and bad (13 bad lines, the first one reported), and a colour told apart from a note;
- following: the profile's channel only, a knob that doesn't follow, not while it's being dragged, h1's 0-100 both
  ways for every value;
- the reader: names (a WHERE that repeats them changes nothing; new names make the values unknown), values in any
  case, a name as a whole word, text cut to fit, text that isn't NUL-ended, the instrument line and PAGE ignored, a
  profile without `names from reader` taking nothing;
- the pad moving its knob's fader;
- H1.TXT, SLOOP.TXT, JIANT.TXT, BAUDGIRL.TXT, FMINI.TXT, the seven in the table above and TEMPLATE.TXT's examples switched on;
- 47 deliberate breaks of profile.c, gctl.c and settings.c (24 of them new), each caught.

## Untried, and what to look for

On the board (HDMI build, 2 Dec): the faders drawn, h1's knobs moving them, the names arriving on opening, and
(after the fix) changing with the instrument. Still untried:

- that the standard build starts at all (the RAM, above);
- the whole-page faders and the tap back to the picture;
- whether a drag feels right.

Still known from test 29: when a guest's note runs out without a note off (`guest_expire`), it is let go on
channel 0's layer.

## The way back

Test 29's `build252/viz_test29.uf2`, or test 28's `build252/viz_test28.uf2`.
