#include "game/wm_scan.h"

ElementList WM_GetOtherElements(ScannedNetwork *input) {
    ElementList result;
    unsigned char *p;
    int i;
    unsigned char limit;
    unsigned char total;

    if (input->gameBytes != 0) {
        result.count = 0;
        return result;
    }
    result.count = input->unk3e;
    if (result.count == 0) {
        return result;
    }
    if (result.count > 16) {
        result.count = 16;
    }
    total = 0;
    p = input->unk40;
    limit = input->unk00 * 2 - 0x40;
    for (i = 0; i < result.count; i++) {
        unsigned char length;

        result.entries[i].type = p[0];
        result.entries[i].length = p[1];
        result.entries[i].data = p + 2;
        length = result.entries[i].length + 2;
        total += length;
        if (total > limit) {
            result.count = 0;
            return result;
        }
        p += length;
    }
    return result;
}
