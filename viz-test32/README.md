# AISLING visualiser, test 32

Test 31 with **new looks for the desk page: manga, sixties and elite (an SMK-37 Elite: grey panel, cream pads,
orange knobs, its faders riding), and eighties in place of gnomes.** Six in all; a tap anywhere but the clock goes
round them (elite, eighties, le Brocquy, lo-fi, manga, sixties), and the box opens on elite when it goes to the
desk by itself. In every look **Next has
a wide card of its own**, its title in the big face (a title of up to 39 letters is kept), with the two counts in
two cards under it.

Stephen, shown a steampunk sketch and a manga one: "like the manga, not steampunk, make that hippie and 1960s".

- **Manga:** black on white with one red. A slanted clock with a red one behind it, speed lines, the weather in a
  speech bubble ("6° RAIN!"), slanted panels, rings for the services ("1 DOWN!"). The sound word in the corner
  swells and bursts every seven seconds.
- **Sixties:** a sunburst and a peace sign; a fat yellow clock with a purple outline and pink and purple shadows;
  blobs for the tiles; a daisy chain for the services ("1 down, man", "all groovy"). The big daisy turns. (The
  sunburst doesn't: it is the whole screen, too much to draw again several times a second.)

What is new in the code:

- `desk_art_t` has a fourth face, `fat`: the clock's digits fattened by 4 pixels all round, for the sixties'
  outline and shadows. A layered clock is several items on the clock's slot, drawn in the table's order.
- Two more shapes of light: a ring (3) and a daisy (4).
- `SETTINGS.TXT`: `desk = manga` or `sixties`.
- Typefaces: Bangers and Comic Neue (manga), Bagel Fat One (sixties), all OFL, in `desk/fonts`.
- RAM: nothing more (the looks are tables and pictures in flash). Standard build `__end__` 0x2007e04c, 8 bytes above test 31
  and below the limit (0x2007e280).
  The file is 3.4 MB.

Checked on the Mac (`zsh hosttests/test32/run.sh`): all six looks, as test 31's checks.

**On the board** (standard build, 15 and 16 Dec 2026): all six looks, the wide Next card and the order of the taps
seen by Stephen. Released as voxbox-32. No HDMI build was made of this test.

What follows is test 31's README, which still describes the page.

## How it gets its numbers

The box has no network and no clock. A small program on the Mac it is plugged into, `desk/feeder.py` (Python 3,
standard library only), finds the box on USB by its name, opens its serial port and sends lines; the box keeps the
time itself between them.

```
python3 desk/feeder.py            # config: ~/.config/voxbox-desk/config.json
```

```json
{
  "latitude": 51.54,
  "longitude": 0.71,
  "labels": {"place": "Southend", "count1": "Plays", "count2": "Stars", "services": "Home"},
  "extra_cmd": "$HOME/.config/voxbox-desk/mine.sh",
  "extra_every": 300
}
```

The feeder sends the time once a minute and the weather every quarter of an hour (Open-Meteo, no account). The rest
is yours: `extra_cmd` is any program that prints lines starting `!`, run every `extra_every` seconds. The lines
(fields cut at `|`):

| Line | What it sets |
|---|---|
| `!T 2026-12-14 21:47:05` | the time now, local |
| `!W 6\|light rain\|rain\|Dry by 23:00` | the weather: degrees, the words, a short word, a second line |
| `!H 02:14` | high water (or anything of five characters); empty clears it |
| `!N 09:30\|Team call` | the next thing in the diary; `!N \|` for nothing |
| `!P 5214\|38` and `!A 1206\|9` | the two counts: a total, and today's gain (may be left out) |
| `!M 24\|1` | services up, services down: a row of lights, the ones that are down last and never left out |
| `!L 0\|Southend` | a name: 0 the place, 1 and 2 the counts, 3 the services (nine letters) |

A line the box can't use changes nothing, and its log says which. The feeder never sets the port to 1200 baud
(that is the box's way into its loader), reads and drops what the box says, and looks for the box again when it
goes away. To run it at login on a Mac, a LaunchAgent with `RunAtLoad` and `KeepAlive` is enough.

## The page

- **The first three looks**: **eighties** (neon on a night sky, the bars slide down the sun), **le Brocquy** (a wind
  chime swings in gusts, the blot glows and fades), **lo-fi** (the record turns, the window lights come and go).
- **A tap anywhere** is the next look (elite, eighties, le Brocquy, lo-fi, manga, sixties), and a tap on the last
  one (sixties) goes on to the landscape. When the box goes to the desk by itself it opens on the first (elite). The look is kept in
  `SETTINGS.TXT` (`desk = eighties`, `brocquy`, `lofi`, `manga`, `sixties` or `elite`; an old card's `gnomes` is read as
  `eighties`). Keys: `K` the page, `L` the next look.
- **By itself:** once a Mac has sent a line, the box goes to the desk when nothing has been played or touched for
  90 seconds, and to the landscape when notes arrive from the FM-1. Put up by hand while notes are coming, it
  stays until they stop. A Mac that has said nothing for five minutes no longer counts. **A box nobody feeds
  behaves as test 30.**
- Words too long for their place are cut at the last letter that fits. Before the Mac has said anything: dashes.

## How it's done

- `desk.c`, `desk.h`: the page. It knows nothing of the screen: the box gives it `desk_out` (a row of pixels),
  `desk_tone` (the warmth) and `desk_scratch` (memory to work in). A row is put together (the picture, what moves,
  then the words over them) and sent; nothing holds a frame. Only what changed is drawn again: a slot's words are
  remembered as one number.
- `desk_art.c` is made by `desk/make_assets.py` (Pillow and Chrome) from `desk/bg.html`, which draws the three
  pictures and, as `bg.html#N`, each frame of their moving parts; and from the OFL fonts in `desk/fonts`
  (Fredoka, Cormorant Garamond, Jersey 10), drawn at the sizes the page uses in 16 levels of cover. A look is a
  480 x 320 picture in 256 colours, the extra frames of its moving part in the same colours, and three faces.
- What moves is worked out from the time alone, a step every tenth of a second: which frame of the moving part,
  where each snowflake is, which window is lit. The page keeps only the step it last drew, and draws again the
  patches that differ.
- `main.c`: `SCR_DESK`, its own touch (`desk_poll`), `desk_auto` (the switch), the `!` lines taken out of the
  keys, `K` and `L`. `settings.c`: the `desk` line.

### RAM

The standard build has about a quarter of a kilobyte to spare after start-up (test 30's README). The first build of
this page kept 3.5 KB of its own; the start-up queues then had nowhere to go, the box stopped before USB started,
and it took the BOOT button to get it back. So:

- the row, the look's colours and the words being drawn live in the settings file's text buffer while the page
  draws (`settings_text_buf()`, as `profile.c` does), and nothing is kept there;
- `lcd.c`'s row for flat colours is now the start of `lcd_text`'s cell (the two are never in use together);
- the page keeps about 250 bytes of its own.

| Build | Between the program and the stacks | Against test 30 |
|---|---|---|
| standard (`build144`) | 8,124 bytes (`__end__` 0x2007e044) | 572 more |
| HDMI (`build252`) | 8,576 bytes (`__end__` 0x2007de80) | 576 more |

**Before loading any build:** `arm-none-eabi-nm build144/viz_test31.elf | grep ' __end__'` must not be above test
30's `0x2007e280` (HDMI: `0x2007e0c0`). A build that runs out of memory at start-up cannot be reached by the
1200-baud touch.

## Checked on the Mac

`zsh hosttests/test31/run.sh [folder for the pictures]`, under AddressSanitizer and UBSan, with the box's own
`desk.c` and `desk_art.c`:

- the page drawn in each look, before anything is said and after;
- lines good and bad (a date that doesn't exist, a number that isn't one, an unknown line, a name out of range);
- other values, a longer title than fits, a count over a million, the clock past midnight into the next day:
  drawing only what changed leaves the same picture as drawing it all;
- what moves: every step for half a minute and one long jump, each compared with drawing it all.

The lent memory is filled with rubbish between calls, so anything the page wrongly kept there would show.

Not carried over: test 30's own checks (`hosttests/test30`) have not been pointed at this folder.

## On the board

Standard build, 14 Dec 2026: starts at 36 frames a second, card found; the page comes up at the first line; the
three looks, what moves, the names and a Mac feeding it (time, weather, two counts, 25 services) seen by Stephen:
"looks good".

Untried:

- **the switch with an FM-1** on the box's socket (notes to the landscape, 90 quiet seconds back to the desk);
- **the HDMI build**: built, its RAM figure above, never run on a board;
- how the page sits with a recording under way (the switch stands off while REC is on) or a firmware install.

## Build and load

As test 30 (`-DVIZ_SYS_MHZ=144 -B build144`, or `-DVIZ_HDMI=ON -DVIZ_SYS_MHZ=252 -B build252`). `desk_art.c` is in
the repository, so Pillow and Chrome are only needed to change the pictures or the faces:
`python3 desk/make_assets.py`.

## The way back

Test 30's `build144/viz_test30.uf2`, or the voxbox-30 release.
