# AISLING visualiser, test 29

Test 28 with one thing added: **profiles**. A profile is a text file on the card that tells the box what another
firmware's controls are, so the box can play firmwares other than AISLING.

Stephen: "could it be made to be compatible with any Firmware? If people included a config?", then "Write test 29
with the config files".

Up to test 28, the box told AISLING apart from anything else (test 13). It sent any other firmware nothing beyond
the screen reader's HELLO and WHERE. Its pieces, knobs, effects and pad all send AISLING's CCs, and on another
firmware those CCs land on unrelated controls. With a profile, the strip's cells, a controls page and the pad send
that firmware's own messages.

## Using it

- Put a `PROFILES` folder on the card, with one `.TXT` file for each firmware (any name). Two are included:
  `ZODIAC.TXT`, and `TEMPLATE.TXT`, which documents every kind of line (it does nothing as it comes).
- Plug in the FM-1 running that firmware. The box picks the profile whose `match` fits the name the firmware gives
  in reply to the HELLO. The log says which: `profile (plugged in): PROFILES/ZODIAC.TXT (ZODIAC) for ZODIAC:
  channel 1, 8 pieces, 0 knobs, 0 effects, no pad, 0 layers by channel`.
- **The strip**: its eight cells are the profile's pieces. A tap sends the piece's program change (or CC) on the
  profile's channel. A program change that comes back from the firmware lights the matching cell.
- **The controls page**: when the profile has a knob or an effect, a tap on the firmware's page opens it, where
  AISLING's effects page would be. The top row holds four knobs; drag one sideways and it sends its CC 0-127 (300
  pixels covers the whole range, as on AISLING's knobs). Below are ten switches: a tap sends the effect's "on"
  value, a second tap its "off". ALL OFF switches off every effect that is on, and LANDSCAPE goes back to the
  picture.
- **The pad**: dragging on the landscape sends "pad across" and "pad up", 0-127 over the width and height of the
  picture (up gives higher values), as AISLING's pad does. A tap or a hold still does what it did.
- **The layers**: `layer N = lead` says that channel N's notes paint the lead layer, and so on. Channels not named
  paint by pitch, as in test 13.
- Keys in the log: `P` looks at the card's profiles again (after editing one over USB, say), and `N` moves to the
  next silent profile.

### A firmware that doesn't answer the HELLO

Many won't. The box calls these "silent" and can't tell them apart, so a profile for one says `match = silent`.
With two or more silent profiles on the card:

- the firmware's page shows the profile's name at the top, with `TAP THE NAME: THE NEXT PROFILE`;
- a tap on that name (the top 24 pixels) moves to the next silent profile in the folder's order, wrapping round at
  the end; `N` in the log does the same;
- the choice is kept in SETTINGS.TXT as `silent_profile = ZODIAC.TXT` (or `first`), so it survives a restart. A
  file name with a space in it, or longer than 15 characters, is kept by its 8.3 name (`LONGSI~1.TXT`), because
  that's what the settings line takes.

With only one silent profile on the card, it's used and the page says `FROM ITS PROFILE`.

## The profile file

```
match = ZODIAC            the start of the name the firmware gives itself, any case (up to 4 match lines)
match = silent            ... or: a firmware that doesn't answer at all
name = SLOOP              what the box calls it (else the first match)
channel = 1               the channel the box sends on, 1-16 (1 if not said)
layer 1 = drone           channel 1's notes paint the drone (drone, sequence, lead, sequence2, or pitch)
piece 1 = ARIES, pc 0     a strip cell, 1-8: a name and a program change ...
piece 2 = FILL, cc 64 127 ... or a CC and its value
knob 1 = CUTOFF, cc 74    a knob, 1-4 (start N: where it starts; 64 if not said)
effect 1 = DELAY, cc 80   a switch, 1-10 (on N, off N: 127 and 0 if not said)
pad across = CUTOFF, cc 74
pad up = RES, cc 71
```

