#include <nitro/types.h>

extern void SNDi_SetTrackParam(s32 player, u32 trackMask, s32 param, s32 value, s32 flag);

/* Sets the pitch, parameter 12, of the tracks in trackMask. */
void func_02095180(s32 player, u32 trackMask, s32 pitch) {
    SNDi_SetTrackParam(player, trackMask, 12, pitch, 2);
}
