#include "../game/ov002_duel.h"

struct Global { char pad[0x5a8]; int state; int count; };
extern struct Global data_ov002_022ce1a8;

extern int func_ov002_021d8114(unsigned int arg0, unsigned int arg1);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_02236acc(void) {
    int side = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.count;
    Ov002CardWord *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c(0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.players[side & 1].removedCount == 0) return 0x7d;
    case 0x7e:
        if (data_ov002_022cf08c.players[side & 1].removedCount != 0) {
            r = &data_ov002_022cf08c.players[side & 1].removed[data_ov002_022cf08c.players[side & 1].removedCount - 1];
            func_ov002_021d8114(side, r->index * 2 + r->player);
            return 0x7e;
        }
        func_ov002_021e277c(side);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        func_ov002_021e2b6c(data_ov002_022ce1a8.count);
        return 0;
    }
    return 0;
}