`#` starts a note. Numbers are written the way manuals usually write them: channels and items count from 1, CCs and
program changes from 0. A line the box can't use is counted and the first such line is logged (`2 lines not used;
the first, line 18: channel: want 1-16`); the rest of the file still counts. A file with no `match` line is not
used. Only the first 3 KB of a file is read, and a line cut off at that point is dropped, not half read.

## Profiles for other firmwares

Any firmware can have a profile, written from its MIDI chart. For the ones on the hub: SLOOP, JIANT FM, Skiff and
Felucca are GPL, so their CCs and program changes can be read from their source. Baud Girl isn't open source, so
hers would have to come from her manual. Most of these will be silent, so the tap on the name matters.

Zodiac's profile is checked against its code (`app.h`: it calls itself ZODIAC, takes program changes 0-11 on any
channel, and sends no MIDI). **The strip has eight cells, so only the first eight signs are there (ARIES to
SCORPIO).** Zodiac sends no notes, so the landscape paints nothing from it.

There's no profile for Handy-1: its code isn't on the MacBook.

## How it's done

- `profile.c`, `profile.h`: the parser and the matching, with no hardware in them, and `profile_find`, which reads
  the card's PROFILES folder with FatFs. Every `.TXT` file is read so the matches can be counted (that count is how
  the box knows there's a choice), and then the chosen one is read again. Folders, hidden files and other
  extensions are skipped.
- `gctl.c`, `gctl.h`: the controls page and the pad, built the same way as `perf.c` (main.c feeds the touch in and
  sends what's asked for). The drawing is left out of the host build (`GCTL_NO_LCD`).
- `guest.c`, `guest.h`: the firmware's page shows the profile's name and what a tap does. The strip text below
  says `ZODIAC: PLAYED FROM ITS PROFILE ON THE CARD`.
- `settings.c`, `settings.h`: the `silent_profile` line.
- `main.c`: picks the profile when a firmware is heard (or not), when the card comes in, and on `P`; sends the
  pieces, knobs, effects and pad on core 1, as for AISLING; handles the tap on the name.

### RAM

The HDMI build had little to spare in test 28: 9.6 KB between the program and the stacks, of which about 7.3 KB
goes at start-up to the queues between the cores (4.4 + 2.3 + 0.4 KB) and the USB timer. Test 29's own RAM came to
about 2.4 KB at first, which left less than start-up needs. It's now 1.4 KB:

- a profile is read into the settings file's 3 KB buffer (both run on core 0, one after the other), rather than a
  buffer of its own;
- moving to the next silent profile finds it straight into the profile in use, rather than into a second copy.

| Build | Between the program and the stacks | Left after start-up (about) |
|---|---|---|
| standard (`build144`) | 7.6 KB | 0.5 KB |
| HDMI (`build252`) | 8.0 KB | 0.9 KB |

The start-up figure is worked out from the queue sizes in the program (34 × 129, 256 × 9, 49 × 9, 1 × 9 bytes)
and the malloc overheads, not measured on the board. If the box stops at start-up with an out-of-memory panic,
this is why.

## Checked on the Mac

`hosttests/test29/run.sh`, under AddressSanitizer and UBSan:

- every file of test 28's is the same, apart from those changed (with their line counts);
- main.c's lines that tie it in are there;
- the parser: ZODIAC.TXT; TEMPLATE.TXT as it comes (nothing used, nothing wrong) and with its examples switched
  on (all good); a file with every awkward case (a BOM, CRLF, tabs, notes after values, runs of spaces in names,
  eleven bad lines and one unknown, a fifth match, no newline at the end, names too long);
- the matching: case, the start of a name, silent and named kept apart;
- the controls page: knob drags (from where they start, clamped, a wild reading held back, an empty knob, no
  FM-1), effects on and off with their own values, ALL OFF, a touch that slides off, LANDSCAPE, the pad's two
  axes and a tap that isn't a drag;
- `silent_profile`: read, `first`, five bad values refused, written and read back;
- `profile_find` on FAT16 and FAT32 card images made by hdiutil: no folder, an empty folder, ten entries (named
  and silent profiles, an unusable one, a `.MD`, a folder named `.TXT`, long names, a name with a space, a file
  longer than the box reads); the silent profiles in turn, wrapping round, by any case, by the 8.3 name, a chosen
  one that has gone; the card pulled;
- 23 deliberate breaks of profile.c, gctl.c and settings.c, each caught.

## Untried, and what to look for

None of it has been on the board yet:

- that the box starts at all (the RAM, above);
- the controls page and the profile name as drawn, and the tap on the name (24 pixels high, which may be tight for
  a finger);
- a real silent firmware: that the box does treat it as silent, and when it decides so;
- Zodiac answering the HELLO as ZODIAC and changing sign from the strip.

Known issue: when a guest's note runs out without a note off (`guest_expire`), it is let go on channel 0's layer.
With a profile that puts channels on different layers, that note may be let go on the wrong layer, and a note can
stay lit until the next one on that pitch.

## The way back

Test 28's `build252/viz_test28.uf2`.
