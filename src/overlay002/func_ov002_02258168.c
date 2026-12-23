#include "game/ov002_duel.h"

extern void func_ov002_021d677c(int arg0, int arg1);
extern void func_ov002_021e3354(unsigned int a, unsigned int b, int c);
extern void func_ov002_021e311c(unsigned int a, unsigned int b);

void func_ov002_02258168(int arg)
{
    int side = data_ov002_022cf16c.selectedPlayer;
    int index = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
    unsigned int saved = data_ov002_022cf16c.players[side & 1].slots[index].active;
    unsigned int mode = 3;
    if (saved == 0) {
        mode = 0;
        func_ov002_021d677c(side, index);
        data_ov002_022cf16c.players[side & 1].slots[index].active = 1;
    }
    if (arg != 0) {
        func_ov002_021e3354(
            (((unsigned int)side << 31) & 0x80000000) |
            (((unsigned int)(side != data_ov002_022cf16c.selectionPlayer) << 24) & 0x1000000) |
            ((mode << 21) & 0xe00000) |
            (((unsigned int)index << 16) & 0x1f0000) |
            (data_ov002_022cf16c.selectedId & 0xffff),
            data_ov002_022cf16c.selectedCopy & 0xffff, arg);
    } else {
        func_ov002_021e311c(
            (((unsigned int)side << 31) & 0x80000000) |
            (((unsigned int)(side != data_ov002_022cf16c.selectionPlayer) << 24) & 0x1000000) |
            ((mode << 21) & 0xe00000) |
            (((unsigned int)index << 16) & 0x1f0000) |
            (data_ov002_022cf16c.selectedId & 0xffff),
            data_ov002_022cf16c.selectedCopy & 0xffff);
    }
    data_ov002_022cf16c.players[side & 1].slots[index].active = saved;
    data_ov002_022cf16c.selectionDone = 0;
}
