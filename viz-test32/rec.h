// (test 28) The FM-1's MIDI recorded to the card, as MIDI/REC0001.MID and so on.
//
// While it records, what arrives is written to MIDI/REC0001.LOG, 8 bytes a message, and synced every few seconds. At
// STOP the log is made into a Standard MIDI File (format 1: a tempo track, then a track for each channel that played,
// so AISLING's layers stay apart in a DAW) and the log is deleted. A log still there when the box next gets the card
// (power or card pulled while recording) is made into its file then: rec_recover.
//
// Time is the clock's: the file's first tick is the first note, and the ticks are real time at one tempo, MIDI
// clock's first reading from that note on (120 if none came). A later change of tempo moves the bar lines, not the
// notes.
// Notes still held at the end are let go there. Only channel messages are written.
//
// FatFs only, no screen and no USB, so the host checks can build it. Core 0 only.
#ifndef VIZ_REC_H_INCLUDED
#define VIZ_REC_H_INCLUDED
#include <stdbool.h>
#include <stdint.h>

#define REC_DIR "MIDI"
#define REC_TPQ 480            // ticks a quarter note
#define REC_SYNC_MS 3000u      // the most that a pulled plug loses
#define REC_NAME_MAX 24        // "MIDI/REC0001.MID"

// On the card FatFs has mounted. False: it couldn't (rec_error says why).
bool rec_start(uint32_t now_ms);
// A message as it arrived, at the time it arrived. bpm: MIDI clock's tempo now, 0 with none. False: the card failed,
// and the recording is over (its log is left for rec_recover).
bool rec_midi(uint32_t ms, uint8_t status, uint8_t d1, uint8_t d2, int bpm);
// Often: the tempo (bpm as rec_midi's), in case the clock came after the last message; and what has waited
// REC_SYNC_MS goes to the card. False: as rec_midi.
bool rec_tick(uint32_t now_ms, int bpm);
// The end. The recording's number (its file written), 0 if no note came (nothing kept), -1 if it failed.
int rec_stop(uint32_t now_ms);
// Every log left on the card made into its file. The number made, or -1 if one couldn't be (it stays).
int rec_recover(void);

bool rec_on(void);
bool rec_waiting(void);               // on, and no note yet
uint32_t rec_seconds(uint32_t now_ms);   // since the first note
uint32_t rec_notes(void);             // note-ons in this recording, or the last
int rec_tempo(uint32_t *after_ms);    // its tempo and how long after the first note it came; 0 if none yet (120)
void rec_name(int number, bool log, char *out);   // REC_NAME_MAX
const char *rec_error(void);

#endif
