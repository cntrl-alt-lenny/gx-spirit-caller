#include "ov002_core.h"

extern unsigned char data_ov002_022cf0c2[];

int func_ov002_021ef4b0(struct Ov002Self *self, int player, int idx) {
    if (idx > 4)
        return 0;
    int off = (player & 1) * 0x868;
    struct Ov002Slot *slot = (struct Ov002Slot *)((char *)data_ov002_022cf08c + off + 0x30 + idx * 0x14);
    if (slot->id == 0)
        return 0;
    if (*(unsigned short *)((char *)data_ov002_022cf0c2 + off + idx * 0x14) == 0)
        return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0)
        return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}
