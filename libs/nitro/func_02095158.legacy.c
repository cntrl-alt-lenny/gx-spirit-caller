#include <nitro/types.h>

extern void SNDi_SetTrackParam(s32 player, u32 trackMask, s32 param, s32 value, s32 flag);

/* Sets parameter 9 of the tracks in trackMask. */
void func_02095158(s32 player, u32 trackMask, s32 value) {
    SNDi_SetTrackParam(player, trackMask, 9, value, 1);
}
