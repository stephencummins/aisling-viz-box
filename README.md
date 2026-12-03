# VOXBOX

VOXBOX (first called AISLING Mór, "more" in Irish: the big dream) is a small box that shows [AISLING](https://github.com/stephencummins/fm1-aisling) as a picture. A Waveshare
RP2350-PiZero acts as USB host to an FM-1 running AISLING, reads its USB MIDI out (ch1 Drone, ch2 Sequence, ch3
Lead, ch4 Sequence 2, plus clock) and paints a cut-down version of the web visualiser's landscape (Lead sky,
Sequence 2 hills, Sequence fields, Drone bog) on an ELEGOO 3.5" SPI touch screen (ILI9486 + XPT2046) that plugs
straight onto the board's header. A strip of the eight pieces along the bottom sends a program change back to the
FM-1, so the screen also picks the piece.

Our own code throughout, on pico-sdk 2.3.1, its TinyUSB 0.18.0 and Pico-PIO-USB 0.7.3. No Waveshare or ELEGOO
code. Panel register values are written from the Ilitek ILI9486 datasheet, never copied from vendor or fbtft inits.

## Where it's up to

**Build 30 is the current release:**
[voxbox-30](https://github.com/stephencummins/aisling-viz-box/releases/tag/voxbox-30). It has everything in 28 (the
landscape, the FM-1's own screen and knobs, the effects and the pad, the card's firmware shelf, the record button),
and new in 29 and 30, **profiles**: a text file on the card, `PROFILES/<NAME>.TXT`, that tells the box how to talk to
any firmware, not only AISLING. A profile says which MIDI channel the firmware listens on, which CCs its four faders,
pad and switches send, which program changes the strip of eight sends, which channel paints which part of the
landscape, and the page's colours. The box knows nothing about any firmware but what its profile says.

The profiles in `viz-test30/PROFILES/` are examples, written from each firmware's own MIDI chart: h1, SLOOP, JIANT,
Baud Girl, FMini-1, ChoralRoot, CoralFlower, Felucca, X0X, Dinghy, setBfree B3 Organ, fm1-dock and Zodiac.
`TEMPLATE.TXT` documents every line for writing your own. Three files, from the same code:

| File | Clock | What it's for |
|---|---|---|
| `voxbox-30.uf2` | 144 MHz | The touch screen only. Host-checked; not yet tried on the board (RAM is close to the edge on this build: an out-of-memory panic at start-up would point there). For the board-tried file, use 28 or the HDMI build. |
| `voxbox-30-hdmi.uf2` | 252 MHz | The same, plus the landscape out of the mini-HDMI socket. The chip runs past its rated 150 MHz with its core voltage raised: at your own risk. On the board since 2 Dec 2026: h1 and SLOOP driven from their profiles. |
| `voxbox-30-profiles.zip` | | The `PROFILES` folder: copy it to the card's top level. |

How it was made, the parts and how to put it together: https://aisling.stephen8n.com/voxbox/

