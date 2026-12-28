#include <nitro/types.h>

extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);

/* Sets parameter 9 of the tracks in trackMask. */
void Snd_WriteTrackPan(s32 player, u32 trackMask, s32 value) {
    SNDi_SetTrackParam(player, trackMask, 9, value, 1);
}
