/* Snd_StopActiveStreams — iterate 4 fixed-size records (stride 0x170) at the
 * global gSndArcStrmPlayers; for each, test bit 0 of the flags word at
 * +0x110 (signed :1 bitfield -> lsl#31/asr#31) and, if set, call
 * StopStrm(record, arg).
 *
 * The lsl#31;asr#31 pair is the signature of a signed 1-bit bitfield
 * read used in a truthiness test; a plain `& 1` would emit `and`/`tst`
 * instead.
 */
#include <nitro/types.h>

#include "../game/library_objects.h"

extern SndArcStrmPlayer gSndArcStrmPlayers[];
extern void StopStrm(SndArcStrmPlayer *self, int arg);

void Snd_StopActiveStreams(int arg) {
    int i;
    for (i = 0; i < 4; i++) {
        if (gSndArcStrmPlayers[i].flags.active) {
            StopStrm(&gSndArcStrmPlayers[i], arg);
        }
    }
}