| Folder | What it is |
|---|---|
| `viz-test1/` | Screen, FM-1 enumeration and MIDI messages on screen, raw touch. Passed. |
| `viz-test2/` | The landscape, plus touch to pick the piece. Found the paint stall below 10 fps and the collapsed tone curve. |
| `viz-test3/` | A calibration screen for the panel's VCOM, VRH and gamma, judged by eye; dt cap 15. Picked gamma FALLING. |
| `viz-test4/` | FALLING sent at every start-up, and a warmth on our side. |
| `viz-test5/` | Twice as smooth (same pixels), a 144 MHz build, and the strip's piece in sync with the FM-1. |
| `viz-test6/` | The FM-1's screen on the box, from what AISLING says to a screen reader. |
| `viz-test7/` | Test 6, and the FM-1's four knobs turned by dragging on the box. |
| `viz-test8/` to `viz-test18/` | The picture turned, the effects, the pad, the card and its settings file, the look: each folder's README says what. |
| `viz-test19/` | Test 18, and a firmware put on the FM-1 from the card's folder `FM1`. Checked on the Mac only. |
| `viz-test20/` | Test 19 with the install made to work on an FM-1, the files' own names, MENU, quicker taps, and a landscape that answers a finger. |
| `viz-test21/` | Test 20 with the install page's percentage made the write's own, and no false "ANSWERS AS" line. |
| `viz-test22/` | Test 21 with the card page saying MOUNT ON MAC and UNMOUNT. |
| `viz-test23/` | Test 22, and in one build (`-DVIZ_HDMI=ON`, 252 MHz) a 640 x 480 test picture out of the mini-HDMI socket. Ran on the board 22 Nov 2026: the Arzopa showed it. |
| `viz-test24/` | Test 23 with the landscape out of the HDMI socket in place of the test picture (320 x 120 points). Ran on the board 22 Nov 2026. |
| `viz-test25/` | Test 24 with the big picture kept going when the touch screen leaves the landscape. |
| `viz-test26/` | Test 25 with a card lent to the Mac made to mount. |
| `viz-test28/` | Test 26, and REC: the FM-1's MIDI recorded to the card as `MIDI/RECnnnn.MID`. Released as voxbox-28. (Test 27, a clock, was dropped.) |
| `viz-test29/` | Test 28, and profiles: `PROFILES/*.TXT` on the card lets the box drive a firmware other than AISLING. First worked on the board with h1, 2 Dec 2026. |
| `viz-test30/` | Test 29 with the controls page as four faders that follow the firmware, take its names from its screen reader and wear the profile's colours, and 13 example profiles. **On the board; released as voxbox-30.** |
| `hosttests/` | Host checks on the Mac (AddressSanitizer + UBSan): `hosttests/testN/run.sh`. |

Each test's own README has what it does, what to look at, build, load and what to do if it goes wrong.

## Build

Toolchain under `~/.pico/`: ARM GNU 14.3.rel1, pico-sdk 2.3.1 (`~/.pico/pico-sdk`), Pico-PIO-USB 0.7.3
(`~/.pico/Pico-PIO-USB`); picotool 2.3.1 from Homebrew.

    cd viz-test7
    export PATH="$HOME/.pico/arm-gnu-toolchain-14.3.rel1-darwin-arm64-arm-none-eabi/bin:$PATH"
    export PICO_SDK_PATH=$HOME/.pico/pico-sdk
    cmake -S . -B build -G "Unix Makefiles" -Dpicotool_DIR=/opt/homebrew/lib/cmake/picotool
    make -C build -j8
    # at 144 MHz (tests 5 to 7): the same with -DVIZ_SYS_MHZ=144 and -B build144

## Load

With a test already on the board (the screen covers BOOT), and its "USB" socket in the Mac:

    stty -f /dev/cu.usbmodem* 1200      # the 1200-baud touch: reboots into the bootloader
    picotool load -x build144/viz_test7.uf2

Read the log with `python3 -I log.py /dev/cu.usbmodem* 10` (keys can follow the seconds).

## Never

- Power both USB-C sockets from two sources at once: they share one VBUS, which also powers the FM-1.
- Send the ILI9486 C1h, C2h (step-up and power), E2h or E3h.

## Licence

GPL-3.0, as AISLING. See `LICENSE`. The knob and page names in tests 6 and 7 come from AISLING's `ui.c`, which is
mostly NACHTFAHRT's, by FartyPants (GPL-3.0-only). A built `.uf2` also contains the Raspberry Pi Pico SDK, TinyUSB and
Pico-PIO-USB, and from test 12 ChaN's FatFs: their licences are in `NOTICES.md`. Test 19's `swap.c` is a port of
fm1-aisling's `tools/fm1_install.py`, by Leo Kuroshita (GPL-3.0-only): also there.
