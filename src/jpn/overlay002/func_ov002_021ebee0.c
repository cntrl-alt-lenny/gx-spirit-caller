#include "ov002_core.h"

struct Wd {
    u32 cnt : 13;
    u32 : 19;
    char _p[0x10];
};

int func_ov002_021ebee0(struct Ov002Self *self, unsigned player, int idx) {
    int off;
    int o;
    struct Wd *w;

    if (idx >= 5) {
        return 0;
    }
    off = (player & 1) * 0x868;
    o = idx * 0x14;
    w = (struct Wd *)(data_ov002_022cf08c + off + 0x30 + o);
    if (w->cnt == 0) {
        return 0;
    }
    if (*(u16 *)(data_ov002_022cf0c4 + off + o) == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) {
        return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
