#include <nitro/types.h>

extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);

/* Sets the pitch, parameter 12, of the tracks in trackMask. */
void Snd_WriteTrackPitch(s32 player, u32 trackMask, s32 pitch) {
    SNDi_SetTrackParam(player, trackMask, 12, pitch, 2);
}
