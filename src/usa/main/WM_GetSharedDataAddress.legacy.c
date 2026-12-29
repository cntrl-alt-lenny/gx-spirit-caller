#include "../game/wm_operations.h"
#include "game/wm_sharing.h"

void *WM_GetSharedDataAddress(WmDataSharing *g, WmSharedSet *e, int bits) {
    unsigned short mask = e->receivedAids;
    int bit = 1 << bits;
    unsigned short row = e->aids;

    if (g == 0) {
        return 0;
    }
    if (e == 0) {
        return 0;
    }
    if ((row & bit) == 0) {
        return 0;
    }
    if ((mask & bit) == 0) {
        return 0;
    }
    return WmGetSharedDataAddress(g, row, e->data, bits);
}
