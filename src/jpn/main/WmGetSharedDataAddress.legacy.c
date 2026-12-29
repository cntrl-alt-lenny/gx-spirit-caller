#include "../game/wm_operations.h"
#include "game/wm_sharing.h"

extern unsigned char Math_CountSetBits(unsigned int bits);

void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits) {
    return grid->stride * Math_CountSetBits(mask & ((1 << bits) - 1)) + data;
}
