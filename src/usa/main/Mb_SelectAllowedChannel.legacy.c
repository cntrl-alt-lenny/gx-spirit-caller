#include "../game/wm_records.h"
#include <nitro/wm_state.h>

int Mb_SelectAllowedChannel(WmScanParameter *p) {
    int mask = WM_GetAllowedChannel();
    unsigned short candidate;
    unsigned short i;
    unsigned short original;
    if (mask == 0) {
        return 0;
    }
    original = p->channel;
    i = 0;
    candidate = original;
    do {
        if ((mask & (1 << (candidate - 1))) != 0) {
            if (original != candidate) {
                p->channel = candidate;
                break;
            }
        }
        i++;
        candidate = candidate == 16 ? 1 : candidate + 1;
    } while (i < 16);
    return 1;
}

