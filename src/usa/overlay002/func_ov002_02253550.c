/* func_ov002_02253550: binary search a 391-entry, 8-byte-stride sorted key
 * table for `key`; return the index or -1. */
#include "../game/ov002_card_tables.h"

int func_ov002_02253550(unsigned int key) {
    int lo = 0, hi = 0x186;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (data_ov002_022cac34[mid].card < key) lo = mid + 1;
        else hi = mid;
    }
    if (key != data_ov002_022cac34[lo].card) return -1;
    return lo;
}
