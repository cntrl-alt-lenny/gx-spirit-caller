#include "../game/ov002_duel.h"

void func_ov002_021c9a10(int bit, int set) {
    if (set != 0) {
        data_ov002_022cf08c.flags |= (1 << bit);
    } else {
        data_ov002_022cf08c.flags &= ~(1 << bit);
    }
}
