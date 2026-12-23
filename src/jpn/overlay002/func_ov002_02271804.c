#include "../game/ov002_selection.h"

struct Entry { unsigned short card:13; unsigned short rest:3; unsigned short other; };
extern struct Entry data_ov002_022d0170[];
extern int func_ov002_021baf88(int id);
void func_ov002_02271804(int player, int index, int mode, int count) {
    data_ov002_022cd220.player = player;
    data_ov002_022cd220.card = data_ov002_022d0170[index].card;
    data_ov002_022cd220.index = index;
    data_ov002_022cd220.savedCard = 0;
    data_ov002_022cd220.flag2 = (unsigned short)(count > 0);
    data_ov002_022cd220.option = (unsigned short)(count > 1 ? count - 1 : 0);
    data_ov002_022cd220.active = 1;
    data_ov002_022cd220.mode = 2;
    data_ov002_022cd220.flag1 = 0;
    data_ov002_022cd220.flag3 = 0;
    switch(mode) {
    case 0:
        data_ov002_022cd220.mode = 1;
        data_ov002_022cd220.active = func_ov002_021baf88(0x135d) > 0;
        break;
    case 1:
        data_ov002_022cd220.mode = 0;
        break;
    case 2:
        data_ov002_022cd220.flag1 = 1;
        break;
    }
    data_ov002_022cd220.flag0 = 1;
    data_ov002_022cd220.count = 0;
    data_ov002_022cd220.phase = 0;
    data_ov002_022cd220.part1 = 0;
    data_ov002_022cd220.part2 = 0;
    data_ov002_022cd220.part3 = 0;
}
