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

typedef struct Rec_0208aa0c {
    u8 _pad0[0x110];
    struct { s32 active : 1; } flags;   /* +0x110, signed :1 -> lsl/asr */
    u8 _pad114[0x170 - 0x114];
} Rec_0208aa0c;

extern Rec_0208aa0c gSndArcStrmPlayers[];
extern void StopStrm(Rec_0208aa0c *self, int arg);

void Snd_StopActiveStreams(int arg) {
    int i;
    for (i = 0; i < 4; i++) {
        if (gSndArcStrmPlayers[i].flags.active) {
            StopStrm(&gSndArcStrmPlayers[i], arg);
        }
    }
}
