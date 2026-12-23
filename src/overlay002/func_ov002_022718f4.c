#include "game/ov002_selection.h"

struct Entry { unsigned short card:13; unsigned short rest:3; unsigned short other; };
extern struct Entry data_ov002_022d0250[];
extern int func_ov002_021bb068(int id);
void func_ov002_022718f4(int player, int index, int mode, int count) {
    data_ov002_022cd300.player = player;
    data_ov002_022cd300.card = data_ov002_022d0250[index].card;
    data_ov002_022cd300.index = index;
    data_ov002_022cd300.savedCard = 0;
    data_ov002_022cd300.flag2 = (unsigned short)(count > 0);
    data_ov002_022cd300.option = (unsigned short)(count > 1 ? count - 1 : 0);
    data_ov002_022cd300.active = 1;
    data_ov002_022cd300.mode = 2;
    data_ov002_022cd300.flag1 = 0;
    data_ov002_022cd300.flag3 = 0;
    switch(mode) {
    case 0:
        data_ov002_022cd300.mode = 1;
        data_ov002_022cd300.active = func_ov002_021bb068(0x135d) > 0;
        break;
    case 1:
        data_ov002_022cd300.mode = 0;
        break;
    case 2:
        data_ov002_022cd300.flag1 = 1;
        break;
    }
    data_ov002_022cd300.flag0 = 1;
    data_ov002_022cd300.count = 0;
    data_ov002_022cd300.phase = 0;
    data_ov002_022cd300.part1 = 0;
    data_ov002_022cd300.part2 = 0;
    data_ov002_022cd300.part3 = 0;
}
